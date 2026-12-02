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

Mantener la temperatura de un recinto dentro de un rango acotado es una necesidad frecuente en ámbitos muy distintos: invernaderos y germinadores, incubadoras de huevos o de cultivos biológicos, terrarios, cámaras de fermentación y gabinetes que alojan equipos electrónicos o reactivos sensibles. En todos estos casos un apartamiento prolongado del rango (por falta de calefacción o por sobretemperatura) puede arruinar el contenido, por lo que no alcanza con calentar: también es necesario avisar cuando algo sale mal y poder ajustar los límites sin desarmar el equipo.

El trabajo agrega además la detección de apertura de la tapa a partir de la variación de luz: si el gabinete se abre, la iluminación interior aumenta y el sistema lo informa como alarma. Esto permite detectar, sin sensores adicionales, una puerta mal cerrada o una manipulación no autorizada, que en un recinto climatizado es una de las causas más comunes de pérdida de temperatura. La combinación de operación local autónoma, aviso inmediato y configuración remota desde un teléfono, con componentes de bajo costo, hace que la solución sea aplicable a pequeños productores, laboratorios educativos y usuarios domésticos.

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
| [Controlador Tuya Smart Wi-Fi](https://manuals.plus/ae/1005006692606237) | ON/OFF con histéresis (diferencial configurable) | Sin interfaz física completa | Wi-Fi | Depende de servidores en la nube y de Internet; sin operación local autónoma. |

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

Respecto de lo planteado en la Propuesta, quedaron fuera del alcance o se resolvieron de otra manera los siguientes puntos:

- La etapa de potencia del calefactor (relé y resistencia calefactora) se representó con un LED indicador en la misma salida (PB0). El firmware no cambia: conectar un módulo de relé en esa salida es directo, pero no se ensayó con una carga de potencia real.
- En lugar de una aplicación nativa para el teléfono se desarrolló una aplicación web (Web Bluetooth), alojada en el propio repositorio (`docs/index.html`), que funciona en los navegadores Chrome y Edge de Android y de computadora.
- El pin STATE del HM-10 no se utilizó: el enlace se considera siempre activo y la telemetría se transmite de forma continua.
- El modo de bajo consumo quedó implementado pero deshabilitado en la versión final (sección 3.2.8).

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

Durante el desarrollo los requisitos se ajustaron de la siguiente manera respecto de la Propuesta:

- **Salida automática de ALARMA.** En la Propuesta la alarma se reconocía con una tecla. En el trabajo, el sistema vuelve solo a NORMAL cuando la temperatura baja de la temperatura máxima menos la histéresis y la luz vuelve por debajo del umbral, igual que la transición de HEATING a NORMAL. La tecla 1 quedó solo para silenciar el *buzzer*.
- **Temperatura máxima configurable.** El *SET_UP* edita dos parámetros, la temperatura objetivo (T_set, o Tmin) y la temperatura máxima de alarma (T_max), y ambos se guardan en la EEPROM.
- **Comando `SET_TMAX` en el protocolo Bluetooth.** Se agregó para modificar T_max de forma remota. Los comandos `SET_T` y `SET_TMAX` se validan entre sí (T_set no puede superar a T_max) y se aceptan también en el estado ALARMA.
- **Selección entre sensores y presets.** Se agregó un *dip switch* que permite reemplazar cada sensor por un preset de 10 kΩ, para ensayar todos los estados sin calentar el LM35 ni modificar la iluminación.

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

La placa NUCLEO-F103RB [1] integra el microcontrolador STM32F103RB, con núcleo ARM Cortex-M3, 128 KB de memoria FLASH y 20 KB de memoria RAM [2], e incluye un programador y depurador ST-LINK. En el trabajo el reloj del sistema se configuró a 64 MHz, a partir del oscilador interno HSI y el PLL.

Se eligió porque reúne en una sola placa todos los periféricos que requiere el sistema: un ADC de 12 bits con varios canales para los dos sensores, un bus I2C para el LCD y la EEPROM, un USART libre para el HM-10 (el USART2 queda reservado para el puerto serie virtual del ST-LINK) y suficientes entradas y salidas digitales para el teclado y los actuadores. El depurador integrado permite medir tiempos de ejecución y observar variables en tiempo real sin hardware adicional, y los conectores compatibles con Arduino Uno R3 permitieron diseñar una placa de expansión (*shield*) que se enchufa directamente sobre ella. Es además la placa utilizada a lo largo de la materia.

[FIGURA PENDIENTE: foto de la placa NUCLEO-F103RB (figura 2.1).]

#### 2.3.2 Sensor de temperatura LM35

El LM35 entrega una tensión proporcional a la temperatura, con una sensibilidad de 10 mV/°C [3]. Se alimenta con 5 V y su salida se conecta al canal 0 del ADC1. Con una referencia de 3,3 V y un conversor de 12 bits, cada cuenta equivale a aproximadamente 0,08 °C. Se utilizó el módulo EM1-6603, que monta el sensor sobre una plaqueta con conector de 3 pines (salida, VCC y GND). Como la salida del LM35 no supera 1,5 V en el rango de uso, puede conectarse directamente al ADC aunque el sensor se alimente con 5 V.

[FIGURA PENDIENTE: foto del módulo LM35 (figura 2.2).]

#### 2.3.3 Sensor de luz LDR

La LDR forma un divisor de tensión con un resistor de 10 kΩ, y su punto medio se conecta al canal 1 del ADC1. Se utilizó el módulo EM5013, que incluye la LDR, el resistor del divisor y un comparador LM393 con salida digital (DO), que no se utilizó: se lee la salida analógica (AO). El módulo se alimenta con 3,3 V, ya que el pin PA1 no tolera 5 V.

En este módulo, al aumentar la luz disminuye la resistencia de la LDR y baja la tensión de la salida analógica. Por eso el firmware invierte la lectura (sección 3.2.2), de modo que en el sistema un valor mayor corresponde a más luz.

[FIGURA PENDIENTE: foto del módulo LDR (figura 2.3).]

#### 2.3.4 Pantalla LCD de 16x2 con adaptador PCF8574

La pantalla LCD de 16x2 caracteres utiliza un adaptador PCF8574 que permite manejarla por I2C con solo dos señales, en la dirección 0x27. Se utilizó el módulo EM2004, con controlador compatible con el HD44780 [7] y alimentación de 5 V. El adaptador PCF8574 [8] es un expansor de 8 bits que maneja la pantalla en modo de 4 bits (RS, E, D4 a D7 y la luz de fondo), e incluye el preset de contraste y los resistores de *pull-up* del bus I2C.

[FIGURA PENDIENTE: foto de la pantalla y del adaptador (figura 2.4).]

#### 2.3.5 Memoria EEPROM

La memoria EEPROM externa se comunica por I2C, comparte el bus con la pantalla LCD y responde en la dirección 0x50, con direccionamiento de memoria de 16 bits. Se utilizó el módulo ARD MEM256KI2C, basado en la memoria AT24C256 [5], de 256 kbit (32 KB) organizados en páginas de 64 bytes, con un tiempo de escritura interna de hasta 5 ms y una frecuencia máxima de reloj de 400 kHz. Las líneas de dirección A0 a A2 están en nivel bajo, lo que fija la dirección 0x50.

[FIGURA PENDIENTE: foto del módulo EEPROM (figura 2.5).]

#### 2.3.6 Módulo Bluetooth HM-10

El HM-10 es un módulo Bluetooth de bajo consumo (*Bluetooth Low Energy*, BLE) que se comunica con el microcontrolador por UART a 9600 baudios, con 8 bits de datos, sin paridad y con 1 bit de parada. El módulo utilizado se anuncia con el nombre "BT05" y es compatible con el HM-10 [6]: expone el servicio BLE 0xFFE0 con la característica 0xFFE1, por la que viajan los datos en ambos sentidos.

Como aplicación del teléfono se desarrolló una página web que usa la interfaz Web Bluetooth del navegador. Está publicada con GitHub Pages desde la carpeta `docs` del repositorio (https://valenlop.github.io/tdse-tf_2026-2doC_1-01/) y funciona en Chrome y Edge, en Android y en computadora. La página muestra la telemetría y permite enviar los comandos de configuración.

[FIGURA PENDIENTE: foto del módulo y captura de la aplicación web (figuras 2.6 y 2.7).]

#### 2.3.7 Otros componentes

- **Calefactor.** Se representó con un LED rojo de 5 mm y un resistor de 330 Ω conectados a la salida PB0, en lugar del módulo de relé y la resistencia calefactora (sección 1.3).
- **LED RGB.** Módulo EM2023 de cátodo común, con sus resistores limitadores incorporados. Se enciende con nivel alto en cada color.
- ***Buzzer* activo.** Módulo EM1-1513, que incluye el transistor de excitación. Se activa con nivel bajo (en el firmware, `BUZZER_ON` corresponde a `GPIO_PIN_RESET`) y se alimenta con 3,3 V, para que el nivel alto del pin lo apague por completo.
- **Teclado de membrana 1x4.** Modelo EM1-2720, con un terminal común y uno por tecla. El común se conecta a GND y las teclas a entradas con *pull-up* interno, por lo que una tecla presionada se lee como nivel bajo.
- ***Dip switch* y presets.** Un *dip switch* de 4 llaves (EM5820DS4) y dos presets de 10 kΩ permiten reemplazar cada sensor por una tensión ajustable (sección 3.1.1).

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

El *dip switch* no se conecta a ningún pin adicional del microcontrolador: se intercala entre los sensores y las entradas analógicas A0 y A1, y permite elegir para cada canal entre el sensor real y un preset de 10 kΩ conectado entre 3,3 V y GND. Su conexión se resume en la tabla 3.2. Por cada canal se cierra una sola llave; el firmware no distingue el origen de la señal.

<p align="center"><em>Tabla 3.2: Conexión del dip switch de selección de sensores.</em></p>

| Llave | Conecta | Hacia |
| :-- | :-- | :-- |
| 1 | Salida del LM35 | A0 (PA0) |
| 2 | Cursor del preset RV1 | A0 (PA0) |
| 3 | Salida analógica de la LDR | A1 (PA1) |
| 4 | Cursor del preset RV2 | A1 (PA1) |

#### 3.1.2 Esquema eléctrico y vistas de cableado

El esquema eléctrico del sistema se presenta en la figura 3.1, y las vistas del cableado sobre la placa experimental se presentan en las figuras 3.2 y 3.3.

El circuito se diseñó en KiCad 7 como una placa de expansión (*shield*) que se enchufa en los conectores Arduino de la NUCLEO-F103RB (CN5, CN6, CN8 y CN9). Cada módulo se conecta mediante una tira de pines hembra, de modo que puede reemplazarse sin desoldar. La placa es de simple faz, con todo el cobre del lado de las soldaduras, para poder fabricarla sin agujeros metalizados: mide 148,6 × 52,3 mm, con pistas de 0,4 mm (0,8 mm en alimentación) y separaciones mínimas de 0,4 mm, y los cuatro cruces que no pudieron resolverse en una sola capa se realizan con puentes de cable (JP1 a JP4). La pantalla LCD y su adaptador se ubican en el extremo que sobresale de la NUCLEO, unidos pin a pin por 16 pistas. La única conexión con cables es la del conector I2C del adaptador PCF8574, que se une con cuatro cables a la tira J6 de la placa. No se utilizó *protoboard*.

<p align="center">
  <img src="img/esquematico_shield.png" alt="Esquema eléctrico del shield" width="95%">
</p>

<p align="center"><em>Figura 3.1: Esquema eléctrico de la placa de expansión (shield) para la NUCLEO-F103RB.</em></p>

<p align="center">
  <img src="img/placa_shield_armado.png" alt="Vista de armado del shield" width="95%">
</p>

<p align="center"><em>Figura 3.2: Vista de armado de la placa simple faz, del lado de los componentes. En gris se indican los puentes de cable JP1 a JP4.</em></p>

<p align="center">
  <img src="img/placa_shield_cobre.png" alt="Capa de cobre del shield" width="95%">
</p>

<p align="center"><em>Figura 3.3: Capa de cobre de la placa simple faz, vista desde el lado de las soldaduras, con el plano de masa.</em></p>

[FIGURA PENDIENTE: fotografías del montaje soldado (figuras 3.4 y 3.5).]

#### 3.1.3 Alimentación

Todo el sistema se alimenta desde la NUCLEO-F103RB, que a su vez recibe energía por el USB del ST-LINK. Las tensiones de 5 V y 3,3 V se toman del conector CN6, y la masa es común a todos los módulos.

- **5 V:** LM35, HM-10, EEPROM y pantalla LCD con el adaptador PCF8574. El LM35 requiere al menos 4 V de alimentación [3], la pantalla con controlador HD44780 trabaja a 5 V y el módulo HM-10 incluye su propio regulador. Los resistores de *pull-up* del adaptador llevan el bus I2C a 5 V, lo que es admisible porque PB8 y PB9 son pines tolerantes a 5 V.
- **3,3 V:** módulo LDR, *buzzer* y presets. La LDR y los presets entregan su señal a entradas analógicas que no toleran 5 V, por lo que su tensión máxima debe ser 3,3 V. El *buzzer* se activa con nivel bajo: alimentado con 5 V, el nivel alto del pin (3,3 V) no alcanzaría para apagarlo.

### 3.2 Firmware del sistema

#### 3.2.1 Arquitectura: ejecutivo cíclico y *Event-Triggered System*

El firmware fue desarrollado en lenguaje C con la biblioteca HAL de STMicroelectronics, sin sistema operativo (*bare metal*), con un ejecutivo cíclico (*Super-Loop*) del tipo *Event-Triggered System*. La base de tiempo es un *tick* de 1 ms generado por el *SysTick* y atendido mediante una *callback*, que incrementa un contador consumido por el ciclo principal en `app_update()`. Cada tarea cuenta con una función de inicialización y una de actualización, y las tareas que reciben eventos tienen su propia cola.

En cada *tick* se ejecutan las tareas en el orden de la tabla 3.3. Las tareas son de código no bloqueante: los tiempos internos (muestreo, parpadeos, refresco, telemetría) se resuelven con contadores en milisegundos y no con demoras. La única demora bloqueante del programa se encuentra en la inicialización del LCD.

<p align="center"><em>Tabla 3.3: Tareas del sistema, en orden de ejecución.</em></p>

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

En la figura 3.4 se presenta la arquitectura de software, con los eventos que intercambian las tareas a través de sus colas.

```mermaid
flowchart LR
    TICK(["SysTick 1 ms"]) --> APP["app_update()<br/>ejecutivo cíclico"]
    BTN["task_button"] -- "EV_UI_KEY1..4_PRESSED" --> UI["task_ui"]
    SEN["task_sensor"] -- "EV_SYS_INIT_DONE<br/>EV_SYS_SENSE_TICK" --> SYS["task_system"]
    UI -- "EV_SYS_REQ_SETUP / SAVE / NORMAL<br/>EV_SYS_SETUP_TIMEOUT" --> SYS
    BLE["task_bluetooth"] -- "EV_SYS_REQ_SETUP<br/>EV_SYS_REQ_SET_PARAM<br/>EV_SYS_REQ_SET_TMAX" --> SYS
    SYS -- "EV_UI_MODE_CHANGED" --> UI
    SYS -- "EV_SIG_MODE_CHANGED" --> SIG["task_signaling"]
    UI -- "EV_SIG_REQ_MUTE" --> SIG
    SYS -- "EV_BLE_ALERTA_SISTEMA" --> BLE
    SYS -- "EV_DISP_MSG" --> DIS["task_display"]
    UI -- "EV_DISP_SCREEN / REFRESH / MSG" --> DIS
    SIG -- "LED RGB, relé, buzzer" --> ACT["task_actuator"]
    SYS -- "EV_ACT_LED_BLINK" --> ACT
```

<p align="center"><em>Figura 3.4: Arquitectura de software: tareas del ejecutivo cíclico y eventos intercambiados a través de sus colas.</em></p>

#### 3.2.2 Modos de operación y máquina de estados principal

El sistema cuenta con los modos de operación NORMAL (con el subestado HEATING), SET_UP y ALARMA. El comportamiento se modeló con máquinas de estado (*statecharts*), a partir de las cuales se escribió el código. Todos los estados llevan el prefijo ST_.

La máquina de estados principal (task_system) posee los estados ST_SYS_INIT, ST_SYS_NORMAL, ST_SYS_HEATING, ST_SYS_SET_UP y ST_SYS_ALARMA, y se presenta en la figura 3.5.

<p align="center">
  <img src="statecharts_tf/task_system_Export.png" alt="Statechart de task_system" width="95%">
</p>

<p align="center"><em>Figura 3.5: Statechart de la máquina de estados principal (task_system).</em></p>

En la tabla 3.4 se detallan sus transiciones. Cuando se cumplen simultáneamente la condición de alarma y otra, se evalúa primero la alarma, por seguridad.

<p align="center"><em>Tabla 3.4: Transiciones de la máquina de estados principal.</em></p>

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

La lectura de la LDR se convierte en el firmware como la diferencia entre el fondo de escala del ADC (4095 cuentas) y las cuentas medidas, y la alarma de tapa abierta se dispara cuando ese valor supera el umbral. Como en el módulo utilizado la tensión de salida baja al aumentar la luz (sección 2.3.3), esta inversión hace que el valor crezca con la iluminación: con la tapa cerrada la lectura es baja y, al abrirse, supera el umbral. El umbral final, ajustado sobre el montaje, es de 3000 cuentas (`UMBRAL_LUZ_INI` en `task_system.c`).

#### 3.2.3 Señalización

La máquina de estados de señalización (task_signaling) comanda el LED RGB, el relé y el *buzzer* según el modo del sistema, como se resume en la tabla 3.5.

<p align="center"><em>Tabla 3.5: Salidas de señalización según el modo.</em></p>

| Modo | LED RGB | Relé | *Buzzer* |
| :-- | :-- | :-- | :-- |
| INIT | Apagado | Apagado | Apagado |
| NORMAL | Verde | Apagado | Apagado |
| HEATING | Azul | Encendido | Apagado |
| SET_UP | Amarillo | Apagado | Apagado |
| ALARMA | Rojo intermitente (500 ms) | Apagado | Pulsante (500 ms), silenciable |

En las figuras 3.6 y 3.7 se presentan los *statecharts* de la señalización y del actuador. La tarea task_signaling traduce el modo del sistema en órdenes de alto nivel, y task_actuator las aplica sobre los pines.

<p align="center">
  <img src="statecharts_tf/signaling_statechart_Export.png" alt="Statechart de task_signaling" width="85%">
</p>

<p align="center"><em>Figura 3.6: Statechart de la señalización (task_signaling).</em></p>

<p align="center">
  <img src="statecharts_tf/actuator_statechart_Export.png" alt="Statechart de task_actuator" width="85%">
</p>

<p align="center"><em>Figura 3.7: Statechart del actuador (task_actuator).</em></p>

#### 3.2.4 Interfaz de usuario local

La interfaz local se compone de la tarea task_ui, que interpreta las teclas según el modo, y de task_display, que escribe en el LCD un carácter por milisegundo para no bloquear el ciclo principal. En la tabla 3.6 se resume la función de cada tecla.

<p align="center"><em>Tabla 3.6: Función de las teclas según el modo.</em></p>

| Tecla | NORMAL y HEATING | SET_UP (edición) | ALARMA |
| :-- | :-- | :-- | :-- |
| Tecla 1 | Sin función | Incrementa 0,5 °C | Silencia el *buzzer* |
| Tecla 2 | Sin función | Decrementa 0,5 °C | Sin función |
| Tecla 3 | Entra a SET_UP | Pasa de T_set a T_max; en T_max guarda | Entra a SET_UP |
| Tecla 4 | Sin función | Cancela | Sin función |

La edición recorre dos pantallas: "SETUP 1/2 T min" para la temperatura objetivo y "SETUP 2/2 T max" para la temperatura máxima. Las pantallas de monitoreo muestran la temperatura medida, la temperatura objetivo, el valor de luz y el estado, y se refrescan cada 500 ms. En las figuras 3.8 a 3.10 se presentan los *statecharts* de task_ui, task_display y task_button.

<p align="center">
  <img src="statecharts_tf/task_ui_Export.png" alt="Statechart de task_ui" width="85%">
</p>

<p align="center"><em>Figura 3.8: Statechart de la interfaz de usuario (task_ui).</em></p>

<p align="center">
  <img src="statecharts_tf/task_display_Export.png" alt="Statechart de task_display" width="85%">
</p>

<p align="center"><em>Figura 3.9: Statechart de la escritura en el LCD (task_display).</em></p>

<p align="center">
  <img src="statecharts_tf/task_button_Export.png" alt="Statechart de task_button" width="70%">
</p>

<p align="center"><em>Figura 3.10: Statechart del antirrebote de las teclas (task_button).</em></p>

[FIGURA PENDIENTE: fotografías de cada pantalla del LCD (monitoreo, SETUP 1/2, SETUP 2/2 y alarma).]

#### 3.2.5 Almacenamiento en EEPROM

Se almacena un registro de 8 bytes al comienzo de la memoria, con el siguiente formato: dos bytes de identificación (0xA5 y 0x5A), la temperatura objetivo y la temperatura máxima como enteros de 16 bits en décimas de grado, y un byte de verificación calculado como el complemento de la suma de los seis bytes anteriores. Al iniciar, el sistema lee el registro. Si la lectura falla o los datos son inválidos, se conservan los valores por defecto y se intenta escribirlos. Las escrituras no esperan el ciclo interno de escritura de la memoria, de unos 5 ms.

#### 3.2.6 Adquisición analógica

El ADC1 se configuró con un tiempo de muestreo de 239,5 ciclos y un reloj de 10,67 MHz. Cada 10 ms se convierten ambos canales por consulta (*polling*) con un tiempo máximo de espera de 1 ms, y cada 10 muestras se calcula un promedio que genera el evento EV_SENSE_TICK, es decir, una medición cada 100 ms. La temperatura se calcula como la tensión medida dividida por 10 mV/°C.

#### 3.2.7 Comunicación Bluetooth

La comunicación con el HM-10 utiliza el USART1 a 9600 baudios, con recepción por interrupciones. Los comandos son líneas de texto y se resumen en la tabla 3.7.

<p align="center"><em>Tabla 3.7: Comandos y mensajes del protocolo Bluetooth.</em></p>

| Mensaje | Sentido | Función | Respuesta |
| :-- | :-- | :-- | :-- |
| `T=23.5;L=512;TS=25.0;TM=40.0;R=0;M=NORMAL` | Placa a celular | Telemetría cada 1000 ms | |
| `SET_T=27.5` | Celular a placa | Modifica la temperatura objetivo | `ACK` o `NACK: INVALID_CMD` |
| `SET_TMAX=40.0` | Celular a placa | Modifica la temperatura máxima | `ACK` o `NACK: INVALID_CMD` |
| `MODE=SETUP` | Celular a placa | Pasa al modo SET_UP | `ACK` |
| `ALERTA: ALT TEMP!` | Placa a celular | Alerta por sobretemperatura | |
| `ALERTA: TAPA ABIERTA!` | Placa a celular | Alerta por apertura de tapa | |

Según el código (`task_bluetooth.c`), la trama de telemetría se arma con el formato `T=%s;L=%lu;TS=%s;TM=%s;R=%d;M=%s` y termina en `\r\n`. T, TS y TM son la temperatura medida, la objetivo y la máxima, con un decimal; L es la luz en cuentas ya invertidas (0 a 4095); R es el estado del calefactor (0 o 1), y M es el modo, uno de `INIT`, `NORMAL`, `HEATING`, `SETUP` o `ALARMA`. Todas las respuestas también terminan en `\r\n`. El pin STATE del HM-10 no se utilizó (`BLE_STATE_PIN_USED` en 0): el enlace se considera siempre activo y la telemetría se transmite de forma continua.

[FIGURA PENDIENTE: captura de la consola de la aplicación web o de un terminal mostrando la telemetría y las respuestas ACK y NACK.]

#### 3.2.8 Bajo consumo

El código incluye la instrucción de modo *sleep* (`HAL_PWR_EnterSLEEPMode(0, PWR_SLEEPENTRY_WFI)`) al final de cada vuelta del ciclo principal, pero en la versión final se encuentra comentada. La estrategia prevista es la siguiente: una vez ejecutadas todas las tareas del *tick*, el núcleo entra en modo *sleep* con la instrucción WFI, que detiene el reloj de la CPU pero mantiene activos los periféricos. El núcleo se despierta con la siguiente interrupción, ya sea la del *SysTick* (cada 1 ms) o la de recepción del USART1. Como las tareas ocupan una fracción pequeña de cada milisegundo, la CPU pasaría la mayor parte del tiempo detenida. Ninguna tarea depende de que la CPU esté activa entre *ticks*, por lo que habilitarla no modifica el comportamiento, solo el consumo. Para comparar el consumo con y sin esta función (sección 4.4.4) basta con descomentar esa línea en `app.c`.

#### 3.2.9 Fragmentos de código relevantes

En el código 3.1 se presenta el despachador de tareas de `app_update()`, que recorre la lista de tareas en cada *tick* y mide el tiempo de ejecución de cada una con el contador de ciclos DWT. En la línea 170 se reinicia el contador y en la 173 se ejecuta la función de actualización de la tarea, a través del puntero almacenado en `task_cfg_list`. En las líneas 176 a 188 se registran el número de ejecuciones (NOE), el último tiempo de ejecución (LET) y los tiempos mínimo (BCET) y máximo (WCET), y en la línea 190 se acumula el tiempo total de la vuelta. La línea 192 corresponde al modo de bajo consumo, comentado en la versión final.

<p align="center"><em>Código 3.1: Despachador de tareas con medición de tiempos de ejecución (app.c).</em></p>

```c
161    while (b_time_update_required)
162    {
163        /* Update App Counter */
164        g_app_cnt++;
165        g_app_runtime_us = 0;
166
167        /* Go through the task arrays */
168        for (index = 0; TASK_QTY > index; index++)
169        {
170            cycle_counter_reset();
171
172            /* Run task_x_update */
173            (*task_cfg_list[index].task_update)(task_cfg_list[index].parameters);
174
175            /* Update variables */
176            task_dta_list[index].NOE++;
177
178            task_dta_list[index].LET = cycle_counter_get_time_us();
179
180            if (task_dta_list[index].BCET > task_dta_list[index].LET)
181            {
182                task_dta_list[index].BCET = task_dta_list[index].LET;
183            }
184
185            if (task_dta_list[index].WCET < task_dta_list[index].LET)
186            {
187                task_dta_list[index].WCET = task_dta_list[index].LET;
188            }
189
190            g_app_runtime_us += task_dta_list[index].LET;
191        }
192 //     HAL_PWR_EnterSLEEPMode(0, PWR_SLEEPENTRY_WFI);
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
| Continuidad del circuito soldado | Con el multímetro en modo continuidad, se verifica cada pista entre el pin de la NUCLEO y el pin del módulo correspondiente (tabla 3.1), y la ausencia de cortocircuitos entre 5 V, 3,3 V y GND antes de energizar. | | |
| LM35 | Se compara la temperatura mostrada en el LCD con un termómetro de referencia, a temperatura ambiente y calentando el sensor con la mano. | | |
| LDR | Se observa en la telemetría el valor de luz (L) con el sensor tapado, con luz ambiente y bajo una linterna, y se verifica que crece con la iluminación. | | |
| Teclado 1x4 | Se presiona cada tecla y se verifica en *Live Expressions* el evento generado por task_button y la acción correspondiente en el LCD. | | |
| LCD con PCF8574 | Se verifica que la pantalla inicializa, muestra los textos de monitoreo y de *SET_UP* sin caracteres erróneos, y que el contraste es ajustable. | | |
| EEPROM | Se modifican T_set y T_max, se desconecta la alimentación y se verifica que al reiniciar se recuperan los mismos valores. | | |
| HM-10 | Se conecta la aplicación web al módulo y se verifica la recepción de la telemetría cada 1 s y la respuesta a un comando `SET_T`. | | |
| Calefactor (LED en PB0) | Se baja la temperatura por debajo de T_set (con el preset RV1) y se verifica que el LED del calefactor enciende, y que se apaga al superar T_set. | | |
| LED RGB y *buzzer* | Se recorre cada modo y se verifica el color del LED RGB según la tabla 3.5, y que el *buzzer* suena solo en ALARMA. | | |

[FIGURA PENDIENTE: fotografías como evidencia de que los ensayos se realizaron.]

### 4.2 Pruebas funcionales del firmware

<p align="center"><em>Tabla 4.2: Ensayos funcionales de firmware.</em></p>

| Ensayo | Procedimiento | Resultado obtenido | Estado |
| :-- | :-- | :-- | :-- |
| Antirrebote de las teclas | Se presiona cada tecla repetidas veces y se verifica, con el contador de eventos en *Live Expressions*, que cada pulsación genera un único evento. | | |
| Adquisición y promedio del ADC | Con el preset RV1 fijo, se observan las cuentas del ADC en *Live Expressions* y se verifica que el valor promediado es estable y que se genera un EV_SENSE_TICK cada 100 ms. | | |
| Calefacción con histéresis | Con el preset RV1 se baja la temperatura por debajo de T_set − dT (pasa a HEATING) y luego se sube por encima de T_set (vuelve a NORMAL). Se verifica que no hay conmutaciones repetidas cerca del umbral. | | |
| Alarma por temperatura | Con el preset RV1 se supera T_max y se verifica el paso a ALARMA, el LED rojo intermitente, el *buzzer*, el mensaje "ALT TEMP!" y la alerta por Bluetooth. | | |
| Alarma por tapa abierta | Con el preset RV2 (o iluminando la LDR) se supera el umbral de luz y se verifica el paso a ALARMA con el mensaje "TAPA ABIERTA!". | | |
| Salida automática de ALARMA | Se devuelven la temperatura y la luz a valores normales y se verifica que el sistema vuelve a NORMAL sin intervención del usuario. | | |
| Edición y guardado en SET_UP | Se ingresa con la tecla 3, se modifican T_set y T_max con las teclas 1 y 2, se guarda con la tecla 3 y se verifica el valor en el LCD y en la telemetría. | | |
| Cancelación y *timeout* de SET_UP (10 s) | Se ingresa a SET_UP, se modifica un valor y se cancela con la tecla 4; luego se repite sin tocar teclas durante 10 s. En ambos casos se verifica que se conservan los valores anteriores. | | |
| Persistencia tras reinicio | Se guardan valores nuevos, se reinicia la placa con el botón de *reset* y con un corte de alimentación, y se verifica que se recuperan. | | |
| Comandos Bluetooth válidos e inválidos | Desde la aplicación se envían `SET_T` y `SET_TMAX` válidos (se espera `ACK`) y valores fuera de rango o comandos desconocidos (se espera `NACK: INVALID_CMD`), también estando en ALARMA. | | |
| Telemetría cada 1000 ms | Se registra la consola de la aplicación durante un minuto y se verifica que llega una trama por segundo con el formato de la sección 3.2.7. | | |

### 4.3 Pruebas de integración

Las pruebas de integración verifican el funcionamiento conjunto de todos los módulos según los casos de uso de la sección 2.2. El video del trabajo funcionando se encuentra en [COMPLETAR: link al video].

<p align="center"><em>Tabla 4.3: Pruebas de integración por caso de uso.</em></p>

| Caso de uso | Escenario ensayado | Resultado esperado | Resultado obtenido | Estado |
| :-- | :-- | :-- | :-- | :-- |
| UC-01 | Calefacción con temperatura bajo el *setpoint* | El sistema pasa a HEATING, enciende el calefactor y el LED RGB azul, y lo informa en el LCD y en la telemetría (R=1, M=HEATING). Al recuperarse la temperatura vuelve a NORMAL. | | |
| UC-02 | Edición y guardado de T_set y T_max | Los valores editados con el teclado se muestran en el LCD, se envían en la telemetría (TS y TM) y se conservan tras un reinicio. | | |
| UC-03 | Sobretemperatura, tapa abierta y salida automática | El sistema pasa a ALARMA con LED rojo intermitente, *buzzer* silenciable, mensaje en el LCD y alerta por Bluetooth, y vuelve solo a NORMAL al normalizarse las condiciones. | | |
| UC-04 | Telemetría y comandos remotos | La aplicación recibe una trama por segundo; los comandos válidos se aplican y responden `ACK`, y los inválidos se rechazan con `NACK: INVALID_CMD`. | | |

### 4.4 Mediciones de desempeño

#### 4.4.1 Uso de memoria

En la figura 4.1 se presenta la salida de *Console* y *Build Analyzer* de la versión definitiva, y en la tabla 4.4 se resume la asignación de memoria. La FLASH del STM32F103RB es de 131 072 B y la RAM de 20 480 B.

[FIGURA PENDIENTE: captura de *Console* y *Build Analyzer* de STM32CubeIDE (figura 4.1).]

<p align="center"><em>Tabla 4.4: Asignación de memoria de la versión definitiva.</em></p>

| Elemento | Tamaño (B) | Porcentaje |
| :-- | :-- | :-- |
| *text* | 45 768 | |
| *data* | 260 | |
| *bss* | 3 852 | |
| FLASH (*text* + *data*) | 46 028 | 35,1 % |
| RAM (*data* + *bss*) | 4 112 | 20,1 % |

Los valores corresponden a la compilación *Debug* (sin optimización) de la versión del 2 de diciembre de 2026, obtenidos con `arm-none-eabi-size`. El uso de RAM incluye las reservas de *heap* y *stack* definidas en el *linker script*. Ambas memorias quedan con amplio margen.

#### 4.4.2 Tiempos de ejecución (WCET)

El tiempo de ejecución de cada tarea se midió con el contador de ciclos del *Data Watchpoint and Trace* (DWT) del Cortex-M3. En `app_update()` el contador se reinicia antes de cada tarea y, al terminar, se registran el último tiempo de ejecución, el mejor caso (BCET), el peor caso (WCET) y el número de ejecuciones en el arreglo `task_dta_list`. Las mediciones se tomaron observando `task_dta_list` en *Live Expressions* después de recorrer durante al menos dos minutos todos los escenarios de uso: reposo en NORMAL, calefacción, edición y guardado en *SET_UP* (que incluye la escritura en la EEPROM), alarma con el *buzzer* activo y recepción de comandos Bluetooth con la telemetría en curso. El promedio de cada tarea se estimó a partir de los valores de LET observados en reposo.

<p align="center"><em>Tabla 4.5: Tiempo de ejecución en el peor caso (*Worst Case Execution Time*, WCET) de cada tarea.</em></p>

| Tarea | Período (µs) | Promedio (µs) | WCET (µs) |
| :-- | :-- | :-- | :-- |
| task_button | 1000 | [MEDIR] | [MEDIR] |
| task_sensor | 1000 | [MEDIR] | [MEDIR] |
| task_actuator | 1000 | [MEDIR] | [MEDIR] |
| task_display | 1000 | [MEDIR] | [MEDIR] |
| task_signaling | 1000 | [MEDIR] | [MEDIR] |
| task_ui | 1000 | [MEDIR] | [MEDIR] |
| task_bluetooth | 1000 | [MEDIR] | [MEDIR] |
| task_system | 1000 | [MEDIR] | [MEDIR] |

Se esperan los mayores tiempos en dos tareas:
- **task_display**, que mientras redibuja la pantalla escribe un byte por I2C en cada milisegundo. A 100 kHz, cada carácter requiere varias transacciones con el PCF8574 (modo de 4 bits más el pulso de habilitación), del orden de varios cientos de microsegundos.
- **task_sensor**, que cada 10 ms realiza dos conversiones por *polling*. Con 239,5 ciclos de muestreo a 10,67 MHz, cada conversión dura unos 24 µs.

Las escrituras en la EEPROM, en task_system, también aportan un pico puntual al guardar. Para cumplir RNF-02, la suma de los WCET de todas las tareas debe ser menor que 1000 µs; este valor puede verificarse directamente con `g_app_runtime_us`.

#### 4.4.3 Factor de uso de la CPU

El factor de uso de la CPU se calculó con la ecuación (4.1), donde C<sub>i</sub> es el WCET de la tarea i y T<sub>i</sub> su período, igual a 1000 µs para todas las tareas.

$$U = \sum_{i=1}^{n} \frac{C_i}{T_i} \tag{4.1}$$

Como todas las tareas tienen el mismo período, la ecuación se reduce a U = (C<sub>1</sub> + … + C<sub>8</sub>) / 1000 µs, es decir, la suma de los WCET de la tabla 4.5 dividida por 1000 µs. Resultado: U = [MEDIR: suma de WCET] / 1000 µs = [MEDIR] %. Un valor menor que 100 % garantiza que todas las tareas terminan dentro de cada *tick*.

#### 4.4.4 Consumo

El consumo se mide con un multímetro en modo amperímetro en serie con cada alimentación, en cada modo de funcionamiento, sin y con el modo *sleep* habilitado (sección 3.2.8). Para la corriente del microcontrolador se utiliza el puente JP6 (IDD) de la NUCLEO-F103RB, que se retira para intercalar el amperímetro [1]. Para la corriente total de los módulos se mide en serie con las líneas de 5 V y 3,3 V que alimentan el *shield*.

<p align="center"><em>Tabla 4.6: Consumo del sistema sin y con bajo consumo.</em></p>

| Alimentación | Modo | Sin bajo consumo (mA) | Con bajo consumo (mA) |
| :-- | :-- | :-- | :-- |
| 3,3 V | NORMAL | [MEDIR] | [MEDIR] |
| 5 V | NORMAL | [MEDIR] | [MEDIR] |
| 5 V | HEATING | [MEDIR] | [MEDIR] |
| 5 V | ALARMA | [MEDIR] | [MEDIR] |

### 4.5 Cumplimiento de requisitos

<p align="center"><em>Tabla 4.7: Cumplimiento de los requisitos de la tabla 2.1.</em></p>

| ID | Requisito (resumen) | Estado | Comentarios |
| :-- | :-- | :-- | :-- |
| RF-01 | Medición de temperatura con LM35 | Cumplido | ADC1 canal 0, promedio de 10 muestras, una medición cada 100 ms. |
| RF-02 | Medición de luz con LDR | Cumplido | Se usó un módulo con la LDR y el resistor del divisor; la lectura se invierte en el firmware. |
| RF-03 | Control ON/OFF del calefactor | Cumplido | Con histéresis dT. La salida del relé se ensayó con un LED indicador (sección 1.3). |
| RF-04 | Edición del *setpoint* desde el teclado | Cumplido | Se editan T_set y T_max en pasos de 0,5 °C, con guardado, cancelación y *timeout*. |
| RF-05 | Parámetros en EEPROM | Cumplido | Registro de 8 bytes con identificación y verificación. |
| RF-06 | Telemetría cada 1000 ms | Cumplido | Formato de la sección 3.2.7. |
| RF-07 | Comandos por Bluetooth | Cumplido | `SET_T`, `SET_TMAX` y `MODE=SETUP`, con validación y respuesta `ACK` o `NACK`. |
| RF-08 | Alarma sonora y visual | Cumplido | LED rojo intermitente y *buzzer* pulsante, silenciable con la tecla 1. |
| RNF-01 | Sin demoras bloqueantes | Cumplido con observación | La única demora bloqueante está en la inicialización del LCD, antes de iniciar el ciclo principal. |
| RNF-02 | Vuelta del *Super-Loop* menor a 1 ms | [VERIFICAR con la tabla 4.5] | Se verifica con la suma de los WCET o con `g_app_runtime_us`. |
| RNF-03 | I2C a 100 kHz | Cumplido | `hi2c1.Init.ClockSpeed = 100000`. |
| RNF-04 | Montaje soldado sobre placa experimental | [VERIFICAR] | Se diseñó el *shield* de simple faz de la sección 3.1.2; actualizar según el estado del montaje. |

### 4.6 Comparación con otros sistemas similares

En la tabla 4.8 se compara el trabajo realizado con los productos analizados en la sección 1.2.

<p align="center"><em>Tabla 4.8: Comparación del trabajo realizado con sistemas similares.</em></p>

| Característica | Trabajo realizado | Biolight IC-100 | STC-1000 | Tuya Smart Wi-Fi |
| :-- | :-- | :-- | :-- | :-- |
| Operación local autónoma | Sí (LCD y teclado) | Sí | Sí | No |
| Comunicación inalámbrica directa | Bluetooth | No | No | Wi-Fi (con nube) |
| Memoria no volátil de parámetros | EEPROM externa | Sí (memoria interna) | Sí (memoria interna) | Sí (en el equipo y en la nube) |
| Medición de luz | Sí | No | No | No |
| Tipo de control | ON/OFF con histéresis | PID | ON/OFF | ON/OFF con histéresis |
| Costo aproximado | Unos ARS 17 300 en módulos, más la NUCLEO-F103RB, el HM-10 y el adaptador | [COMPLETAR: precio] | [COMPLETAR: precio] | [COMPLETAR: precio] |

El trabajo realizado combina características que en los productos comerciales aparecen por separado. Ofrece la operación local autónoma del STC-1000, pero con una interfaz más completa: pantalla de texto, menú de configuración y aviso sonoro y visual. Suma además configuración y monitoreo remotos desde un teléfono sin depender de Internet ni de servidores externos, a diferencia del controlador Tuya, y es el único de los cuatro que detecta la apertura del recinto por variación de luz.

Como desventajas, el control ON/OFF con histéresis es menos preciso que el control PID de la incubadora Biolight, por lo que la temperatura oscila alrededor del *setpoint*. El alcance de Bluetooth se limita a unos pocos metros, frente a la conectividad remota del equipo Wi-Fi. Por último, se trata de un prototipo sin gabinete ni certificaciones, con la etapa de potencia representada por un LED.

### 4.7 Documentación del desarrollo realizado

<p align="center"><em>Tabla 4.9: Documentación generada durante el desarrollo.</em></p>

| Documento | Ubicación | Estado |
| :-- | :-- | :-- |
| Propuesta | Propuesta.md | Entregada |
| Informe de avance | Informe_de_Avance.md | Entregado |
| Esquema eléctrico | Proyecto KiCad del *shield* e `img/esquematico_shield.png` | Finalizado |
| *Statecharts* | `statecharts_tf/` (archivos .scm y .png) | Finalizados |
| Código fuente | `app` y `Core` | Entregado |

---

# Capítulo 5

## Conclusiones

### 5.1 Resultados obtenidos

Los principales aportes del trabajo realizado fueron:

- Se implementó una estación de control ambiental completa sobre la NUCLEO-F103RB: mide temperatura y luz, controla un calefactor con histéresis y detecta sobretemperatura y apertura de tapa, con salida automática de la alarma.
- El firmware se construyó a partir de *statecharts* como un ejecutivo cíclico sin demoras bloqueantes, con tareas independientes que se comunican por colas de eventos y con medición de los tiempos de ejecución de cada una.
- El sistema puede operarse tanto de forma local (teclado y LCD) como remota (aplicación web por Bluetooth). Los parámetros se conservan en una EEPROM externa, y el hardware se integró en una placa de expansión de simple faz diseñada para fabricarse sin agujeros metalizados.

### 5.2 Próximos pasos

Como mejoras futuras se proponen:
- Reemplazar el control ON/OFF por un control proporcional o PID, para reducir la oscilación de la temperatura.
- Usar el ADC con DMA en lugar de *polling*.
- Habilitar el modo de bajo consumo y el pin STATE del HM-10, para transmitir solo con el enlace activo.
- Incorporar la etapa de potencia real (relé y resistencia calefactora) con su aislación.
- Agregar un registro histórico de mediciones en la EEPROM.

---

# Capítulo 6

## Uso de herramientas de inteligencia artificial

Durante el desarrollo se utilizó el asistente Claude, de Anthropic, como herramienta de apoyo. Se usó para:
- Generar el firmware en C a partir de los *statecharts* del repositorio, con la misma estructura modular de tareas que el proyecto de ejemplo de la materia.
- Unificar los nombres de eventos, estados y variables entre las distintas máquinas de estado, y revisar y depurar el código durante las pruebas sobre la placa.
- Agregar el comando `SET_TMAX` y la aceptación de comandos Bluetooth en el estado ALARMA.
- Desarrollar la aplicación web de control por Web Bluetooth.
- Armar las planillas de asignación de pines y de lista de materiales.
- Diseñar el esquema eléctrico y la placa de simple faz en KiCad.
- Proponer la estructura de esta memoria y redactar sus partes descriptivas.

El equipo revisó todas las propuestas y las validó sobre el hardware real antes de incorporarlas. Los valores medidos que se informan en el capítulo 4 corresponden a ensayos realizados por el equipo.

<p align="center"><em>Tabla 6.1: Uso de herramientas de inteligencia artificial.</em></p>

| Herramienta | Tarea | Qué se obtuvo | Cómo se validó |
| :-- | :-- | :-- | :-- |
| Claude | Código C a partir de los *statecharts* | Tareas task_x con sus archivos de atributos e interfaz | Compilación en STM32CubeIDE y prueba de cada estado sobre la placa. |
| Claude | Depuración durante las pruebas | Correcciones puntuales (límites de T_set, entrada a SET_UP desde ALARMA, eventos Bluetooth en ALARMA) | Repetición de los ensayos que fallaban, con *Live Expressions*. |
| Claude | Comando `SET_TMAX` y aplicación web | Protocolo Bluetooth ampliado y página `docs/index.html` | Envío de comandos válidos e inválidos desde el teléfono y la computadora. |
| Claude | Actualización de *statecharts* | Lista de cambios para que los diagramas coincidan con el código | Revisión manual de cada transición en el editor de *statecharts*. |
| Claude | Esquema y placa en KiCad | Esquema, placa de simple faz y archivos de fabricación | Verificación de reglas de diseño (DRC) y comparación del *netlist* con el esquema. |
| Claude | Redacción de la memoria | Estructura y textos descriptivos | Revisión y corrección por parte del equipo. |

---

# Capítulo 7

## Bibliografía y referencias

[1] STMicroelectronics. *STM32 Nucleo-64 Boards (MB1136), User Manual* [En línea]. Disponible en: https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf

[2] STMicroelectronics. *Reference Manual STM32F103xB* [En línea]. Disponible en: https://www.st.com/resource/en/reference_manual/cd00171190.pdf

[3] Texas Instruments. *LM35 Precision Centigrade Temperature Sensors*, hoja de datos SNIS159 [En línea]. Disponible en: https://www.ti.com/lit/ds/symlink/lm35.pdf

[4] O. Ridao, G. Taffernaberry, G. Stark y M. Crocce, *A Beginner's Guide to Designing Embedded System Applications on Arm Cortex-M Microcontrollers* [En línea]. Disponible en: https://www.arm.com/resources/education/books/designing-embedded-systems

[5] Microchip Technology. *AT24C256C I2C-Compatible (Two-Wire) Serial EEPROM 256-Kbit*, hoja de datos [En línea]. Disponible en: https://www.microchip.com/en-us/product/AT24C256C

[6] Jinan Huamao Technology. *HM Bluetooth Module Datasheet (HM-10)* [En línea]. Disponible en: http://www.jnhuamao.cn

[7] Hitachi. *HD44780U (LCD-II) Dot Matrix Liquid Crystal Display Controller/Driver*, hoja de datos [En línea]. Disponible en: https://www.sparkfun.com/datasheets/LCD/HD44780.pdf

[8] Texas Instruments. *PCF8574 Remote 8-Bit I/O Expander for I2C Bus*, hoja de datos SCPS068 [En línea]. Disponible en: https://www.ti.com/lit/ds/symlink/pcf8574.pdf

[9] IEEE (2016, Jun 26). *IEEE Citation Reference* [En línea]. Disponible en: http://www.ieee.org/documents/ieeecitationref.pdf
