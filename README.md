# IMUDatalogger [Vídeo de Apresentação](https://drive.google.com/file/d/1SyjBI3uiAHUGGXw-O5pUqA2v5MxsN8AZ/view?usp=sharing)

O **imudatalogger** é um sistema de datalogger projetado para capturar e registrar dados de aceleração e giro a partir do sensor MPU6050 nos três eixos (X, Y, Z). Os dados são armazenados em tempo real em um arquivo CSV no cartão microSD para análise posterior. O sistema oferece uma interface simples de controle via comunicação UART, feedback visual por meio de um display OLED e feedback sonoro com um buzzer.

## Objetivo 🎯

Capturar dados de aceleração e giro a partir do sensor MPU6050 e armazená-los em tempo real em um arquivo CSV no cartão microSD. O sistema também fornece uma interface de controle via UART e feedback visual/sonoro.

## Funcionalidades ⚙️

- **Interface UART:** Permite ao usuário executar várias operações, incluindo:
  - 🗂️ Montar e desmontar o cartão SD.
  - 📂 Listar arquivos no cartão SD.
  - 📄 Exibir e ler o conteúdo de arquivos de dados.
  - 💾 Exibir o espaço livre no cartão SD.
  - 📝 Capturar e gravar amostras de dados no cartão SD.
- **Feedback visual e sonoro:**
  - 🖥️ Display OLED exibe as informações e status do sistema.
  - 💡 LEDs indicam o status do sistema (amarelo durante inicialização, verde para sucesso, vermelho para erro).
  - 🔔 Buzzer emite um beep curto para operações bem-sucedidas e um beep longo em caso de erro.
  
## Arquitetura do Sistema 🏗️

### Hardware 🖥️

- **Raspberry Pi Pico W:** Controlador principal do sistema.
- **Sensor MPU6050:** Fornece dados de aceleração e giro nos três eixos (X, Y, Z) via interface I2C.
- **Cartão microSD:** Armazenamento dos dados capturados em formato CSV.
- **Display OLED SSD1306:** Exibe mensagens e valores de aceleração e giro, além de feedback visual.
- **LEDs (SMD5050):** Indicadores de status visual (amarelo, verde, vermelho).
- **Buzzer Passivo MLT8530:** Fornece feedback sonoro via PWM.
- **Botões Push:** Para interação do usuário (iniciar gravação, montar/desmontar cartão SD).
- **Módulo SPI para MicroSD:** Comunicação entre a Raspberry Pi Pico e o cartão SD.

### Software 💻

- **FatFs SPI:** Biblioteca para comunicação com o cartão SD via SPI.
- **MPU6050 Driver:** Controle do sensor via I2C.
- **Comunicação Serial UART:** Interface de controle e monitoramento.
- **Script Python (pandas):** Utilizado para mover os dados para o computador e exibi-los de forma gráfica.

## Como Usar 🛠️

### Inicialização do Sistema ⚡

Ao iniciar o sistema, o display OLED exibe a mensagem "Inicializando... Aguarde", enquanto o LED amarelo acende. Durante a inicialização, o sistema calibra o sensor MPU6050 e aplica um filtro passa-baixas para reduzir ruídos. Quando a inicialização é bem-sucedida, o LED verde acende, indicando que o sistema está pronto para operar.

### Coleta de Dados 📊

O sistema coleta dados de aceleração e giro continuamente com taxas de amostragem de 1 kHz para aceleração e 8 kHz para giroscópio. Esses dados são armazenados em tempo real no cartão microSD no formato CSV com a seguinte estrutura de cabeçalho:

```bash
accel_x, accel_y, accel_z, gyro_x, gyro_y, gyro_z
```

### Controle do Cartão SD 💾

O usuário pode montar ou desmontar o cartão SD de maneira segura com os botões ou comandos UART:

- **Botão A:** Inicia a gravação dos dados.
- **Botão B:** Monta ou desmonta o cartão SD.
- **Comandos UART:** Montar (`a`) ou desmontar (`b`) o cartão SD.

### Comandos UART ⌨️

A interface UART permite que o usuário envie comandos para o sistema, como:

| Tecla | Função                                        |
|-------|-----------------------------------------------|
| **a** | Monta o cartão SD (mount)                    |
| **b** | Desmonta o cartão SD (unmount)               |
| **c** | Lista os arquivos no cartão SD (ls)          |
| **d** | Lê e exibe o conteúdo do arquivo `mpu6050.csv` |
| **e** | Exibe o espaço livre no cartão SD (getfree)  |
| **f** | Captura 128 amostras de dados e grava no arquivo `mpu6050.csv` |
| **h** | Exibe os comandos disponíveis (help)         |

### Feedback Visual e Sonoro 🔊

- **LED Verde 🟢:** Indica operação bem-sucedida.
- **LED Amarelo 🟡:** Aparece durante a inicialização.
- **LED Vermelho 🔴:** Aparece em casos de erro no sistema.
- **Buzzer 🔔:** Emite um beep curto em operações bem-sucedidas e um beep longo em casos de erro.

### Modos de Operação 🕹️

1. **Modo Normal 🟢:** O sistema coleta e grava os dados no cartão SD enquanto exibe informações no display OLED.
2. **Modo de Erro 🔴:** Em caso de erro, o LED vermelho acende, um beep longo é emitido e uma mensagem de erro é exibida no display OLED.

## Estrutura do Código 🧑‍💻

### Uso da Biblioteca Pico SDK 📚

O código é desenvolvido com o Pico SDK, que proporciona uma interface eficiente para a comunicação com o hardware, incluindo o sensor MPU6050, o cartão microSD, o display OLED e os LEDs.

### Comunicação com o Sensor MPU6050 📡

A comunicação com o sensor MPU6050 é realizada via I2C, realizando calibração, configuração da taxa de amostragem e aplicação de um filtro passa-baixas.

### Controle do Cartão MicroSD 💳

O código utiliza a biblioteca FatFs SPI para interagir com o cartão microSD via interface SPI. Os dados de aceleração e giro são armazenados no cartão em formato CSV, e o sistema verifica erros ao ler e gravar no cartão.

### Gerenciamento de Botões e Interrupções ⏲️

O sistema implementa controle de interrupções e debounce por software para garantir que os botões sejam pressionados corretamente.

### Python e Pandas para Análise de Dados 📊

Após a coleta e armazenamento dos dados no cartão SD, o usuário pode transferir os arquivos para o computador e utilizar um script Python com a biblioteca **Pandas** para gerar gráficos e realizar a análise dos dados.
