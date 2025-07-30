#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "hardware/rtc.h"
#include "pico/stdlib.h"
#include "pins_config.h"
#include "hw_config.h"

#include "ff.h"
#include "diskio.h"
#include "f_util.h"
#include "hw_config.h"
#include "my_debug.h"
#include "rtc.h"
#include "sd_card.h"

#include "imudatalogger/push_button.h"
#include "imudatalogger/mlt8530.h"
#include "imudatalogger/rgb_led.h"
#include "imudatalogger/mpu6050.h"
#include "imudatalogger/oledgfx.h"

static bool sd_should_be_mounted = false; // Estado desejado: false = desmontado, true = montado
static bool mount_request = false; // Sinaliza que o SD precisa ser montado
static bool unmount_request = false; // Sinaliza que o SD precisa ser desmontado
static bool is_sd_currently_mounted = false; // Estado real atual do SD
static bool write_mpu_data = false;

static char filename[20] = "mpu6050.csv";

static sd_card_t *sd_get_by_name(const char *const name)
{
    for (size_t i = 0; i < sd_get_num(); ++i)
        if (0 == strcmp(sd_get_by_num(i)->pcName, name))
            return sd_get_by_num(i);
    DBG_PRINTF("%s: unknown name %s\n", __func__, name);
    return NULL;
}

static FATFS *sd_get_fs_by_name(const char *name)
{
    for (size_t i = 0; i < sd_get_num(); ++i)
        if (0 == strcmp(sd_get_by_num(i)->pcName, name))
            return &sd_get_by_num(i)->fatfs;
    DBG_PRINTF("%s: unknown name %s\n", __func__, name);
    return NULL;
}

static void run_setrtc()
{
    const char *dateStr = strtok(NULL, " ");
    if (!dateStr)
    {
        printf("Missing argument\n");
        return;
    }
    int date = atoi(dateStr);

    const char *monthStr = strtok(NULL, " ");
    if (!monthStr)
    {
        printf("Missing argument\n");
        return;
    }
    int month = atoi(monthStr);

    const char *yearStr = strtok(NULL, " ");
    if (!yearStr)
    {
        printf("Missing argument\n");
        return;
    }
    int year = atoi(yearStr) + 2000;

    const char *hourStr = strtok(NULL, " ");
    if (!hourStr)
    {
        printf("Missing argument\n");
        return;
    }
    int hour = atoi(hourStr);

    const char *minStr = strtok(NULL, " ");
    if (!minStr)
    {
        printf("Missing argument\n");
        return;
    }
    int min = atoi(minStr);

    const char *secStr = strtok(NULL, " ");
    if (!secStr)
    {
        printf("Missing argument\n");
        return;
    }
    int sec = atoi(secStr);

    datetime_t t = {
        .year = (int16_t)year,
        .month = (int8_t)month,
        .day = (int8_t)date,
        .dotw = 0, // 0 is Sunday
        .hour = (int8_t)hour,
        .min = (int8_t)min,
        .sec = (int8_t)sec};
    rtc_set_datetime(&t);
}

static void run_format()
{
    const char *arg1 = strtok(NULL, " ");
    if (!arg1)
        arg1 = sd_get_by_num(0)->pcName;
    FATFS *p_fs = sd_get_fs_by_name(arg1);
    if (!p_fs)
    {
        printf("Unknown logical drive number: \"%s\"\n", arg1);
        return;
    }
    /* Format the drive with default parameters */
    FRESULT fr = f_mkfs(arg1, 0, 0, FF_MAX_SS * 2);
    if (FR_OK != fr)
        printf("f_mkfs error: %s (%d)\n", FRESULT_str(fr), fr);
}

static void run_mount()
{
    const char *arg1 = strtok(NULL, " ");
    if (!arg1)
        arg1 = sd_get_by_num(0)->pcName;
    FATFS *p_fs = sd_get_fs_by_name(arg1);
    if (!p_fs)
    {
        printf("Unknown logical drive number: \"%s\"\n", arg1);
        return;
    }
    FRESULT fr = f_mount(p_fs, arg1, 1);
    if (FR_OK != fr)
    {
        printf("f_mount error: %s (%d)\n", FRESULT_str(fr), fr);
        return;
    }
    sd_card_t *pSD = sd_get_by_name(arg1);
    myASSERT(pSD);
    pSD->mounted = true;
    printf("Processo de montagem do SD ( %s ) concluído\n", pSD->pcName);
}

static void run_unmount()
{
    const char *arg1 = strtok(NULL, " ");
    if (!arg1)
        arg1 = sd_get_by_num(0)->pcName;
    FATFS *p_fs = sd_get_fs_by_name(arg1);
    if (!p_fs)
    {
        printf("Unknown logical drive number: \"%s\"\n", arg1);
        return;
    }
    FRESULT fr = f_unmount(arg1);
    if (FR_OK != fr)
    {
        printf("f_unmount error: %s (%d)\n", FRESULT_str(fr), fr);
        return;
    }
    sd_card_t *pSD = sd_get_by_name(arg1);
    myASSERT(pSD);
    pSD->mounted = false;
    pSD->m_Status |= STA_NOINIT; // in case medium is removed
    printf("SD ( %s ) desmontado\n", pSD->pcName);
}

static void run_getfree()
{
    const char *arg1 = strtok(NULL, " ");
    if (!arg1)
        arg1 = sd_get_by_num(0)->pcName;
    DWORD fre_clust, fre_sect, tot_sect;
    FATFS *p_fs = sd_get_fs_by_name(arg1);
    if (!p_fs)
    {
        printf("Unknown logical drive number: \"%s\"\n", arg1);
        return;
    }
    FRESULT fr = f_getfree(arg1, &fre_clust, &p_fs);
    if (FR_OK != fr)
    {
        printf("f_getfree error: %s (%d)\n", FRESULT_str(fr), fr);
        return;
    }
    tot_sect = (p_fs->n_fatent - 2) * p_fs->csize;
    fre_sect = fre_clust * p_fs->csize;
    printf("%10lu KiB total drive space.\n%10lu KiB available.\n", tot_sect / 2, fre_sect / 2);
}

static void run_ls()
{
    const char *arg1 = strtok(NULL, " ");
    if (!arg1)
        arg1 = "";
    char cwdbuf[FF_LFN_BUF] = {0};
    FRESULT fr;
    char const *p_dir;
    if (arg1[0])
    {
        p_dir = arg1;
    }
    else
    {
        fr = f_getcwd(cwdbuf, sizeof cwdbuf);
        if (FR_OK != fr)
        {
            printf("f_getcwd error: %s (%d)\n", FRESULT_str(fr), fr);
            return;
        }
        p_dir = cwdbuf;
    }
    printf("Directory Listing: %s\n", p_dir);
    DIR dj;
    FILINFO fno;
    memset(&dj, 0, sizeof dj);
    memset(&fno, 0, sizeof fno);
    fr = f_findfirst(&dj, &fno, p_dir, "*");
    if (FR_OK != fr)
    {
        printf("f_findfirst error: %s (%d)\n", FRESULT_str(fr), fr);
        return;
    }
    while (fr == FR_OK && fno.fname[0])
    {
        const char *pcWritableFile = "writable file",
                   *pcReadOnlyFile = "read only file",
                   *pcDirectory = "directory";
        const char *pcAttrib;
        if (fno.fattrib & AM_DIR)
            pcAttrib = pcDirectory;
        else if (fno.fattrib & AM_RDO)
            pcAttrib = pcReadOnlyFile;
        else
            pcAttrib = pcWritableFile;
        printf("%s [%s] [size=%llu]\n", fno.fname, pcAttrib, fno.fsize);

        fr = f_findnext(&dj, &fno);
    }
    f_closedir(&dj);
}
static void run_cat()
{
    char *arg1 = strtok(NULL, " ");
    if (!arg1)
    {
        printf("Missing argument\n");
        return;
    }
    FIL fil;
    FRESULT fr = f_open(&fil, arg1, FA_READ);
    if (FR_OK != fr)
    {
        printf("f_open error: %s (%d)\n", FRESULT_str(fr), fr);
        return;
    }
    char buf[256];
    while (f_gets(buf, sizeof buf, &fil))
    {
        printf("%s", buf);
    }
    fr = f_close(&fil);
    if (FR_OK != fr)
        printf("f_open error: %s (%d)\n", FRESULT_str(fr), fr);
}

// Função para capturar dados do ADC e salvar no arquivo *.txt
void capture_adc_data_and_save(const mpu6050_t *restrict mpu)
{
    printf("\nCapturando dados do MPU. Aguarde finalização...\n");
    FIL file;
    FRESULT res = f_open(&file, filename, FA_WRITE | FA_CREATE_ALWAYS);
    if (res != FR_OK)
    {
        printf("\n[ERRO] Não foi possível abrir o arquivo para escrita. Monte o Cartao.\n");
        buzzer_beep(BUZZER_B_PIN, 500, 300);
        sleep_ms(500);
        buzzer_beep(BUZZER_B_PIN, 500, 300);
        return;
    }
    char buffer[50];
    static mpu6050_data_t mpu_data;
    sprintf(buffer, "accel_x,accel_y,accel_z,gyro_x,gyro_y,gyro_z\n");
    UINT bw;
    res = f_write(&file, buffer, strlen(buffer), &bw);
    if (res != FR_OK)
    {
        printf("[ERRO] Não foi possível escrever no arquivo. Monte o Cartao.\n");
        f_close(&file);
        return;
    }
    sleep_ms(100);
    for (int i = 0; i < 128; i++)
    {
        // adc_select_input(0);
        // uint16_t adc_value = adc_read();
        buffer[50];
        mpu6050_read_data(mpu, &mpu_data);
        sprintf(buffer, "%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
                mpu_data.accel_x,
                mpu_data.accel_y,
                mpu_data.accel_z,
                mpu_data.gyro_x,
                mpu_data.gyro_y,
                mpu_data.gyro_z
        );
        UINT bw;
        res = f_write(&file, buffer, strlen(buffer), &bw);
        if (res != FR_OK)
        {
            printf("[ERRO] Não foi possível escrever no arquivo. Monte o Cartao.\n");
            f_close(&file);
            return;
        }
        sleep_ms(100);
    }
    f_close(&file);
    printf("\nDados do mpu6050 salvos no arquivo %s.\n\n", filename);
}

// Função para ler o conteúdo de um arquivo e exibir no terminal
void read_file(const char *filename)
{
    FIL file;
    FRESULT res = f_open(&file, filename, FA_READ);
    if (res != FR_OK)
    {
        printf("[ERRO] Não foi possível abrir o arquivo para leitura. Verifique se o Cartão está montado ou se o arquivo existe.\n");

        return;
    }
    char buffer[128];
    UINT br;
    printf("Conteúdo do arquivo %s:\n", filename);
    while (f_read(&file, buffer, sizeof(buffer) - 1, &br) == FR_OK && br > 0)
    {
        buffer[br] = '\0';
        printf("%s", buffer);
    }
    f_close(&file);
    printf("\nLeitura do arquivo %s concluída.\n\n", filename);
}

static void run_help()
{
    printf("\nComandos disponíveis:\n\n");
    printf("Digite 'a' para montar o cartão SD\n");
    printf("Digite 'b' para desmontar o cartão SD\n");
    printf("Digite 'c' para listar arquivos\n");
    printf("Digite 'd' para mostrar conteúdo do arquivo\n");
    printf("Digite 'e' para obter espaço livre no cartão SD\n");
    printf("Digite 'f' para capturar dados do MPU6050 e salvar no arquivo\n");
    printf("Digite 'g' para formatar o cartão SD\n");
    printf("Digite 'h' para exibir os comandos disponíveis\n");
    printf("\nEscolha o comando:  ");
}

typedef void (*p_fn_t)();
typedef struct
{
    char const *const command;
    p_fn_t const function;
    char const *const help;
} cmd_def_t;

static cmd_def_t cmds[] = {
    {"setrtc", run_setrtc, "setrtc <DD> <MM> <YY> <hh> <mm> <ss>: Set Real Time Clock"},
    {"format", run_format, "format [<drive#:>]: Formata o cartão SD"},
    {"mount", run_mount, "mount [<drive#:>]: Monta o cartão SD"},
    {"unmount", run_unmount, "unmount <drive#:>: Desmonta o cartão SD"},
    {"getfree", run_getfree, "getfree [<drive#:>]: Espaço livre"},
    {"ls", run_ls, "ls: Lista arquivos"},
    {"cat", run_cat, "cat <filename>: Mostra conteúdo do arquivo"},
    {"help", run_help, "help: Mostra comandos disponíveis"}
};

static void process_stdio(int cRxedChar)
{
    static char cmd[256];
    static size_t ix;

    if (!isprint(cRxedChar) && !isspace(cRxedChar) && '\r' != cRxedChar &&
        '\b' != cRxedChar && cRxedChar != (char)127)
        return;
    printf("%c", cRxedChar); // echo
    stdio_flush();
    if (cRxedChar == '\r')
    {
        printf("%c", '\n');
        stdio_flush();

        if (!strnlen(cmd, sizeof cmd))
        {
            printf("> ");
            stdio_flush();
            return;
        }
        char *cmdn = strtok(cmd, " ");
        if (cmdn)
        {
            size_t i;
            for (i = 0; i < count_of(cmds); ++i)
            {
                if (0 == strcmp(cmds[i].command, cmdn))
                {
                    (*cmds[i].function)();
                    break;
                }
            }
            if (count_of(cmds) == i)
                printf("Command \"%s\" not found\n", cmdn);
        }
        ix = 0;
        memset(cmd, 0, sizeof cmd);
        printf("\n> ");
        stdio_flush();
    }
    else
    {
        if (cRxedChar == '\b' || cRxedChar == (char)127)
        {
            if (ix > 0)
            {
                ix--;
                cmd[ix] = '\0';
            }
        }
        else
        {
            if (ix < sizeof cmd - 1)
            {
                cmd[ix] = cRxedChar;
                ix++;
            }
        }
    }
}

void gpio_irq_handler(uint gpio, uint32_t events)
{
    if(pb_is_debounce_delay_over())
    {
        if(gpio == PUSH_BUTTON_A) {
            write_mpu_data = true; // Botão A apenas solicita escrita
        }
        else if(gpio == PUSH_BUTTON_B)
        {
            // Alterna o estado desejado do SD card
            sd_should_be_mounted = !sd_should_be_mounted; // Inverte o estado desejado

            // Sinaliza a ação correspondente
            if (sd_should_be_mounted) {
                mount_request = true;
                unmount_request = false; // Garante que a outra requisição não esteja ativa
            } else {
                unmount_request = true;
                mount_request = false; // Garante que a outra requisição não esteja ativa
            }
        }
    }
}

int main()
{
    stdio_init_all();
    
    ssd1306_t ssd;
    mpu6050_t mpu;
    mpu6050_raw_data_t mpu_raw_data;
    mpu6050_data_t mpu_data;
    rgb_led_t rgb_led;

    oledgfx_init_all(&ssd, i2c1, 400000, SSD1306_SDA_PIN, SSD1306_SCL_PIN, SSD1306_ADDR);
    oledgfx_draw_border(&ssd, 10);
    oledgfx_draw_string(&ssd, "Iniciando...", OLEDGFX_LINE_3, OLEDGFX_COLUMN_3);
    rgb_init_all(&rgb_led, LED_RED_PIN, LED_GREEN_PIN, LED_BLUE_PIN, 1.0, 2048);
    rgb_turn_on_green(&rgb_led, 2048);
    rgb_turn_on_red(&rgb_led, 2048);
    oledgfx_render(&ssd);
    sleep_ms(2000);
    i2c_init(i2c0, 400 * 1000);
    gpio_set_function(0, GPIO_FUNC_I2C);
    gpio_set_function(1, GPIO_FUNC_I2C);
    gpio_pull_up(0);
    gpio_pull_up(1);

    buzzer_init(BUZZER_B_PIN);
    mpu6050_init(&mpu, 0x68, i2c0, ACCEL_RANGE_16G, GYRO_RANGE_2000DEG);
    pb_config_btn_a();
    pb_config_btn_b();
    pb_set_irq_callback(&gpio_irq_handler);
    pb_enable_irq(PUSH_BUTTON_A);
    pb_enable_irq(PUSH_BUTTON_B);

    printf("---- IMU Datalogger ----\n");
    printf("\033[2J\033[H"); // Limpa tela
    printf("\n> ");
    stdio_flush();

    run_help();
    oledgfx_clear_screen(&ssd);
    oledgfx_draw_border(&ssd, 10);
    oledgfx_draw_string(&ssd, "Inicializado!", OLEDGFX_LINE_3, OLEDGFX_COLUMN_2);
    oledgfx_draw_string(&ssd, "Sem erros", OLEDGFX_LINE_5, OLEDGFX_COLUMN_2);
    oledgfx_render(&ssd);
    rgb_turn_off_red(&rgb_led);
    rgb_turn_on_green(&rgb_led, 2048);
    buzzer_beep(BUZZER_B_PIN, 500, 2000);
    sleep_ms(2000);
    char buffer[20];
    while (true)
    {
        rgb_turn_on_green(&rgb_led, 2048);
        mpu6050_read_data(&mpu, &mpu_data);
        oledgfx_clear_screen(&ssd);
        oledgfx_draw_border(&ssd, BORDER_LIGHT);
        oledgfx_draw_string(&ssd, "IMUDatalogger", OLEDGFX_LINE_0, OLEDGFX_COLUMN_2);
        oledgfx_draw_hline(&ssd, 9, 3);
        oledgfx_draw_string(&ssd, "Accel", OLEDGFX_LINE_2, OLEDGFX_COLUMN_1);
        snprintf(buffer, sizeof(buffer), "x=%.1f", mpu_data.accel_x);
        oledgfx_draw_string(&ssd, buffer, OLEDGFX_LINE_4, OLEDGFX_COLUMN_0+4);
        snprintf(buffer, sizeof(buffer), "y=%.1f", mpu_data.accel_y);
        oledgfx_draw_string(&ssd, buffer, OLEDGFX_LINE_5, OLEDGFX_COLUMN_0+4);
        snprintf(buffer, sizeof(buffer), "z=%.1f", mpu_data.accel_z);
        oledgfx_draw_string(&ssd, buffer, OLEDGFX_LINE_6, OLEDGFX_COLUMN_0+4);
        oledgfx_draw_hline(&ssd, 25, 1);
        oledgfx_draw_string(&ssd, "Gyro", OLEDGFX_LINE_2, OLEDGFX_COLUMN_10);
        snprintf(buffer, sizeof(buffer), "x=%.1f", mpu_data.gyro_x);
        oledgfx_draw_string(&ssd, buffer, OLEDGFX_LINE_4, OLEDGFX_COLUMN_7);
        snprintf(buffer, sizeof(buffer), "y=%.1f", mpu_data.gyro_x);
        oledgfx_draw_string(&ssd, buffer, OLEDGFX_LINE_5, OLEDGFX_COLUMN_7);
        snprintf(buffer, sizeof(buffer), "z=%.1f", mpu_data.gyro_x);
        oledgfx_draw_string(&ssd, buffer, OLEDGFX_LINE_6, OLEDGFX_COLUMN_7);
        oledgfx_render(&ssd);
        if (mount_request && !is_sd_currently_mounted) { // Se há requisição de montar E não está montado
            printf("\nMontando o SD...\n");
            run_mount();
            is_sd_currently_mounted = true; // Atualiza o estado real
            mount_request = false; // Limpa a requisição
            printf("\nEscolha o comando (h = help):  ");
        }
        else if (unmount_request && is_sd_currently_mounted) { // Se há requisição de desmontar E está montado
            printf("\nDesmontando o SD. Aguarde...\n");
            run_unmount();
            is_sd_currently_mounted = false; // Atualiza o estado real
            unmount_request = false; // Limpa a requisição
            printf("\nEscolha o comando (h = help):  ");
        }
        if(write_mpu_data)
        {
            write_mpu_data = false;
            capture_adc_data_and_save(&mpu);
            sleep_ms(500);
            printf("\nEscolha o comando (h = help):  ");
        }
        int cRxedChar = getchar_timeout_us(0);
        if (PICO_ERROR_TIMEOUT != cRxedChar)
            process_stdio(cRxedChar);

        if (cRxedChar == 'a') // Monta o SD card se pressionar 'a'
        {
            printf("\nMontando o SD...\n");
            run_mount();
            printf("\nEscolha o comando (h = help):  ");
        }
        if (cRxedChar == 'b') // Desmonta o SD card se pressionar 'b'
        {
            printf("\nDesmontando o SD. Aguarde...\n");
            run_unmount();
            printf("\nEscolha o comando (h = help):  ");
        }
        if (cRxedChar == 'c') // Lista diretórios e os arquivos se pressionar 'c'
        {
            printf("\nListagem de arquivos no cartão SD.\n");
            run_ls();
            printf("\nListagem concluída.\n");
            printf("\nEscolha o comando (h = help):  ");
        }
        if (cRxedChar == 'd') // Exibe o conteúdo do arquivo se pressionar 'd'
        {
            read_file(filename);
            printf("Escolha o comando (h = help):  ");
        }
        if (cRxedChar == 'e') // Obtém o espaço livre no SD card se pressionar 'e'
        {
            printf("\nObtendo espaço livre no SD.\n\n");
            run_getfree();
            printf("\nEspaço livre obtido.\n");
            printf("\nEscolha o comando (h = help):  ");
        }
        if (cRxedChar == 'f') // Captura dados do ADC e salva no arquivo se pressionar 'f'
        {
            capture_adc_data_and_save(&mpu);
            printf("\nEscolha o comando (h = help):  ");
        }
        if (cRxedChar == 'g') // Formata o SD card se pressionar 'g'
        {
            printf("\nProcesso de formatação do SD iniciado. Aguarde...\n");
            run_format();
            printf("\nFormatação concluída.\n\n");
            printf("\nEscolha o comando (h = help):  ");
        }
        if (cRxedChar == 'h') // Exibe os comandos disponíveis se pressionar 'h'
        {
            run_help();
        }
        sleep_ms(100);
    }
    return 0;
}