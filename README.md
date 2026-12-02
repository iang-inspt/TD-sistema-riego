# Sistema de riego automático

Proyecto para Arduino Uno que mide la humedad del suelo y controla una bomba mediante un relé. 
A la hora programada, el riego arranca si la humedad es inferior al **50 %**. Se detiene al alcanzar ese umbral o al vencer la duración configurada. El horario inicial es **12:00**, con un máximo de **2 minutos** por ciclo.

## Componentes y conexiones

| Componente | Pines del Arduino Uno |
|---|---|
| Sensor de humedad, salida analógica | `A4` |
| Módulo de relé SRD-05VDC-SL-C, señal de control | `A5` |
| LCD 16×2, señales RS, E, D4, D5, D6 y D7 | `D13`, `D12`, `A0`, `A1`, `A2`, `A3` |
| Teclado matricial 4×4, filas | `D9`, `D8`, `D7`, `D6` |
| Teclado matricial 4×4, columnas | `D5`, `D4`, `D3`, `D2` |

## Puesta en marcha

1. Abrir [riego_v1.ino](riego_v1/riego_v1.ino) en Arduino IDE con las bibliotecas `LiquidCrystal` y `Keypad` instaladas. Seleccionar **Arduino Uno** y su puerto USB, y cargar el sketch.
2. Al encender, ingresar la hora actual y los minutos. Confirmar cada campo con `#`.
3. Desde la pantalla principal, pulsar `A` para programar el riego, `B` para consultar el horario durante cuatro segundos y `C` para ajustar el reloj. Pulsar `D` para cancelar un ajuste en curso. El LCD muestra la hora, la humedad y el estado del riego o el tiempo restante.

Para calibrar el sensor, debe observarse la lectura cruda en el **Monitor Serie a 9600 baudios** con tierra seca y mojada. Ajustar `SOIL_DRY_RAW` y `SOIL_WET_RAW` en [Humedad.ino](riego_v1/Humedad.ino) con esos valores.

## Archivos del sketch

- `riego_v1.ino` setup y loop.
- `Reloj.ino` Lógica de la hora.
- `Humedad.ino` Lee y convierte la señal del sensor.
- `Riego.ino` controla el horario, la duración y el relé.
- `Interfaz.ino` gestiona el LCD y el teclado.
