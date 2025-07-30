import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv('mpu6050.csv')

# Plotando diretamente do DataFrame
df.plot(y=['gyro_x', 'gyro_y', 'gyro_z'], title='Gyro nos 3 eixos (x,y,z)')
plt.ylabel('Gravidade (g)') # Adicionando um rotulo no eixo Y apos a chamada plot do pandas
plt.grid(True)
plt.show()

# Plotando diretamente do DataFrame
df.plot(y=['accel_x', 'accel_y', 'accel_z'], title='Aceleração nos 3 eixos (x,y,z)')
plt.ylabel('Aceleração (°/s)') # Adicionando um rotulo no eixo Y apos a chamada plot do pandas
plt.grid(True)
plt.show()