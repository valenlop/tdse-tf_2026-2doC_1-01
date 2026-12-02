<p align="center">
  <img src="fiuba.png" alt="Logo oficial de la Facultad de Ingeniería - UBA" width="40%">
</p>

# FIUBA - Electrónica - Taller de Sistemas Embebidos
## Trabajo Final - 2026-2doC - 1-01: Estación de Control Ambiental
### Memoria, Video y Código (versión preliminar)

| Padrón | Apellido, Nombre |
| :----- | :--------------- |
| 112130 | Fernandez Luna, Felipe Mateo |
| 111700 | Lopez Ruvira, Valentin |
| 111821 | Yashnyk, Kira |

Docentes: Dr. Ing. Ariel Lutenberg e Ing. Juan Manuel Cruz.

Placa base: STM32 NUCLEO-F103RB.

Repositorio: https://github.com/valenlop/tdse-tf_2026-2doC_1-01

---

## Índice

- Capítulo 1: Introducción general
- Capítulo 2: Introducción específica
- Capítulo 3: Diseño e implementación
- Capítulo 4: Ensayos y resultados
- Capítulo 5: Conclusiones
- Capítulo 6: Uso de herramientas de inteligencia artificial
- Capítulo 7: Bibliografía y referencias

---

# Capítulo 1

## Introducción general

### 1.1 Presentación y objetivo del trabajo

El trabajo consistió en el diseño y la implementación de una estación de control ambiental basada en la placa de desarrollo NUCLEO-F103RB [1], que incorpora el microcontrolador STM32F103RB (núcleo ARM Cortex-M3). El sistema adquiere la temperatura mediante un sensor LM35 y la iluminancia mediante una fotorresistencia (*Light Dependent Resistor*, LDR). A partir de los parámetros definidos por el usuario, el microcontrolador gestiona una etapa de calefacción comandada por un relé, y señaliza el estado mediante un LED RGB y un *buzzer*.

El dispositivo puede operarse de forma local, mediante un teclado de membrana de 1x4 teclas y una pantalla LCD de 16x2 caracteres, y de forma remota, mediante un módulo Bluetooth HM-10 conectado a una aplicación en un teléfono celular. Los parámetros de configuración (*SET_UP*) se almacenan en una memoria EEPROM externa con interfaz I2C, de modo que se conservan ante cortes de energía.

[COMPLETAR: 1 o 2 párrafos que expliquen por qué es importante este trabajo y cuál es su impacto, para un lector que no conoce el tema. Por ejemplo, aplicaciones en invernaderos, incubadoras o gabinetes con temperatura controlada, y el valor de detectar la apertura de la tapa por variación de luz.]

En la figura 1.1 se presenta el diagrama en bloques general del sistema. La unidad de procesamiento se vincula con las entradas (LM35, LDR y teclado), con los módulos de comunicación y memoria (HM-10, EEPROM y LCD) y con los actuadores de señalización y potencia (LED RGB, *buzzer* y relé).

<p align="center">
  <img src="Diagrama_de_bloques.jpg" alt="Diagrama en bloques del sistema" width="85%">
</p>

<p align="center"><em>Figura 1.1: Diagrama en bloques general del sistema de monitoreo y control. LM35: sensor de temperatura; LDR: fotorresistencia; HM-10: módulo Bluetooth de bajo consumo; EEPROM: memoria no volátil externa; LCD: pantalla de cristal líquido.</em></p>

### 1.2 Análisis de sistemas similares al desarrollado

Para contextualizar el trabajo se analizaron tres equipos comerciales de control ambiental, que se resumen en la tabla 1.1.

<p align="center"><em>Tabla 1.1: Productos comerciales de control ambiental analizados.</em></p>

| Producto | Control | Interfaz local | Comunicación | Limitaciones |
| :-- | :-- | :-- | :-- | :-- |
| [Incubadora Biolight IC-100](https://www.efelab.com/incubadora-indicadores-biologicos/) | PID | Pantalla táctil | Modbus | Costo elevado; sin conectividad inalámbrica directa a un teléfono celular. |
| [Termostato digital STC-1000](https://www.elitecheu.com/es/blogs/elitech-product-user-manual/elitech-stc-1000x-tempeprature-controller-user-manual) | ON/OFF | Display de 7 segmentos | Ninguna | Interfaz muy limitada; sin memoria externa de registro; sin medición de luz. |
| [Controlador Tuya Smart Wi-Fi](https://manuals.plus/ae/1005006692606237) | [COMPLETAR] | Sin interfaz física completa | Wi-Fi | Depende de servidores en la nube y de Internet; sin operación local autónoma. |

El primer producto es un equipo de alta precisión pensado para uso industrial o de laboratorio. El segundo es el controlador de temperatura más difundido en el mercado local, pero con prestaciones mínimas. El tercero se orienta a la domótica y requiere conexión permanente a la nube.

La comparación del trabajo realizado con estos productos se presenta en la sección 4.6, ya que el capítulo 1 se escribe como si el sistema aún no estuviera implementado.

### 1.3 Alcance del trabajo

El alcance del trabajo incluyó:

- La medición de temperatura y de luminosidad mediante el conversor analógico-digital (*Analog to Digital Converter*, ADC) del microcontrolador.
- El control ON/OFF con histéresis de un calefactor mediante un relé.
- La operación local mediante teclado de 1x4 teclas y pantalla LCD de 16x2 caracteres.
- La señalización del estado mediante un LED RGB y un *buzzer*.
- El almacenamiento de la temperatura objetivo y de la temperatura máxima en una memoria EEPROM externa por I2C.
- La telemetría y la configuración remotas mediante un módulo HM-10 por UART.
- El montaje del circuito sobre una placa experimental con componentes y conectores soldados.

[COMPLETAR: indicar qué quedó fuera del alcance respecto de lo planteado en la Propuesta, si corresponde.]

---

# Capítulo 2

## Introducción específica

### 2.1 Requisitos

En la tabla 2.1 se presentan los requisitos funcionales y no funcionales del sistema, definidos en la Propuesta.

<p align="center"><em>Tabla 2.1: Requisitos funcionales y no funcionales del sistema.</em></p>

| Grupo | ID | Descripción |
| :-- | :-- | :-- |
| Funcional | RF-01 | El sistema mide en tiempo real la temperatura ambiente (T) con el sensor analógico LM35 conectado al ADC del STM32. |
| Funcional | RF-02 | El sistema mide el nivel de iluminación (L) mediante un divisor de tensión formado por la LDR y un resistor de precisión. |
| Funcional | RF-03 | El sistema controla el calefactor mediante el relé aplicando una lógica ON/OFF. |
| Funcional | RF-04 | El sistema permite modificar el *setpoint* de temperatura y los umbrales desde el teclado de 1x4 teclas. |
| Funcional | RF-05 | El sistema almacena los parámetros de configuración (*SET_UP*) en la memoria EEPROM I2C externa. |
| Funcional | RF-06 | El sistema transmite la telemetría por UART hacia el módulo HM-10 cada 1000 ms. |
| Funcional | RF-07 | El sistema recibe e interpreta comandos de configuración enviados de forma remota por Bluetooth. |
| Funcional | RF-08 | El sistema activa el *buzzer* y la luz roja del LED RGB ante sobretemperatura o detección de tapa abierta. |
| No funcional | RNF-01 | El ciclo principal (*Super-Loop*) no contiene demoras bloqueantes. |
| No funcional | RNF-02 | El tiempo de ejecución por vuelta del ciclo principal es inferior a 1 ms. |
| No funcional | RNF-03 | El bus I2C del LCD y de la EEPROM trabaja a 100 kHz. |
| No funcional | RNF-04 | Todo el circuito está montado y soldado sobre la placa experimental elegida. |

[COMPLETAR: detallar los cambios de requisitos ocurridos durante el desarrollo. Respecto de la Propuesta, en el trabajo la salida de ALARMA es automática, el *SET_UP* edita además una temperatura máxima (T_max) y el comando `SET_TMAX` se agregó al protocolo Bluetooth.]

### 2.2 Casos de uso

Se definieron cuatro casos de uso, que se detallan en las tablas 2.2 a 2.5.

<p align="center"><em>Tabla 2.2: Caso de uso UC-01, monitoreo y control térmico en modo NORMAL.</em></p>

| Campo | Detalle |
| :-- | :-- |
| Disparador | El sistema se enciende o finaliza el modo *SET_UP*. |
| Precondiciones | El sistema recuperó los valores de temperatura objetivo y máxima almacenados en la EEPROM. |
| Flujo principal | 1. El microcontrolador adquiere las lecturas del LM35 y de la LDR mediante el ADC.<br>2. Se actualizan la temperatura y la luz en la pantalla LCD.<br>3. Si la temperatura medida es menor que el *setpoint* menos la histéresis, se activa el relé del calefactor.<br>4. El LED RGB se ilumina en verde, o en azul si el calefactor está activo.<br>5. Se transmite la trama de telemetría por UART hacia el HM-10. |
| Flujos alternativos | a. La temperatura supera el límite máximo o la luz supera el umbral: se desactiva el relé y se pasa al estado ALARMA. |

<p align="center"><em>Tabla 2.3: Caso de uso UC-02, configuración de temperaturas en SET_UP.</em></p>

| Campo | Detalle |
| :-- | :-- |
| Disparador | El usuario presiona la tecla de SETUP del teclado o envía el comando `MODE=SETUP` por Bluetooth. |
| Precondiciones | El sistema opera en modo NORMAL, HEATING o ALARMA. |
| Flujo principal | 1. El sistema pasa al estado SET_UP y el LED RGB se ilumina en amarillo.<br>2. El LCD muestra el menú de edición de la temperatura objetivo.<br>3. El usuario incrementa o decrementa el valor con las teclas de navegación, en pasos de 0,5 °C.<br>4. El usuario avanza a la edición de la temperatura máxima y confirma con la tecla de guardado.<br>5. El microcontrolador escribe los nuevos parámetros en la EEPROM por I2C.<br>6. El sistema retorna al estado NORMAL con los nuevos valores. |
| Flujos alternativos | a. El usuario cancela con la tecla de cancelar: se descartan los cambios y se vuelve a NORMAL.<br>b. Transcurren 10 s sin pulsar teclas: se descartan los cambios, se muestra "TIEMPO AGOTADO" y se vuelve a NORMAL.<br>c. Falla la escritura en la EEPROM: se muestra "ERROR EEPROM" y se mantienen los valores previos en RAM. |

<p align="center"><em>Tabla 2.4: Caso de uso UC-03, gestión de alarma y tapa abierta.</em></p>

| Campo | Detalle |
| :-- | :-- |
| Disparador | La temperatura supera el valor máximo o la lectura de la LDR supera el umbral de luz. |
| Precondiciones | El sistema está en modo NORMAL o HEATING. |
| Flujo principal | 1. La máquina de estados detecta la condición de falla y pasa al estado ALARMA.<br>2. Se apaga la salida del relé.<br>3. El LED RGB pasa a rojo intermitente.<br>4. El *buzzer* suena de forma pulsante (500 ms encendido y 500 ms apagado).<br>5. El LCD muestra "ALT TEMP!" o "TAPA ABIERTA!".<br>6. Se envía la notificación de alerta por Bluetooth. |
| Flujos alternativos | a. El usuario silencia el *buzzer* con la tecla de silenciado: se mantienen el LED rojo y el mensaje en el LCD.<br>b. La temperatura vuelve a un valor seguro (menor o igual a la temperatura máxima menos la histéresis) y la luz vuelve por debajo del umbral: el sistema vuelve automáticamente a NORMAL. |

<p align="center"><em>Tabla 2.5: Caso de uso UC-04, telemetría y control remoto por Bluetooth.</em></p>

| Campo | Detalle |
| :-- | :-- |
| Disparador | Se establece un enlace Bluetooth entre la aplicación del teléfono y el HM-10. |
| Precondiciones | El HM-10 está energizado y el USART1 del STM32 está inicializado a 9600 baudios. |
| Flujo principal | 1. El firmware transmite cada 1000 ms una trama con el estado (temperatura, luz, temperaturas objetivo y máxima, estado del relé y modo del sistema).<br>2. La aplicación procesa la trama y actualiza su pantalla.<br>3. El operador envía un comando de texto, por ejemplo `SET_T=27.5`.<br>4. La recepción por UART, no bloqueante y por interrupciones, almacena los caracteres en un *buffer*.<br>5. Al recibir el terminador de línea se valida el comando y se actualiza el parámetro.<br>6. Se envía la confirmación `ACK`. |
| Flujos alternativos | a. Comando no reconocido o fuera de rango: se descarta la trama y se responde `NACK: INVALID_CMD`. |

### 2.3 Descripción de los componentes utilizados

En esta sección se describen los componentes de hardware que se utilizaron pero que no fueron diseñados en el trabajo.

#### 2.3.1 Placa NUCLEO-F103RB

La placa NUCLEO-F103RB [1] integra el microcontrolador STM32F103RB, con núcleo ARM Cortex-M3, 128 KB de memoria FLASH y 20 KB de memoria RAM [2], e incluye un programador y depurador ST-LINK. En el trabajo el reloj del sistema se configuró a 64 MHz, a partir del oscilador interno HSI y el PLL. [COMPLETAR: justificar la elección y agregar la figura de la placa.]

#### 2.3.2 Sensor de temperatura LM35

El LM35 entrega una tensión proporcional a la temperatura, con una sensibilidad de 10 mV/°C [3]. Se alimenta con 5 V y su salida se conecta al canal 0 del ADC1. Con una referencia de 3,3 V y un conversor de 12 bits, cada cuenta equivale a aproximadamente 0,08 °C. [COMPLETAR: figura del módulo.]

#### 2.3.3 Sensor de luz LDR

La LDR forma un divisor de tensión con un resistor de 10 kΩ, y su punto medio se conecta al canal 1 del ADC1. [COMPLETAR: figura del módulo y aclarar el sentido de la variación, ver observación sobre la inversión de la lectura en la sección 3.2.2.]

#### 2.3.4 Pantalla LCD de 16x2 con adaptador PCF8574

La pantalla LCD de 16x2 caracteres utiliza un adaptador PCF8574 que permite manejarla por I2C con solo dos señales, en la dirección 0x27. [COMPLETAR: confirmar el controlador de la pantalla y agregar figura.]

#### 2.3.5 Memoria EEPROM

La memoria EEPROM externa se comunica por I2C, comparte el bus con la pantalla LCD y responde en la dirección 0x50, con direccionamiento de memoria de 16 bits. [COMPLETAR: modelo exacto entregado por la cátedra, capacidad y figura.]

#### 2.3.6 Módulo Bluetooth HM-10

El HM-10 es un módulo Bluetooth de bajo consumo (*Bluetooth Low Energy*, BLE) que se comunica con el microcontrolador por UART a 9600 baudios, con 8 bits de datos, sin paridad y con 1 bit de parada. [COMPLETAR: aplicación utilizada en el teléfono y figura del módulo.]

#### 2.3.7 Otros componentes

[COMPLETAR: módulo de relé (activo en alto o en bajo), resistencia calefactora, LED RGB de cátodo común, *buzzer* activo, teclado de membrana de 1x4 teclas y, si corresponde, *dip switch*.]

---

# Capítulo 3

## Diseño e implementación

### 3.1 Hardware del sistema

#### 3.1.1 Asignación de pines

En la tabla 3.1 se detalla la conexión de cada componente con la placa NUCLEO-F103RB.

<p align="center"><em>Tabla 3.1: Asignación de pines del sistema.</em></p>

| Componente | Señal | Pin STM32 | Conector de la placa | Notas |
| :-- | :-- | :-- | :-- | :-- |
| LM35 | Vout | PA0 (ADC1_IN0) | CN8, A0 | Alimentado con 5 V. |
| LDR | Punto medio del divisor | PA1 (ADC1_IN1) | CN7, pin 30 | LDR a 3,3 V y 10 kΩ a GND. |
| Teclado 1x4 | Tecla 1 (+ y silenciar) | PA8 | CN9, D7 | Entrada con *pull-up* interno. |
| Teclado 1x4 | Tecla 2 (−) | PB10 | CN9, D6 | Entrada con *pull-up* interno. |
| Teclado 1x4 | Tecla 3 (SETUP y guardar) | PB5 | CN9, D4 | Entrada con *pull-up* interno. |
| Teclado 1x4 | Tecla 4 (cancelar) | PC0 | CN8, A5 | Entrada con *pull-up* interno. |
| LED RGB | R | PA6 | CN5, D12 | Cátodo común, resistencia de aproximadamente 220 Ω. |
| LED RGB | G | PA7 | CN5, D11 | Cátodo común, resistencia de aproximadamente 220 Ω. |
| LED RGB | B | PB6 | CN5, D10 | Cátodo común, resistencia de aproximadamente 220 Ω. |
| *Buzzer* activo | Positivo | PC7 | CN5, D9 | Con transistor si consume más de aproximadamente 8 mA. |
| Módulo relé | IN | PB0 | CN8, A3 | |
| HM-10 | TXD | PA10 (USART1_RX) | CN9, D2 | 9600 baudios, 8N1. |
| HM-10 | RXD | PA9 (USART1_TX) | CN5, D8 | 9600 baudios, 8N1. |
| HM-10 | STATE (opcional) | PC1 | CN8, A4 | Desactivado por defecto. |
| LCD con PCF8574 | SDA | PB9 (I2C1_SDA) | CN5, D14 | Dirección 0x27 (0x3F con PCF8574A). |
| LCD con PCF8574 | SCL | PB8 (I2C1_SCL) | CN5, D15 | I2C1 remapeado, 100 kHz. |
| EEPROM | SDA y SCL | PB9 y PB8 | CN5, D14 y D15 | Mismo bus que el LCD, dirección 0x50. |
| EEPROM | A0, A1, A2 y WP | GND | CN6, GND | |
| LED de la placa (LD2) | Ánodo | PA5 | CN5, D13 | Indicador de funcionamiento (*heartbeat*). |

[COMPLETAR: si el trabajo incluye *dip switch*, agregar su conexión. La cátedra lo exige como hardware obligatorio y no figura en la Propuesta, en el pinout ni en el firmware.]

#### 3.1.2 Esquema eléctrico y vistas de cableado

El esquema eléctrico del sistema se presenta en la figura 3.1, y las vistas del cableado sobre la placa experimental se presentan en las figuras 3.2 y 3.3.

[COMPLETAR: insertar la figura 3.1 (esquema eléctrico), con su epígrafe, y las fotografías del montaje soldado (figuras 3.2 y 3.3). No se utilizaron *protoboard* ni cables Dupont en la versión final.]

#### 3.1.3 Alimentación

[COMPLETAR: componentes alimentados con 3,3 V (LDR y HM-10 según el módulo) y con 5 V (LM35, LCD con PCF8574 y módulo de relé), y justificación. Las mediciones de consumo se presentan en la sección 4.4.4.]

### 3.2 Firmware del sistema

#### 3.2.1 Arquitectura: ejecutivo cíclico y *Event-Triggered System*

El firmware fue desarrollado en lenguaje C con la biblioteca HAL de STMicroelectronics, sin sistema operativo (*bare metal*), con un ejecutivo cíclico (*Super-Loop*) del tipo *Event-Triggered System*. La base de tiempo es un *tick* de 1 ms generado por el *SysTick* y atendido mediante una *callback*, que incrementa un contador consumido por el ciclo principal en `app_update()`. Cada tarea cuenta con una función de inicialización y una de actualización, y las tareas que reciben eventos tienen su propia cola.

En cada *tick* se ejecutan las tareas en el orden de la tabla 3.2. Las tareas son de código no bloqueante: los tiempos internos (muestreo, parpadeos, refresco, telemetría) se resuelven con contadores en milisegundos y no con demoras. La única demora bloqueante del programa se encuentra en la inicialización del LCD.

<p align="center"><em>Tabla 3.2: Tareas del sistema, en orden de ejecución.</em></p>

| Tarea | Archivo | Función | Tiempos internos |
| :-- | :-- | :-- | :-- |
| task_button | task_button.c | Lectura de las 4 teclas con antirrebote. | Antirrebote de 20 ms. |
| task_sensor | task_sensor.c | Adquisición de LM35 y LDR por ADC; genera EV_SENSE_TICK. | Muestreo cada 10 ms; promedio de 10 muestras; evento cada 100 ms. |
| task_actuator | task_actuator.c | Salidas de LED RGB, relé, *buzzer* y LED de la placa. | Semiperíodo de parpadeo de 500 ms. |
| task_display | task_display.c | Escritura no bloqueante en el LCD. | Un carácter por milisegundo; mensajes de 2 s. |
| task_signaling | task_signaling.c | Colores del LED RGB, relé y *buzzer* según el modo. | Parpadeo de alarma cada 500 ms. |
| task_ui | task_ui.c | Interpretación de teclas, menú de *SET_UP* y pantallas. | Refresco cada 500 ms; *timeout* de *SET_UP*. |
| task_bluetooth | task_bluetooth.c | Telemetría, análisis de comandos y alertas. | Telemetría cada 1000 ms. |
| task_system | task_system.c | Máquina de estados principal. | Guiada por eventos. |

El orden de ejecución garantiza que toda tarea que recibe eventos tenga su cola inicializada antes de que otra le envíe un evento durante su propia inicialización.

En la figura 3.2 se presenta la arquitectura de software.

[COMPLETAR: insertar la figura 3.2 (diagrama de la arquitectura de software, con las tareas y las colas de eventos) con su epígrafe.]

#### 3.2.2 Modos de operación y máquina de estados principal

El sistema cuenta con los modos de operación NORMAL (con el subestado HEATING), SET_UP y ALARMA. El comportamiento se modeló con máquinas de estado (*statecharts*), a partir de las cuales se escribió el código. Todos los estados llevan el prefijo ST_.

La máquina de estados principal (task_system) posee los estados ST_SYS_INIT, ST_SYS_NORMAL, ST_SYS_HEATING, ST_SYS_SET_UP y ST_SYS_ALARMA, y se presenta en la figura 3.3.

[COMPLETAR: insertar la figura 3.3 (statechart de task_system) con su epígrafe.]

En la tabla 3.3 se detallan sus transiciones. Cuando se cumplen simultáneamente la condición de alarma y otra, se evalúa primero la alarma, por seguridad.

<p align="center"><em>Tabla 3.3: Transiciones de la máquina de estados principal.</em></p>

| Estado origen | Evento y condición | Estado destino |
| :-- | :-- | :-- |
| ST_SYS_INIT | EV_INIT_DONE (primera medición válida) | ST_SYS_NORMAL |
| ST_SYS_NORMAL | EV_SENSE_TICK [T_medida > T_max o LDR_val > UMBRAL_LUZ] | ST_SYS_ALARMA |
| ST_SYS_NORMAL | EV_SENSE_TICK [T_medida < T_set − dT] | ST_SYS_HEATING |
| ST_SYS_NORMAL | EV_REQ_SETUP | ST_SYS_SET_UP |
| ST_SYS_HEATING | EV_SENSE_TICK [T_medida > T_max o LDR_val > UMBRAL_LUZ] | ST_SYS_ALARMA |
| ST_SYS_HEATING | EV_SENSE_TICK [T_medida ≥ T_set] | ST_SYS_NORMAL |
| ST_SYS_HEATING | EV_REQ_SETUP | ST_SYS_SET_UP |
| ST_SYS_SET_UP | EV_REQ_SAVE (guarda T_set y T_max en EEPROM) | ST_SYS_NORMAL |
| ST_SYS_SET_UP | EV_REQ_NORMAL (cancelar) | ST_SYS_NORMAL |
| ST_SYS_SET_UP | EV_SETUP_TIMEOUT | ST_SYS_NORMAL |
| ST_SYS_ALARMA | EV_SENSE_TICK [T_medida ≤ T_max − dT y LDR_val ≤ UMBRAL_LUZ] | ST_SYS_NORMAL |
| ST_SYS_ALARMA | EV_REQ_SETUP | ST_SYS_SET_UP |

Además, en NORMAL, HEATING y ALARMA los eventos EV_REQ_SET_PARAM y EV_REQ_SET_TMAX, provenientes de Bluetooth, actualizan T_set y T_max y los guardan en la EEPROM. Si la escritura falla, se mantiene el valor previo y se muestra el mensaje "ERROR EEPROM".

La salida de la alarma es automática: el sistema vuelve a NORMAL cuando la temperatura baja de T_max menos la histéresis dT y la luz vuelve por debajo del umbral. El valor de dT define también la histéresis de calefacción.

La lectura de la LDR se convierte en el firmware como la diferencia entre el fondo de escala del ADC (4095 cuentas) y las cuentas medidas, y la alarma de tapa abierta se dispara cuando ese valor supera el umbral. [COMPLETAR: aclarar con el montaje físico si, con la LDR conectada a 3,3 V, esta inversión corresponde a "mayor luz, mayor valor" y cuál es el umbral final utilizado.]

#### 3.2.3 Señalización

La máquina de estados de señalización (task_signaling) comanda el LED RGB, el relé y el *buzzer* según el modo del sistema, como se resume en la tabla 3.4.

<p align="center"><em>Tabla 3.4: Salidas de señalización según el modo.</em></p>

| Modo | LED RGB | Relé | *Buzzer* |
| :-- | :-- | :-- | :-- |
| INIT | Apagado | Apagado | Apagado |
| NORMAL | Verde | Apagado | Apagado |
| HEATING | Azul | Encendido | Apagado |
| SET_UP | Amarillo | Apagado | Apagado |
| ALARMA | Rojo intermitente (500 ms) | Apagado | Pulsante (500 ms), silenciable |

[COMPLETAR: insertar la figura del statechart de señalización y del actuador (task_actuator), con sus epígrafes.]

#### 3.2.4 Interfaz de usuario local

La interfaz local se compone de la tarea task_ui, que interpreta las teclas según el modo, y de task_display, que escribe en el LCD un carácter por milisegundo para no bloquear el ciclo principal. En la tabla 3.5 se resume la función de cada tecla.

<p align="center"><em>Tabla 3.5: Función de las teclas según el modo.</em></p>

| Tecla | NORMAL y HEATING | SET_UP (edición) | ALARMA |
| :-- | :-- | :-- | :-- |
| Tecla 1 | Sin función | Incrementa 0,5 °C | Silencia el *buzzer* |
| Tecla 2 | Sin función | Decrementa 0,5 °C | Sin función |
| Tecla 3 | Entra a SET_UP | Pasa de T_set a T_max; en T_max guarda | Entra a SET_UP |
| Tecla 4 | Sin función | Cancela | Sin función |

La edición recorre dos pantallas: "SETUP 1/2 T min" para la temperatura objetivo y "SETUP 2/2 T max" para la temperatura máxima. Las pantallas de monitoreo muestran la temperatura medida, la temperatura objetivo, el valor de luz y el estado, y se refrescan cada 500 ms. [COMPLETAR: fotografías de cada pantalla y figura del statechart de task_ui y de task_display.]

#### 3.2.5 Almacenamiento en EEPROM

Se almacena un registro de 8 bytes al comienzo de la memoria, con el siguiente formato: dos bytes de identificación (0xA5 y 0x5A), la temperatura objetivo y la temperatura máxima como enteros de 16 bits en décimas de grado, y un byte de verificación calculado como el complemento de la suma de los seis bytes anteriores. Al iniciar, el sistema lee el registro. Si la lectura falla o los datos son inválidos, se conservan los valores por defecto y se intenta escribirlos. Las escrituras no esperan el ciclo interno de escritura de la memoria, de unos 5 ms.

#### 3.2.6 Adquisición analógica

El ADC1 se configuró con un tiempo de muestreo de 239,5 ciclos y un reloj de 10,67 MHz. Cada 10 ms se convierten ambos canales por consulta (*polling*) con un tiempo máximo de espera de 1 ms, y cada 10 muestras se calcula un promedio que genera el evento EV_SENSE_TICK, es decir, una medición cada 100 ms. La temperatura se calcula como la tensión medida dividida por 10 mV/°C.

#### 3.2.7 Comunicación Bluetooth

La comunicación con el HM-10 utiliza el USART1 a 9600 baudios, con recepción por interrupciones. Los comandos son líneas de texto y se resumen en la tabla 3.6.

<p align="center"><em>Tabla 3.6: Comandos y mensajes del protocolo Bluetooth.</em></p>

| Mensaje | Sentido | Función | Respuesta |
| :-- | :-- | :-- | :-- |
| `T=23.5;L=512;TS=25.0;TM=40.0;R=0;M=NORMAL` | Placa a celular | Telemetría cada 1000 ms | |
| `SET_T=27.5` | Celular a placa | Modifica la temperatura objetivo | `ACK` o `NACK: INVALID_CMD` |
| `SET_TMAX=40.0` | Celular a placa | Modifica la temperatura máxima | `ACK` o `NACK: INVALID_CMD` |
| `MODE=SETUP` | Celular a placa | Pasa al modo SET_UP | `ACK` |
| `ALERTA: ALT TEMP!` | Placa a celular | Alerta por sobretemperatura | |
| `ALERTA: TAPA ABIERTA!` | Placa a celular | Alerta por apertura de tapa | |

[COMPLETAR: verificar el formato exacto de la telemetría con una captura del terminal. El pin STATE del HM-10 no se utilizó; el enlace se considera siempre activo.]

#### 3.2.8 Bajo consumo

[COMPLETAR: el código incluye la instrucción de modo *sleep* (`HAL_PWR_EnterSLEEPMode` con WFI) al final de cada vuelta, pero se encuentra comentada. Para cumplir el requisito de bajo consumo y poder medir el consumo con y sin esta función, habilitarla y describir aquí la estrategia: *sleep* entre *ticks* y despertar por *SysTick* o por recepción del USART1.]

#### 3.2.9 Fragmentos de código relevantes

En el código 3.1 se presenta [COMPLETAR: qué se explica, por ejemplo el despachador de tareas de `app_update()` con la medición de tiempos]. En las líneas [X] a [Y] se [COMPLETAR].

<p align="center"><em>Código 3.1: [COMPLETAR: título].</em></p>

```c
/* [COMPLETAR: fragmento con las líneas numeradas relevantes] */
```

#### 3.2.10 Repositorio

El código completo se encuentra en https://github.com/valenlop/tdse-tf_2026-2doC_1-01, en el mismo *branch* que esta memoria. El proyecto se organiza en el directorio `app`, con las tareas en `app/src` y sus declaraciones en `app/inc`, y el código generado por STM32CubeMX en `Core`.

---

# Capítulo 4

## Ensayos y resultados

### 4.1 Pruebas funcionales del hardware

En la tabla 4.1 se resumen los ensayos funcionales de hardware.

<p align="center"><em>Tabla 4.1: Ensayos funcionales de hardware.</em></p>

| Ensayo | Procedimiento | Resultado obtenido | Estado |
| :-- | :-- | :-- | :-- |
| Continuidad del circuito soldado | [COMPLETAR] | | |
| LM35 | [COMPLETAR: comparación con un termómetro de referencia] | | |
| LDR | [COMPLETAR] | | |
| Teclado 1x4 | [COMPLETAR] | | |
| LCD con PCF8574 | [COMPLETAR] | | |
| EEPROM | [COMPLETAR] | | |
| HM-10 | [COMPLETAR] | | |
| Relé y resistencia calefactora | [COMPLETAR] | | |
| LED RGB y *buzzer* | [COMPLETAR] | | |

[COMPLETAR: incluir fotografías como evidencia de que los ensayos se realizaron.]

### 4.2 Pruebas funcionales del firmware

<p align="center"><em>Tabla 4.2: Ensayos funcionales de firmware.</em></p>

| Ensayo | Procedimiento | Resultado obtenido | Estado |
| :-- | :-- | :-- | :-- |
| Antirrebote de las teclas | [COMPLETAR] | | |
| Adquisición y promedio del ADC | [COMPLETAR] | | |
| Calefacción con histéresis | [COMPLETAR] | | |
| Alarma por temperatura | [COMPLETAR] | | |
| Alarma por tapa abierta | [COMPLETAR] | | |
| Salida automática de ALARMA | [COMPLETAR] | | |
| Edición y guardado en SET_UP | [COMPLETAR] | | |
| Cancelación y *timeout* de SET_UP (10 s) | [COMPLETAR] | | |
| Persistencia tras reinicio | [COMPLETAR] | | |
| Comandos Bluetooth válidos e inválidos | [COMPLETAR] | | |
| Telemetría cada 1000 ms | [COMPLETAR] | | |

### 4.3 Pruebas de integración

Las pruebas de integración verifican el funcionamiento conjunto de todos los módulos según los casos de uso de la sección 2.2. El video del trabajo funcionando se encuentra en [COMPLETAR: link al video].

<p align="center"><em>Tabla 4.3: Pruebas de integración por caso de uso.</em></p>

| Caso de uso | Escenario ensayado | Resultado esperado | Resultado obtenido | Estado |
| :-- | :-- | :-- | :-- | :-- |
| UC-01 | Calefacción con temperatura bajo el *setpoint* | [COMPLETAR] | | |
| UC-02 | Edición y guardado de T_set y T_max | [COMPLETAR] | | |
| UC-03 | Sobretemperatura, tapa abierta y salida automática | [COMPLETAR] | | |
| UC-04 | Telemetría y comandos remotos | [COMPLETAR] | | |

### 4.4 Mediciones de desempeño

#### 4.4.1 Uso de memoria

En la figura 4.1 se presenta la salida de *Console* y *Build Analyzer* de la versión definitiva, y en la tabla 4.4 se resume la asignación de memoria. La FLASH del STM32F103RB es de 131 072 B y la RAM de 20 480 B.

[COMPLETAR: insertar la figura 4.1 con su epígrafe.]

<p align="center"><em>Tabla 4.4: Asignación de memoria de la versión definitiva.</em></p>

| Elemento | Tamaño (B) | Porcentaje |
| :-- | :-- | :-- |
| *text* | [COMPLETAR] | |
| *data* | [COMPLETAR] | |
| *bss* | [COMPLETAR] | |
| FLASH (*text* + *data*) | [COMPLETAR] | [COMPLETAR] % |
| RAM (*data* + *bss*) | [COMPLETAR] | [COMPLETAR] % |

#### 4.4.2 Tiempos de ejecución (WCET)

El tiempo de ejecución de cada tarea se midió con el contador de ciclos del *Data Watchpoint and Trace* (DWT) del Cortex-M3. En `app_update()` el contador se reinicia antes de cada tarea y, al terminar, se registran el último tiempo de ejecución, el mejor caso (BCET), el peor caso (WCET) y el número de ejecuciones en el arreglo `task_dta_list`. Las mediciones se tomaron [COMPLETAR: condiciones de la medición, por ejemplo ventana de tiempo y escenario: reposo, calefacción, edición en SET_UP, escritura en EEPROM y alarma].

<p align="center"><em>Tabla 4.5: Tiempo de ejecución en el peor caso (*Worst Case Execution Time*, WCET) de cada tarea.</em></p>

| Tarea | Período (µs) | Promedio (µs) | WCET (µs) |
| :-- | :-- | :-- | :-- |
| task_button | 1000 | [COMPLETAR] | [COMPLETAR] |
| task_sensor | 1000 | [COMPLETAR] | [COMPLETAR] |
| task_actuator | 1000 | [COMPLETAR] | [COMPLETAR] |
| task_display | 1000 | [COMPLETAR] | [COMPLETAR] |
| task_signaling | 1000 | [COMPLETAR] | [COMPLETAR] |
| task_ui | 1000 | [COMPLETAR] | [COMPLETAR] |
| task_bluetooth | 1000 | [COMPLETAR] | [COMPLETAR] |
| task_system | 1000 | [COMPLETAR] | [COMPLETAR] |

[COMPLETAR: analizar especialmente task_display (escritura de un byte por I2C en cada milisegundo mientras se redibuja) y task_sensor (conversiones por *polling*), y verificar que la suma de los tiempos sea menor que 1 ms (RNF-02).]

#### 4.4.3 Factor de uso de la CPU

El factor de uso de la CPU se calculó con la ecuación (4.1), donde C<sub>i</sub> es el WCET de la tarea i y T<sub>i</sub> su período, igual a 1000 µs para todas las tareas.

$$U = \sum_{i=1}^{n} \frac{C_i}{T_i} \tag{4.1}$$

[COMPLETAR: reemplazar con los valores de la tabla 4.5 y presentar el resultado.]

#### 4.4.4 Consumo

[COMPLETAR: medición con miliamperímetro y osciloscopio en las alimentaciones de 3,3 V y 5 V, sin y con bajo consumo.]

<p align="center"><em>Tabla 4.6: Consumo del sistema sin y con bajo consumo.</em></p>

| Alimentación | Modo | Sin bajo consumo (mA) | Con bajo consumo (mA) |
| :-- | :-- | :-- | :-- |
| 3,3 V | NORMAL | [COMPLETAR] | [COMPLETAR] |
| 5 V | NORMAL | [COMPLETAR] | [COMPLETAR] |
| 5 V | HEATING | [COMPLETAR] | [COMPLETAR] |
| 5 V | ALARMA | [COMPLETAR] | [COMPLETAR] |

### 4.5 Cumplimiento de requisitos

<p align="center"><em>Tabla 4.7: Cumplimiento de los requisitos de la tabla 2.1.</em></p>

| ID | Requisito (resumen) | Estado | Comentarios |
| :-- | :-- | :-- | :-- |
| RF-01 | Medición de temperatura con LM35 | [COMPLETAR] | |
| RF-02 | Medición de luz con LDR | [COMPLETAR] | |
| RF-03 | Control ON/OFF del calefactor | [COMPLETAR] | |
| RF-04 | Edición del *setpoint* desde el teclado | [COMPLETAR] | |
| RF-05 | Parámetros en EEPROM | [COMPLETAR] | |
| RF-06 | Telemetría cada 1000 ms | [COMPLETAR] | |
| RF-07 | Comandos por Bluetooth | [COMPLETAR] | |
| RF-08 | Alarma sonora y visual | [COMPLETAR] | |
| RNF-01 | Sin demoras bloqueantes | [COMPLETAR] | |
| RNF-02 | Vuelta del *Super-Loop* menor a 1 ms | [COMPLETAR] | |
| RNF-03 | I2C a 100 kHz | [COMPLETAR] | |
| RNF-04 | Montaje soldado sobre placa experimental | [COMPLETAR] | |

### 4.6 Comparación con otros sistemas similares

En la tabla 4.8 se compara el trabajo realizado con los productos analizados en la sección 1.2.

<p align="center"><em>Tabla 4.8: Comparación del trabajo realizado con sistemas similares.</em></p>

| Característica | Trabajo realizado | Biolight IC-100 | STC-1000 | Tuya Smart Wi-Fi |
| :-- | :-- | :-- | :-- | :-- |
| Operación local autónoma | Sí (LCD y teclado) | Sí | Sí | No |
| Comunicación inalámbrica directa | Bluetooth | No | No | Wi-Fi (con nube) |
| Memoria no volátil de parámetros | EEPROM externa | [COMPLETAR] | [COMPLETAR] | [COMPLETAR] |
| Medición de luz | Sí | [COMPLETAR] | No | [COMPLETAR] |
| Tipo de control | ON/OFF con histéresis | PID | ON/OFF | [COMPLETAR] |
| Costo aproximado | [COMPLETAR] | [COMPLETAR] | [COMPLETAR] | [COMPLETAR] |

[COMPLETAR: discusión de ventajas y desventajas.]

### 4.7 Documentación del desarrollo realizado

<p align="center"><em>Tabla 4.9: Documentación generada durante el desarrollo.</em></p>

| Documento | Ubicación | Estado |
| :-- | :-- | :-- |
| Propuesta | Propuesta.md | Entregada |
| Informe de avance | Informe_de_Avance.md | [COMPLETAR] |
| Esquema eléctrico | [COMPLETAR] | [COMPLETAR] |
| *Statecharts* | [COMPLETAR] | [COMPLETAR] |
| Código fuente | `app` y `Core` | Entregado |

---

# Capítulo 5

## Conclusiones

### 5.1 Resultados obtenidos

Los principales aportes del trabajo realizado fueron:

- [COMPLETAR: logro 1.]
- [COMPLETAR: logro 2.]
- [COMPLETAR: logro 3.]

### 5.2 Próximos pasos

[COMPLETAR: mejoras futuras, de forma breve. Por ejemplo, control proporcional en lugar de ON/OFF, reemplazo del *polling* del ADC por DMA y habilitación del pin STATE del HM-10.]

---

# Capítulo 6

## Uso de herramientas de inteligencia artificial

[COMPLETAR Y VERIFICAR: describir de forma honesta qué herramientas se utilizaron y para qué. Borrador: se utilizó el asistente Claude, de Anthropic, para el armado y la revisión de las máquinas de estado, la unificación de nombres de eventos, estados y variables entre ellas, la revisión del código generado a partir de ellas y la redacción de la estructura de esta memoria. El equipo revisó y adaptó todas las propuestas antes de incorporarlas. Agregar cualquier otro uso.]

<p align="center"><em>Tabla 6.1: Uso de herramientas de inteligencia artificial.</em></p>

| Herramienta | Tarea | Qué se obtuvo | Cómo se validó |
| :-- | :-- | :-- | :-- |
| Claude | [COMPLETAR] | | |

---

# Capítulo 7

## Bibliografía y referencias

[1] STMicroelectronics. *STM32 Nucleo-64 Boards (MB1136), User Manual* [En línea]. Disponible en: https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf

[2] STMicroelectronics. *Reference Manual STM32F103xB* [En línea]. Disponible en: https://www.st.com/resource/en/reference_manual/cd00171190.pdf

[3] [COMPLETAR: hoja de datos del LM35, en formato IEEE.]

[4] O. Ridao, G. Taffernaberry, G. Stark y M. Crocce, *A Beginner's Guide to Designing Embedded System Applications on Arm Cortex-M Microcontrollers* [En línea]. Disponible en: https://www.arm.com/resources/education/books/designing-embedded-systems

[5] [COMPLETAR: hojas de datos de la EEPROM, del HM-10 y del PCF8574.]

[6] IEEE (2016, Jun 26). *IEEE Citation Reference* [En línea]. Disponible en: http://www.ieee.org/documents/ieeecitationref.pdf
