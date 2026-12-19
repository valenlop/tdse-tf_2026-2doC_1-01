<div align="center">

<img width="500" alt="FIUBA" src="fiuba.png" />

*TA134 – Taller de Sistemas Embebidos*

# Memoria del Trabajo Final: Estación de Control Ambiental

Monitoreo de temperatura y luz con control de calefacción, alarma por sobretemperatura o apertura de tapa, y configuración local y remota por Bluetooth.

## Autores

| **Apellido, Nombre** | **Padrón** |
| ----------------------------- | ---------- |
| Fernandez Luna, Felipe Mateo  | 112130     |
| Lopez Ruvira, Valentin        | 111700     |
| Yashnyk, Kira                 | 111821     |

*Docentes:* Dr. Ing. Lutenberg, Ariel; Ing. Cruz, Juan Manuel  
*Fecha:* 2do cuatrimestre 2026  
*Curso-Grupo:* 1-01  

---

</div>

# Índice General

- [Capítulo 1: Introducción general](#capítulo-1-introducción-general)
  - [1.1 Análisis de necesidad y objetivo](#11-análisis-de-necesidad-y-objetivo)
  - [1.2 Productos comerciales disponibles](#12-productos-comerciales-disponibles)
  - [1.3 Comparación con el prototipo desarrollado y alcance](#13-comparación-con-el-prototipo-desarrollado-y-alcance)
- [Capítulo 2: Introducción específica](#capítulo-2-introducción-específica)
  - [2.1 Requisitos del sistema](#21-requisitos-del-sistema)
  - [2.2 Casos de uso](#22-casos-de-uso)
  - [2.3 Descripción de módulos y tecnologías utilizadas](#23-descripción-de-módulos-y-tecnologías-utilizadas)
- [Capítulo 3: Diseño e implementación](#capítulo-3-diseño-e-implementación)
  - [3.1 Arquitectura de hardware](#31-arquitectura-de-hardware)
  - [3.2 Diseño de firmware (máquinas de estado)](#32-diseño-de-firmware-máquinas-de-estado)
  - [3.3 Esquema eléctrico y vistas de la placa](#33-esquema-eléctrico-y-vistas-de-la-placa)
  - [3.4 Aplicación web](#34-aplicación-web)
- [Capítulo 4: Ensayos y resultados](#capítulo-4-ensayos-y-resultados)
  - [4.1 Pruebas funcionales de hardware](#41-pruebas-funcionales-de-hardware)
  - [4.2 Pruebas funcionales de firmware](#42-pruebas-funcionales-de-firmware)
  - [4.3 Pruebas de integración](#43-pruebas-de-integración)
  - [4.4 Medición y análisis de consumo](#44-medición-y-análisis-de-consumo)
  - [4.5 Análisis de uso de memoria](#45-análisis-de-uso-de-memoria)
  - [4.6 Medición y análisis de WCET por tarea](#46-medición-y-análisis-de-wcet-por-tarea)
  - [4.7 Cálculo del factor de uso de CPU](#47-cálculo-del-factor-de-uso-de-cpu)
  - [4.8 Gestión de bajo consumo](#48-gestión-de-bajo-consumo)
  - [4.9 Cumplimiento de requisitos](#49-cumplimiento-de-requisitos)
- [Capítulo 5: Conclusiones](#capítulo-5-conclusiones)
- [Capítulo 6: Uso de herramientas de inteligencia artificial](#capítulo-6-uso-de-herramientas-de-inteligencia-artificial)
- [Capítulo 7: Bibliografía y referencias](#capítulo-7-bibliografía-y-referencias)

---

## Capítulo 1: Introducción general

### 1.1 Análisis de necesidad y objetivo

Mantener la temperatura de un recinto dentro de un rango acotado es una necesidad frecuente en ámbitos muy distintos: invernaderos y germinadores, incubadoras de huevos o de cultivos biológicos, terrarios, cámaras de fermentación y gabinetes que alojan equipos o reactivos sensibles. En todos estos casos, un apartamiento prolongado del rango (por falta de calefacción o por sobretemperatura) puede arruinar el contenido, por lo que no alcanza con calentar: también es necesario avisar cuando algo sale mal y poder ajustar los límites sin desarmar el equipo. Una de las causas más comunes de pérdida de temperatura es, además, una puerta o tapa mal cerrada.

El objetivo de este trabajo fue diseñar e implementar una estación de control ambiental basada en la placa NUCLEO-F103RB [1], con el microcontrolador STM32F103RB (núcleo ARM Cortex-M3). El sistema mide la temperatura con un sensor LM35 y la luz con una fotorresistencia (*Light Dependent Resistor*, LDR), controla una etapa de calefacción con lógica ON/OFF y señaliza su estado mediante un LED RGB, un *buzzer* y una pantalla LCD de 16×2 caracteres.

La luz cumple un rol particular: el recinto se supone cerrado y oscuro, de modo que un aumento de la iluminación interior indica que la tapa se abrió. Así se detecta, sin sensores adicionales, una apertura indebida o una manipulación no autorizada.

El sistema opera en cuatro modos:

1. *NORMAL:* monitorea la temperatura y la luz, y las muestra en el LCD y en la aplicación remota.
2. *HEATING:* subestado de NORMAL en el que la temperatura bajó del valor objetivo y se activa el calefactor.
3. *ALARMA:* la temperatura superó el máximo configurado o se detectó la tapa abierta. Se apaga el calefactor y se activan las alarmas visual y sonora. El sistema sale solo de este modo cuando las condiciones se normalizan.
4. *SET_UP:* menú para configurar la temperatura objetivo (T_set) y la temperatura máxima (T_max), que se guardan en una memoria EEPROM externa.

La operación es posible de forma local, con un teclado de membrana de 1×4 teclas y el LCD, y de forma remota, mediante un módulo Bluetooth HM-10 y una aplicación web que funciona en el navegador del teléfono o de la computadora. La arquitectura general del sistema, con sus entradas, comunicaciones, memoria y actuadores, se resume en la Figura 1.1.

<div align="center">
  <img src="Diagrama_de_bloques.jpg" alt="Diagrama en bloques del sistema" width="85%">
  <p align="center"><em>Figura 1.1: Diagrama en bloques general del sistema. LM35: sensor de temperatura; LDR: fotorresistencia; HM-10: módulo Bluetooth de bajo consumo; EEPROM: memoria no volátil externa; LCD: pantalla de cristal líquido.</em></p>
</div>

### 1.2 Productos comerciales disponibles

Para contextualizar el trabajo se analizaron tres equipos comerciales de control ambiental, que se resumen en la Tabla 1.1.

| **Producto** | **Control** | **Interfaz local** | **Comunicación** | **Limitaciones** |
| :--- | :--- | :--- | :--- | :--- |
| [Incubadora Biolight IC-100](https://www.efelab.com/incubadora-indicadores-biologicos/) | PID | Pantalla táctil | Modbus | Costo elevado; sin conectividad inalámbrica directa a un teléfono. |
| [Termostato digital STC-1000](https://www.elitecheu.com/es/blogs/elitech-product-user-manual/elitech-stc-1000x-tempeprature-controller-user-manual) | ON/OFF | Display de 7 segmentos | Ninguna | Interfaz muy limitada; sin medición de luz; sin aviso remoto. |
| [Controlador Tuya Smart Wi-Fi](https://manuals.plus/ae/1005006692606237) | ON/OFF con histéresis | Sin interfaz física completa | Wi-Fi | Depende de servidores en la nube y de Internet; sin operación local autónoma. |

<p align="center"><em>Tabla 1.1: Productos comerciales de control ambiental analizados.</em></p>

El primer producto es un equipo de alta precisión pensado para uso industrial o de laboratorio. El segundo es el controlador de temperatura más difundido en el mercado local, pero con prestaciones mínimas. El tercero se orienta a la domótica y requiere conexión permanente a la nube.

### 1.3 Comparación con el prototipo desarrollado y alcance

El prototipo combina características que en los productos comerciales aparecen por separado, como se resume en la Tabla 1.2.

| **Característica** | **Prototipo** | **Biolight IC-100** | **STC-1000** | **Tuya Smart Wi-Fi** |
| :--- | :---: | :---: | :---: | :---: |
| Operación local autónoma | Sí (LCD y teclado) | Sí | Sí | No |
| Comunicación inalámbrica directa | Bluetooth | No | No | Wi-Fi (con nube) |
| Memoria no volátil de parámetros | EEPROM externa | Sí | Sí | Sí |
| Detección de apertura por luz | Sí | No | No | No |
| Tipo de control | ON/OFF con histéresis | PID | ON/OFF | ON/OFF con histéresis |

<p align="center"><em>Tabla 1.2: Comparación del prototipo con los productos analizados.</em></p>

Frente al STC-1000, el prototipo ofrece la misma operación autónoma, pero con una interfaz más completa (pantalla de texto, menú de configuración y alarma sonora y visual). Frente al controlador Tuya, permite el monitoreo y la configuración desde un teléfono sin depender de Internet. Y es el único de los cuatro que detecta la apertura del recinto. Como contrapartida, el control ON/OFF es menos preciso que el PID de la incubadora Biolight, y el alcance de Bluetooth se limita a unos pocos metros.

El alcance del trabajo incluyó:
- la medición de temperatura y luz con el ADC del microcontrolador;
- el control ON/OFF del calefactor;
- la operación local con teclado y LCD;
- la señalización con LED RGB y *buzzer*;
- el almacenamiento de T_set y T_max en una EEPROM I2C;
- la telemetría y configuración remotas por Bluetooth;
- el diseño de una placa donde se montan todos los módulos.

Respecto de lo planteado en la Propuesta, la etapa de potencia (relé y resistencia calefactora) se representó con un LED indicador en la misma salida del microcontrolador. Además, en lugar de una aplicación nativa para el teléfono se desarrolló una aplicación web.

---

## Capítulo 2: Introducción específica

En este capítulo se presentan los requisitos del sistema, los casos de uso identificados durante la etapa de diseño y la descripción de los módulos utilizados en el prototipo.

### 2.1 Requisitos del sistema

A lo largo del proyecto los requisitos fueron evolucionando. La Tabla 2.1 presenta los requisitos planteados en la Propuesta.

| **Grupo** | **ID** | **Descripción** |
| :--- | :---: | :--- |
| **Funcional** | **RF-01** | El sistema mide en tiempo real la temperatura ambiente con el sensor analógico LM35 conectado al ADC del STM32. |
| | **RF-02** | El sistema mide el nivel de iluminación mediante un divisor de tensión formado por la LDR y un resistor. |
| | **RF-03** | El sistema controla el calefactor mediante un relé aplicando una lógica ON/OFF. |
| | **RF-04** | El sistema permite modificar el *setpoint* de temperatura y los umbrales desde el teclado de 1×4 teclas. |
| | **RF-05** | El sistema almacena los parámetros de configuración en la memoria EEPROM I2C externa. |
| | **RF-06** | El sistema transmite la telemetría por UART hacia el módulo HM-10 cada 1000 ms. |
| | **RF-07** | El sistema recibe e interpreta comandos de configuración enviados de forma remota por Bluetooth. |
| | **RF-08** | El sistema activa el *buzzer* y la luz roja del LED RGB ante sobretemperatura o detección de tapa abierta. |
| **No funcional** | **RNF-01** | El ciclo principal (*super-loop*) no contiene demoras bloqueantes. |
| | **RNF-02** | El tiempo de ejecución por vuelta del ciclo principal es inferior a 1 ms. |
| | **RNF-03** | El bus I2C del LCD y de la EEPROM trabaja a 100 kHz. |
| | **RNF-04** | Todo el circuito está montado y soldado sobre la placa elegida. |

<p align="center"><em>Tabla 2.1: Requisitos preliminares (Propuesta).</em></p>

Durante el desarrollo, los requisitos se refinaron. Los cambios principales fueron cuatro:
- la salida de ALARMA pasó a ser automática;
- el *SET_UP* edita también la temperatura máxima;
- se agregó el comando `SET_TMAX` al protocolo Bluetooth;
- se incorporó un *dip switch* para reemplazar los sensores por presets durante los ensayos.

La Tabla 2.2 presenta la versión definitiva.

| **Grupo** | **ID** | **Descripción** |
| :--- | :---: | :--- |
| **Sensores analógicos** | **1.1** | El sistema medirá la temperatura con un LM35 conectado al canal 0 del ADC1. |
| | **1.2** | El sistema medirá la luz con un módulo LDR conectado al canal 1 del ADC1; la lectura se invertirá para que un valor mayor indique más luz. |
| | **1.3** | Las lecturas se tomarán cada 10 ms y se promediarán de a 10 muestras, entregando una medición cada 100 ms. |
| | **1.4** | Un *dip switch* permitirá reemplazar cada sensor por un preset de 10 kΩ para ensayar todos los estados. |
| **Actuadores y señalización** | **2.1** | El sistema controlará el calefactor con lógica ON/OFF. |
| | **2.2** | El LED RGB indicará el modo: verde (NORMAL), azul (HEATING), amarillo (SET_UP) y rojo intermitente (ALARMA). |
| | **2.3** | En ALARMA el *buzzer* sonará de forma pulsante (500 ms encendido y 500 ms apagado) y podrá silenciarse con una tecla. |
| | **2.4** | El LED LD2 de la placa parpadeará como indicador de funcionamiento. |
| **Interfaz local** | **3.1** | El sistema contará con un LCD 16×2 manejado por I2C mediante un adaptador PCF8574. |
| | **3.2** | El sistema contará con un teclado de membrana 1×4 con antirrebote por software no bloqueante. |
| | **3.3** | El modo SET_UP permitirá editar T_set y T_max en pasos de 0,5 °C, guardar o cancelar. |
| | **3.4** | El modo SET_UP se cerrará solo, descartando los cambios, tras 10 s sin pulsar teclas. |
| **Modos de operación** | **4.1** | El comportamiento se implementará con máquinas de estado: INIT, NORMAL, HEATING, SET_UP y ALARMA. |
| | **4.2** | El sistema pasará a ALARMA si la temperatura supera T_max o la luz supera el umbral de tapa abierta. |
| | **4.3** | El sistema saldrá solo de ALARMA cuando la temperatura baje de T_max − dT y la luz vuelva por debajo del umbral. |
| | **4.4** | Desde ALARMA se podrá entrar a SET_UP para corregir los límites. |
| **Comunicación Bluetooth** | **5.1** | El sistema se comunicará con el HM-10 por USART1 a 9600 baudios, con recepción por interrupciones. |
| | **5.2** | El sistema enviará la telemetría cada 1000 ms. |
| | **5.3** | El sistema aceptará los comandos `SET_T`, `SET_TMAX` y `MODE=SETUP`, validará los valores y responderá `ACK` o `NACK`. |
| | **5.4** | El sistema enviará una alerta al entrar en ALARMA, indicando el motivo. |
| **Almacenamiento EEPROM** | **6.1** | T_set y T_max se guardarán en una EEPROM AT24C256 por I2C. |
| | **6.2** | Al iniciar, el sistema leerá la configuración y validará su integridad con un byte de verificación. |
| | **6.3** | Si la configuración no es válida, se cargarán valores por defecto y se escribirán en la EEPROM. |
| **Arquitectura** | **7.1** | El firmware será un ejecutivo cíclico con *tick* de 1 ms y tareas que se comunican por colas de eventos. |
| | **7.2** | El código no tendrá demoras bloqueantes en el ciclo principal. |
| | **7.3** | Cada vuelta del *super-loop* completará en menos de 1 ms, medido con el contador DWT. |
| **Hardware** | **8.1** | Todos los módulos se montarán sobre una placa que se enchufa en los conectores Arduino de la NUCLEO. |

<p align="center"><em>Tabla 2.2: Requisitos definitivos del sistema.</em></p>

En la sección 4.9 se detalla el cumplimiento de estos requisitos.

### 2.2 Casos de uso

Se identificaron cuatro casos de uso, detallados en las Tablas 2.3 a 2.6.

La Tabla 2.3 describe el caso más frecuente: el monitoreo y control térmico en modo NORMAL.

| **Elemento** | **Definición** |
| :--- | :--- |
| Disparador | El sistema se enciende o finaliza el modo SET_UP. |
| Precondiciones | El sistema recuperó T_set y T_max de la EEPROM. |
| Flujo principal | El microcontrolador adquiere las lecturas del LM35 y de la LDR. El LCD y la aplicación muestran la temperatura, la luz y el modo. Si la temperatura baja de T_set − dT, el sistema pasa a HEATING, enciende el calefactor y el LED RGB en azul. Cuando la temperatura alcanza T_set, vuelve a NORMAL (LED verde) y apaga el calefactor. |
| Flujo alternativo A | La temperatura supera T_max o la luz supera el umbral: se apaga el calefactor y se pasa a ALARMA (caso de uso 3). |

<p align="center"><em>Tabla 2.3: Caso de uso 1 — monitoreo y control térmico.</em></p>

La Tabla 2.4 describe la configuración de los límites desde el teclado.

| **Elemento** | **Definición** |
| :--- | :--- |
| Disparador | El usuario presiona la tecla 3 o envía el comando `MODE=SETUP` por Bluetooth. |
| Precondiciones | El sistema está en NORMAL, HEATING o ALARMA. |
| Flujo principal | El sistema pasa a SET_UP y el LED RGB se enciende en amarillo. El LCD muestra "SETUP 1/2 T min". El usuario ajusta el valor con las teclas 1 y 2 en pasos de 0,5 °C y avanza con la tecla 3 a "SETUP 2/2 T max". Al confirmar con la tecla 3, el sistema guarda ambos valores en la EEPROM y vuelve a NORMAL. |
| Flujo alternativo A | El usuario cancela con la tecla 4: se descartan los cambios y se vuelve a NORMAL. |
| Flujo alternativo B | Pasan 10 s sin pulsar teclas: se descartan los cambios y se vuelve a NORMAL. |
| Flujo alternativo C | Falla la escritura en la EEPROM: se muestra "ERROR EEPROM" y se conservan los valores previos. |

<p align="center"><em>Tabla 2.4: Caso de uso 2 — configuración de temperaturas en SET_UP.</em></p>

La Tabla 2.5 describe el escenario de alarma.

| **Elemento** | **Definición** |
| :--- | :--- |
| Disparador | La temperatura supera T_max o la luz supera el umbral de tapa abierta. |
| Precondiciones | El sistema está en NORMAL o HEATING. |
| Flujo principal | El sistema pasa a ALARMA y apaga el calefactor. El LED RGB parpadea en rojo y el *buzzer* suena de forma pulsante. El LCD muestra "ALT TEMP!" o "TAPA ABIERTA!" y se envía la alerta por Bluetooth. |
| Flujo alternativo A | El usuario presiona la tecla 1: se silencia el *buzzer*, pero se mantienen el LED y el mensaje. |
| Flujo alternativo B | La temperatura baja de T_max − dT y la luz vuelve por debajo del umbral: el sistema vuelve solo a NORMAL. |
| Flujo alternativo C | El usuario presiona la tecla 3: entra a SET_UP para corregir los límites. |

<p align="center"><em>Tabla 2.5: Caso de uso 3 — alarma por sobretemperatura o tapa abierta.</em></p>

La Tabla 2.6 describe la operación remota.

| **Elemento** | **Definición** |
| :--- | :--- |
| Disparador | La aplicación web se conecta al módulo HM-10. |
| Precondiciones | El HM-10 está energizado y el USART1 inicializado a 9600 baudios. |
| Flujo principal | El firmware envía cada 1000 ms una trama con la temperatura, la luz, T_set, T_max, el estado del calefactor y el modo. La aplicación la muestra en pantalla. El usuario envía un nuevo valor, por ejemplo `SET_TMAX=40.0`. El firmware lo valida, lo guarda en la EEPROM y responde `ACK`. |
| Flujo alternativo A | El comando no es válido o el valor está fuera de rango (por ejemplo, T_max menor que T_set): se descarta y se responde `NACK: INVALID_CMD`. |

<p align="center"><em>Tabla 2.6: Caso de uso 4 — telemetría y control remoto por Bluetooth.</em></p>

### 2.3 Descripción de módulos y tecnologías utilizadas

A continuación se describen los componentes de hardware utilizados. Todos los periféricos son módulos comerciales que se enchufan en la placa de expansión diseñada (sección 3.3). Las imágenes de esta sección son las publicadas por los proveedores de cada módulo.

#### 2.3.1 STM32 NUCLEO-F103RB

La placa NUCLEO-F103RB, ilustrada en la Figura 2.1, es la unidad de procesamiento central del sistema.
- **Microcontrolador:** STM32F103RB, con núcleo ARM Cortex-M3, 128 KB de memoria FLASH y 20 KB de RAM [2]. En el trabajo el reloj se configuró a 64 MHz a partir del oscilador interno HSI y el PLL.
- **Periféricos que usa el sistema:** el ADC de 12 bits, el bus I2C y un USART libre, ya que el USART2 queda reservado para el puerto serie virtual del ST-LINK.
- **Depurador ST-LINK integrado:** permite medir tiempos y observar variables en tiempo real.
- **Conectores Arduino Uno R3:** permitieron diseñar una placa de expansión que se enchufa directamente sobre ella.

<div align="center">
  <img src="img/foto_nucleo.jpg" alt="Placa NUCLEO-F103RB" width="40%">
  <p><em>Figura 2.1: Placa de desarrollo STM32 NUCLEO-F103RB.</em></p>
</div>

#### 2.3.2 Sensor de temperatura LM35

El módulo EM1-6603, mostrado en la Figura 2.2, contiene un sensor LM35 que entrega 10 mV/°C [3].
- **Conexión:** se alimenta con 5 V y su salida va al canal 0 del ADC1.
- **Resolución:** con una referencia de 3,3 V y 12 bits, cada cuenta equivale a unos 0,08 °C.
- **Compatibilidad con el ADC:** en el rango de uso la salida no supera 1,5 V, así que puede conectarse directamente aunque el sensor se alimente con 5 V.

<div align="center">
  <img src="img/foto_lm35.jpg" alt="Módulo LM35" width="40%">
  <p><em>Figura 2.2: Módulo sensor de temperatura LM35.</em></p>
</div>

#### 2.3.3 Módulo LDR

El módulo EM5013, mostrado en la Figura 2.3, incluye la LDR, el resistor del divisor y un comparador LM393.
- **Salida usada:** la analógica (AO), conectada al canal 1 del ADC1. La salida digital del comparador no se usa.
- **Alimentación:** 3,3 V, porque las entradas analógicas no toleran 5 V.
- **Sentido de la variación:** al aumentar la luz, la tensión de salida baja. Por eso el firmware invierte la lectura y, en el sistema, un valor mayor indica más luz.

<div align="center">
  <img src="img/foto_ldr.jpg" alt="Módulo LDR" width="40%">
  <p><em>Figura 2.3: Módulo LDR utilizado para detectar la apertura de la tapa.</em></p>
</div>

#### 2.3.4 Display LCD 16×2 con adaptador I2C PCF8574

El display EM2004, mostrado en la Figura 2.4, tiene un controlador compatible con el HD44780 [7] y se alimenta con 5 V.
- **Adaptador PCF8574 [8]:** lo maneja en modo de 4 bits por I2C, con solo dos señales, en la dirección 0x27. Incluye el preset de contraste y los resistores de *pull-up* del bus.
- **Montaje:** en la placa diseñada, el display y el adaptador van separados, cada uno en su tira de pines, unidos pin a pin por pistas.

<div align="center">
  <img src="img/foto_lcd.jpg" alt="Display LCD 16x2" width="40%">
  <img src="img/foto_i2c_pcf8574.jpg" alt="Adaptador I2C PCF8574" width="34%">
  <p><em>Figura 2.4: Display LCD 16×2 (EM2004), a la izquierda, y adaptador I2C PCF8574, a la derecha.</em></p>
</div>

#### 2.3.5 Módulo Bluetooth HM-10

El módulo Bluetooth de bajo consumo (*Bluetooth Low Energy*, BLE), mostrado en la Figura 2.5, se comunica con el microcontrolador por USART1 a 9600 baudios, 8N1.
- **Compatibilidad:** el módulo utilizado se anuncia como "BT05", es compatible con el HM-10 [6] y expone el servicio 0xFFE0 con la característica 0xFFE1, por la que viajan los datos en ambos sentidos.
- **Alimentación:** incluye su propio regulador y se alimenta con 5 V.

<div align="center">
  <img src="img/foto_hm10.jpg" alt="Módulo Bluetooth HM-10" width="40%">
  <p><em>Figura 2.5: Módulo Bluetooth HM-10.</em></p>
</div>

#### 2.3.6 EEPROM AT24C256

El módulo ARD MEM256KI2C, mostrado en la Figura 2.6, se basa en la memoria AT24C256 [5].
- **Capacidad:** 256 kbit (32 KB), en páginas de 64 bytes.
- **Escritura:** tiempo de escritura interna de hasta 5 ms.
- **Conexión:** comparte el bus I2C con el LCD y responde en la dirección 0x50, con direccionamiento de 16 bits.
- **Uso en el sistema:** guarda T_set y T_max ante cortes de alimentación.

<div align="center">
  <img src="img/foto_eeprom.jpg" alt="Módulo EEPROM AT24C256" width="40%">
  <p><em>Figura 2.6: Módulo de memoria EEPROM AT24C256.</em></p>
</div>

#### 2.3.7 LED RGB

El módulo EM2023, mostrado en la Figura 2.7, es un LED RGB de cátodo común con sus resistores limitadores incorporados. Cada color se enciende con nivel alto e indica el modo del sistema (Tabla 3.5).

<div align="center">
  <img src="img/foto_rgb.jpg" alt="Módulo LED RGB" width="40%">
  <p><em>Figura 2.7: Módulo LED RGB.</em></p>
</div>

#### 2.3.8 Buzzer activo

El módulo EM1-1513, mostrado en la Figura 2.8, incluye el transistor de excitación y se activa con nivel bajo. Se alimenta con 3,3 V para que el nivel alto del pin lo apague por completo.

<div align="center">
  <img src="img/foto_buzzer.jpg" alt="Módulo buzzer" width="40%">
  <p><em>Figura 2.8: Módulo buzzer activo.</em></p>
</div>

#### 2.3.9 Teclado de membrana 1×4

El teclado EM1-2720, mostrado en la Figura 2.9, tiene un terminal común conectado a GND y uno por tecla. Las teclas van a entradas con *pull-up* interno, por lo que una tecla presionada se lee como nivel bajo. El antirrebote se realiza por software, de forma no bloqueante.

<div align="center">
  <img src="img/foto_teclado.jpg" alt="Teclado de membrana 1x4" width="40%">
  <p><em>Figura 2.9: Teclado de membrana 1×4.</em></p>
</div>

#### 2.3.10 DIP switch y presets

Un *dip switch* de 4 llaves (EM5820DS4), mostrado en la Figura 2.10, permite elegir para cada canal analógico entre el sensor real y una tensión ajustable. Así se pueden recorrer todos los estados del sistema sin calentar el LM35 ni modificar la iluminación a traves de presets de 10 KΩ.

<div align="center">
  <img src="img/foto_dip_presets.jpg" alt="DIP switch de 4 llaves" width="40%">
  <p><em>Figura 2.10: DIP switch de 4 llaves (EM5820DS4) utilizado para el modo de prueba.</em></p>
</div>

#### 2.3.11 Calefactor

La etapa de calefacción se representó con un LED rojo de 5 mm y un resistor de 330 Ω en la salida PB0, que en la Propuesta comandaba un módulo de relé. El firmware es el mismo en ambos casos.

---

## Capítulo 3: Diseño e implementación

### 3.1 Arquitectura de hardware

El sistema se implementó sobre la NUCLEO-F103RB. Todos los módulos se conectan mediante la placa de expansión descripta en la sección 3.3, que se enchufa en los conectores Arduino. La Tabla 3.1 detalla la asignación de pines.

| **Componente** | **Señal** | **Pin STM32** | **Conector Arduino** | **Notas** |
| :--- | :--- | :--- | :--- | :--- |
| LM35 | Salida | PA0 (ADC1_IN0) | A0 | Alimentado con 5 V. |
| LDR | Salida analógica | PA1 (ADC1_IN1) | A1 | Alimentado con 3,3 V. |
| Teclado | Tecla 1 (+ / silenciar) | PA8 | D7 | *Pull-up* interno. |
| Teclado | Tecla 2 (−) | PB10 | D6 | *Pull-up* interno. |
| Teclado | Tecla 3 (SETUP / guardar) | PB5 | D4 | *Pull-up* interno. |
| Teclado | Tecla 4 (cancelar) | PC0 | A5 | *Pull-up* interno. |
| LED RGB | R / G / B | PA6 / PA7 / PB6 | D12 / D11 / D10 | Cátodo común, activo en alto. |
| *Buzzer* | Señal | PC7 | D9 | Activo en bajo. |
| Calefactor | Salida | PB0 | A3 | LED + 330 Ω (relé en la Propuesta). |
| HM-10 | TXD → RX del MCU | PA10 (USART1_RX) | D2 | 9600 baudios, 8N1. |
| HM-10 | RXD ← TX del MCU | PA9 (USART1_TX) | D8 | 9600 baudios, 8N1. |
| HM-10 | STATE | PC1 | A4 | No utilizado. |
| LCD (PCF8574) y EEPROM | SDA | PB9 (I2C1_SDA) | D14 | 100 kHz; LCD 0x27, EEPROM 0x50. |
| LCD (PCF8574) y EEPROM | SCL | PB8 (I2C1_SCL) | D15 | I2C1 remapeado. |
| LED de la placa (LD2) | — | PA5 | D13 | Indicador de funcionamiento. |

<p align="center"><em>Tabla 3.1: Asignación de pines del sistema.</em></p>

Los pines D0 y D1 quedan libres porque los usa el puerto serie virtual del ST-LINK.

El *dip switch* no usa pines adicionales: se intercala entre los sensores y las entradas A0 y A1, como se resume en la Tabla 3.2. Por cada canal se cierra una sola llave; el firmware no distingue el origen de la señal.

| **Llave** | **Conecta** | **Hacia** |
| :---: | :--- | :--- |
| 1 | Salida del LM35 | A0 (PA0) |
| 2 | Cursor del preset RV1 | A0 (PA0) |
| 3 | Salida analógica de la LDR | A1 (PA1) |
| 4 | Cursor del preset RV2 | A1 (PA1) |

<p align="center"><em>Tabla 3.2: Conexión del dip switch.</em></p>

Todo el sistema se alimenta desde la NUCLEO, que recibe energía por el USB del ST-LINK.
- **5 V:** LM35, HM-10, EEPROM y LCD con adaptador. El LM35 necesita al menos 4 V [3] y el controlador HD44780 trabaja a 5 V. Los *pull-up* del adaptador llevan el bus I2C a 5 V, lo que es admisible porque PB8 y PB9 toleran 5 V.
- **3,3 V:** LDR, *buzzer* y presets, por los motivos indicados en la sección 2.3.

### 3.2 Diseño de firmware (máquinas de estado)

El firmware se desarrolló en C con la biblioteca HAL de STMicroelectronics, sin sistema operativo (*bare metal*), como un ejecutivo cíclico (*super-loop*) del tipo *Event-Triggered System*. El comportamiento se modeló con máquinas de estado (*statecharts*), a partir de las cuales se escribió el código. Todos los estados llevan el prefijo ST_. En los diagramas, los estados de la máquina principal se llaman ST_INIT, ST_NORMAL, ST_HEATING, ST_SET_UP y ST_ALARMA; en el código llevan además el prefijo del módulo (ST_SYS_INIT, ST_SYS_NORMAL, etc.).

La máquina principal, implementada en `task_system.c`, se ilustra en la Figura 3.1.

<div align="center">
  <img src="statecharts_tf/task_system_Export.png" alt="Statechart de task_system" width="95%">
  <p align="center"><em>Figura 3.1: Statechart de la máquina de estados principal (task_system).</em></p>
</div>

La Tabla 3.3 detalla sus transiciones. Cuando se cumplen a la vez la condición de alarma y otra, se evalúa primero la alarma, por seguridad.

| **Estado origen** | **Evento y condición** | **Estado destino** |
| :--- | :--- | :--- |
| ST_INIT | EV_INIT_DONE (primera medición válida) | ST_NORMAL |
| ST_NORMAL | EV_SENSE_TICK [T > T_max o luz > UMBRAL_LUZ] | ST_ALARMA |
| ST_NORMAL | EV_SENSE_TICK [T < T_set − dT] | ST_HEATING |
| ST_NORMAL | EV_REQ_SETUP | ST_SET_UP |
| ST_HEATING | EV_SENSE_TICK [T > T_max o luz > UMBRAL_LUZ] | ST_ALARMA |
| ST_HEATING | EV_SENSE_TICK [T ≥ T_set] | ST_NORMAL |
| ST_HEATING | EV_REQ_SETUP | ST_SET_UP |
| ST_SET_UP | EV_REQ_SAVE (guarda T_set y T_max en EEPROM) | ST_NORMAL |
| ST_SET_UP | EV_REQ_NORMAL (cancelar) | ST_NORMAL |
| ST_SET_UP | EV_SETUP_TIMEOUT | ST_NORMAL |
| ST_ALARMA | EV_SENSE_TICK [T ≤ T_max − dT y luz ≤ UMBRAL_LUZ] | ST_NORMAL |
| ST_ALARMA | EV_REQ_SETUP | ST_SET_UP |

<p align="center"><em>Tabla 3.3: Transiciones de la máquina de estados principal.</em></p>

Además, en NORMAL, HEATING y ALARMA, los eventos EV_REQ_SET_PARAM y EV_REQ_SET_TMAX, que llegan por Bluetooth, actualizan T_set y T_max y los guardan en la EEPROM. En SET_UP esos eventos se ignoran, porque los mismos valores se están editando con el teclado. Si la escritura falla, se conserva el valor previo y se muestra "ERROR EEPROM". Al entrar en ALARMA, además de apagar el calefactor y registrar la causa, se genera el evento EV_ALERTA_SISTEMA para que `task_bluetooth` envíe la alerta. El valor de dT define tanto la histéresis de calefacción como la de salida de la alarma.

La luz se calcula como 4095 menos las cuentas del ADC. Como en el módulo utilizado la tensión baja al aumentar la luz, el valor crece con la iluminación: con la tapa cerrada la lectura es baja y, al abrirse, supera el umbral. El umbral final, ajustado sobre el montaje, es de 3000 cuentas (`UMBRAL_LUZ_INI` en `task_system.c`).

#### 3.2.1 Arquitectura de ejecución

El *super-loop* está implementado en `app.c`. La interrupción del *SysTick* incrementa el contador `g_app_tick_cnt` cada 1 ms y `app_update()` consume un *tick* por vez, ejecutando las tareas en el orden de la Tabla 3.4. Los tiempos internos (muestreo, parpadeos, refresco y telemetría) se resuelven con contadores en milisegundos y no con demoras. La única demora bloqueante está en la inicialización del LCD, antes de entrar al ciclo principal.

| **Tarea** | **Función** | **Tiempos internos** |
| :--- | :--- | :--- |
| `task_button` | Lectura de las 4 teclas con antirrebote. | Antirrebote de 20 ms. |
| `task_sensor` | Adquisición del LM35 y la LDR; genera EV_SENSE_TICK. | Muestreo cada 10 ms; promedio de 10 muestras. |
| `task_actuator` | Salidas de LED RGB, calefactor, *buzzer* y LED de la placa. | Parpadeo de 500 ms. |
| `task_display` | Escritura no bloqueante en el LCD. | Un byte por I2C por milisegundo (cuatro por carácter); mensajes de 2 s. |
| `task_signaling` | Colores del LED RGB, calefactor y *buzzer* según el modo. | Parpadeo de alarma cada 500 ms. |
| `task_ui` | Teclas, menú de SET_UP y pantallas. | Refresco cada 500 ms; *timeout* de 10 s. |
| `task_bluetooth` | Telemetría, análisis de comandos y alertas. | Telemetría cada 1000 ms. |
| `task_system` | Máquina de estados principal. | Guiada por eventos. |

<p align="center"><em>Tabla 3.4: Tareas del sistema, en orden de ejecución.</em></p>

Las tareas se comunican mediante colas de eventos, como se muestra en la Figura 3.2. El orden de ejecución garantiza que cada cola esté inicializada antes de que otra tarea le envíe un evento.

```mermaid
flowchart LR
    TICK(["SysTick 1 ms"]) --> APP["app_update()"]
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
    SIG -- "LED RGB, calefactor, buzzer" --> ACT["task_actuator"]
    SYS -- "EV_ACT_LED_BLINK" --> ACT
```

<p align="center"><em>Figura 3.2: Arquitectura de software: tareas y eventos intercambiados por sus colas.</em></p>

En cada vuelta, `app_update()` mide el tiempo de ejecución de cada tarea con el contador de ciclos DWT, como se muestra en el Código 3.1. En la línea 170 se reinicia el contador y en la 173 se ejecuta la tarea. En las líneas 176 a 188 se registran el número de ejecuciones (NOE), el último tiempo (LET), el mínimo (BCET) y el máximo (WCET), y en la línea 190 se acumula el tiempo total de la vuelta.

```c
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
```

<p align="center"><em>Código 3.1: Despachador de tareas con medición de tiempos (app.c).</em></p>

#### 3.2.2 Señalización y actuadores

`task_signaling` traduce el modo del sistema en las salidas de la Tabla 3.5, y `task_actuator` las aplica sobre los pines. Sus *statecharts* se presentan en las Figuras 3.3 y 3.4.

La máquina de `task_signaling` tiene un estado por modo (ST_INIT, ST_NORMAL, ST_HEATING, ST_SET_UP y ST_ALARMA) y cambia de estado con el evento EV_MODE_CHANGED que envía `task_system`. La acción de entrada de cada estado fija el color del LED RGB (0 apagado, 1 verde, 2 azul, 3 amarillo y 4 rojo), el calefactor y el *buzzer*. En ST_ALARMA, dos reacciones `every 500 ms` alternan el LED rojo y el *buzzer*; el evento EV_REQ_MUTE silencia el *buzzer* sin apagar el LED, y la acción de salida lo apaga. Desde ST_ALARMA se puede pasar a ST_SET_UP o volver a ST_NORMAL.

| **Modo** | **LED RGB** | **Calefactor** | ***Buzzer*** |
| :--- | :--- | :---: | :--- |
| INIT | Apagado | Apagado | Apagado |
| NORMAL | Verde | Apagado | Apagado |
| HEATING | Azul | Encendido | Apagado |
| SET_UP | Amarillo | Apagado | Apagado |
| ALARMA | Rojo intermitente (500 ms) | Apagado | Pulsante (500 ms), silenciable |

<p align="center"><em>Tabla 3.5: Salidas de señalización según el modo.</em></p>

<div align="center">
  <img src="statecharts_tf/signaling_statechart_Export.png" alt="Statechart de task_signaling" width="85%">
  <p align="center"><em>Figura 3.3: Statechart de la señalización (task_signaling).</em></p>
</div>

<div align="center">
  <img src="statecharts_tf/actuator_statechart_Export.png" alt="Statechart de task_actuator" width="85%">
  <p align="center"><em>Figura 3.4: Statechart del actuador (task_actuator).</em></p>
</div>

#### 3.2.3 Interfaz de usuario local

`task_ui` interpreta las teclas según el modo (Tabla 3.6) y `task_display` escribe en el LCD de a un byte por I2C por milisegundo para no bloquear el ciclo principal: cada carácter se envía en cuatro pasos (nibble alto y nibble bajo, cada uno con la señal EN en 1 y luego en 0), de modo que una pantalla completa se redibuja en 136 ms. Las pantallas de monitoreo muestran la temperatura, T_set, la luz y el modo, y se refrescan cada 500 ms. La edición recorre dos pantallas: "SETUP 1/2 T min" y "SETUP 2/2 T max". Los *statecharts* de `task_ui`, `task_display` y `task_button` se presentan en las Figuras 3.5 a 3.7.

La máquina de `task_ui` (Figura 3.5) sigue el modo del sistema mediante EV_MODE_CHANGED y tiene cuatro estados principales:
- **ST_UI_INIT:** muestra la pantalla de inicio hasta que el sistema pasa a NORMAL.
- **ST_UI_MONITOR:** estado compuesto con los subestados ST_UI_NORMAL y ST_UI_HEATING, cada uno con su pantalla. Refresca el LCD cada 500 ms y la tecla 3 pide entrar a SET_UP.
- **ST_UI_ALARMA:** muestra la pantalla de alarma; la tecla 1 silencia el *buzzer* y la tecla 3 pide entrar a SET_UP.
- **ST_UI_SETUP:** al entrar copia T_set y T_max en variables de edición. Tiene dos subestados: ST_UI_EDIT_TSET y ST_UI_EDIT_TMAX. En cada uno, las teclas 1 y 2 suben o bajan el valor en pasos de 0,5 °C dentro de sus límites, y T_max no puede quedar por debajo de T_set. La tecla 3 pasa de T_set a T_max y, en T_max, genera EV_REQ_SAVE para guardar. La tecla 4 cancela, y tras 10 s sin pulsar teclas se genera EV_SETUP_TIMEOUT y se vuelve a monitoreo.



| **Tecla** | **NORMAL y HEATING** | **SET_UP** | **ALARMA** |
| :---: | :--- | :--- | :--- |
| 1 | — | Incrementa 0,5 °C | Silencia el *buzzer* |
| 2 | — | Decrementa 0,5 °C | — |
| 3 | Entra a SET_UP | Pasa de T_set a T_max; en T_max guarda | Entra a SET_UP |
| 4 | — | Cancela | — |

<p align="center"><em>Tabla 3.6: Función de las teclas según el modo.</em></p>

<div align="center">
  <img src="statecharts_tf/task_ui_Export_Export.png" alt="Statechart de task_ui" width="85%">
  <p align="center"><em>Figura 3.5: Statechart de la interfaz de usuario (task_ui).</em></p>
</div>

<div align="center">
  <img src="statecharts_tf/task_display_Export.png" alt="Statechart de task_display" width="85%">
  <p align="center"><em>Figura 3.6: Statechart de la escritura en el LCD (task_display).</em></p>
</div>

<div align="center">
  <img src="statecharts_tf/task_button_Export.png" alt="Statechart de task_button" width="70%">
  <p align="center"><em>Figura 3.7: Statechart del antirrebote de las teclas (task_button).</em></p>
</div>

#### 3.2.4 Adquisición analógica

El ADC1 se configuró con un tiempo de muestreo de 239,5 ciclos y un reloj de 10,67 MHz. Cada 10 ms se convierten ambos canales por consulta (*polling*), con un tiempo máximo de espera de 1 ms, y cada 10 muestras se calcula un promedio que genera el evento EV_SENSE_TICK, es decir, una medición cada 100 ms. La temperatura se obtiene dividiendo la tensión medida por 10 mV/°C.

#### 3.2.5 Persistencia en EEPROM

La configuración se guarda en un registro de 8 bytes al comienzo de la memoria:
- dos bytes de identificación (0xA5 y 0x5A);
- T_set y T_max como enteros de 16 bits en décimas de grado;
- un byte de verificación, calculado como el complemento de la suma de los seis anteriores.

Al iniciar, el sistema lee el registro. Si la lectura falla o los datos no son válidos, carga los valores por defecto y los escribe.

#### 3.2.6 Telemetría Bluetooth

`task_bluetooth` gestiona la comunicación por USART1 con recepción por interrupciones. Cada 1000 ms envía una trama con el formato:

```
T=23.5;L=512;TS=25.0;TM=40.0;R=0;M=NORMAL
```

donde:
- `T`, `TS` y `TM` son la temperatura medida, la objetivo y la máxima;
- `L` es la luz en cuentas (0 a 4095);
- `R` es el estado del calefactor;
- `M` es el modo: `INIT`, `NORMAL`, `HEATING`, `SETUP` o `ALARMA`.

Los comandos se resumen en la Tabla 3.7. Todas las líneas terminan en `\r\n`.

| **Mensaje** | **Sentido** | **Función** | **Respuesta** |
| :--- | :--- | :--- | :--- |
| `SET_T=27.5` | Aplicación → placa | Modifica T_set (no puede superar T_max) | `ACK` o `NACK: INVALID_CMD` |
| `SET_TMAX=40.0` | Aplicación → placa | Modifica T_max (no puede ser menor que T_set) | `ACK` o `NACK: INVALID_CMD` |
| `MODE=SETUP` | Aplicación → placa | Pasa al modo SET_UP | `ACK` |
| `ALERTA: ALT TEMP!` | Placa → aplicación | Alerta por sobretemperatura | — |
| `ALERTA: TAPA ABIERTA!` | Placa → aplicación | Alerta por apertura de tapa | — |

<p align="center"><em>Tabla 3.7: Comandos y mensajes del protocolo Bluetooth.</em></p>

El *statechart* de `task_bluetooth` se presenta en la Figura 3.8. Tiene dos estados, DESCONECTADO y CONECTADO, que cambian con los eventos linkUp y linkDown. En CONECTADO se envía la telemetría cada 1 s y, al recibir alertaSistema (el evento EV_ALERTA_SISTEMA de `task_system`), la alerta. Dentro de CONECTADO, el subestado ACTIVO espera una línea completa; al recibirla la interpreta y un *choice* decide la respuesta: `SET_T` genera EV_REQ_SET_PARAM, `SET_TMAX` genera EV_REQ_SET_TMAX y `MODE=SETUP` genera EV_REQ_SETUP, los tres con `ACK`, y cualquier otro comando responde `NACK`. Como el pin STATE del HM-10 no se conectó, el firmware genera linkUp al iniciar y el enlace se considera siempre activo.

<div align="center">
  <img src="statecharts_tf/bluetooth_statechart_Export.png" alt="Statechart de task_bluetooth" width="85%">
  <p align="center"><em>Figura 3.8: Statechart de la comunicación Bluetooth (task_bluetooth).</em></p>
</div>

### 3.3 Esquema eléctrico y vistas de la placa

El circuito se diseñó en KiCad 7 como una placa de expansión (*shield*) que se enchufa en los conectores Arduino de la NUCLEO (CN5, CN6, CN8 y CN9). Su esquema eléctrico se presenta en la Figura 3.9.
- **Módulos:** cada uno va en una tira de pines hembra, de modo que puede reemplazarse sin desoldar.
- **LCD y adaptador:** van en el extremo que sobresale de la NUCLEO, unidos pin a pin por 16 pistas. El conector I2C del adaptador se une con cuatro cables a la tira J6 de la placa, y por esos mismos cables recibe la alimentación.

<div align="center">
  <img src="img/esquematico_shield.png" alt="Esquema eléctrico del shield" width="95%">
  <p align="center"><em>Figura 3.9: Esquema eléctrico de la placa de expansión para la NUCLEO-F103RB.</em></p>
</div>

La placa es de simple faz, con todo el cobre del lado de las soldaduras, para poder fabricarla sin agujeros metalizados.
- **Tamaño:** 148,6 × 52,3 mm.
- **Pistas:** 0,4 mm en señales y 0,8 mm en alimentación, con separaciones mínimas de 0,4 mm, por encima de los 12 mils que exige el fabricante.
- **Puentes:** los cuatro cruces que no pudieron resolverse en una sola capa se hacen con puentes de cable (JP1 a JP4).
- **Plano de masa:** ocupa el resto del cobre.
- **Verificación:** la placa pasó la verificación de reglas de diseño (DRC) sin errores y sin conexiones pendientes.

La Figura 3.10 muestra la vista de armado del lado de los componentes, donde se observa la disposición de los módulos, los presets, el dip switch y los puentes de cable JP1 a JP4; por su parte, la Figura 3.11 ilustra la capa de cobre vista desde el lado de las soldaduras junto con el plano de masa.

<div align="center">
  <img src="img/placa_shield_armado.png" alt="Vista de armado de la placa" width="95%">
  <p align="center"><em>Figura 3.10: Vista de armado del lado de los componentes. En gris se indican los puentes de cable JP1 a JP4.</em></p>
</div>

<div align="center">
  <img src="img/placa_shield_cobre.png" alt="Capa de cobre de la placa" width="95%">
  <p align="center"><em>Figura 3.11: Capa de cobre vista desde el lado de las soldaduras, con el plano de masa.</em></p>
</div>



### 3.4 Aplicación web

Como complemento de la interfaz física se desarrolló una aplicación web que se conecta a la placa por Bluetooth directamente desde el navegador, mediante la interfaz Web Bluetooth. Está publicada con GitHub Pages desde la carpeta `docs` del repositorio, en [Estación Ambiental](https://valenlop.github.io/tdse-tf_2026-2doC_1-01/), y funciona en Chrome y Edge, tanto en Android como en computadora.

Desde la aplicación el usuario puede:
- ver en tiempo real la temperatura, la luz, el modo del sistema y el estado del calefactor;
- ver los valores actuales de T_set y T_max;
- recibir el aviso de alarma con su motivo;
- modificar T_set y T_max, con validación de los valores;
- enviar comandos de texto desde una consola, y probar la interfaz sin placa con un modo de demostración.


---

## Capítulo 4: Ensayos y resultados

En este capítulo se presentan los ensayos realizados sobre el prototipo: pruebas funcionales de hardware y firmware, pruebas de integración, consumo, uso de memoria, tiempos de ejecución y cumplimiento de requisitos. Los estados se indican con ✅ (verificado) y ⬜ (pendiente de ensayo).

### 4.1 Pruebas funcionales de hardware

La Tabla 4.1 resume los ensayos funcionales de hardware.

| **Ensayo** | **Resultado** | **Estado** |
| :--- | :--- | :---: |
| Continuidad de la placa soldada | Verificación de pistas y ausencia de cortocircuitos antes de energizar | ⬜ |
| LM35 | Comparación con un termómetro de referencia | ⬜ |
| LDR | La lectura de luz crece al iluminar el sensor y supera el umbral al destaparlo | ✅ |
| Presets y DIP switch | Cada preset recorre el rango completo y reemplaza al sensor correspondiente | ✅ |
| Teclado 1×4 | Las cuatro teclas generan su evento con antirrebote | ✅ |
| LCD con PCF8574 | Inicialización correcta y visualización de monitoreo y SET_UP | ✅ |
| LED RGB | Colores correctos en cada modo | ✅ |
| *Buzzer* | Suena solo en ALARMA y se silencia con la tecla 1 | ✅ |
| Calefactor (LED en PB0) | Enciende en HEATING y se apaga al volver a NORMAL | ✅ |
| HM-10 | Conexión desde la aplicación web, recepción de telemetría y comandos | ✅ |
| EEPROM | Lectura y escritura de T_set y T_max | ✅ |

<p align="center"><em>Tabla 4.1: Ensayos funcionales de hardware.</em></p>

### 4.2 Pruebas funcionales de firmware

La Tabla 4.2 resume los ensayos funcionales de firmware.

| **Ensayo** | **Resultado** | **Estado** |
| :--- | :--- | :---: |
| Antirrebote de teclas | Un único evento por pulsación | ✅ |
| Adquisición y promedio del ADC | Lecturas estables; una medición cada 100 ms | ✅ |
| Calefacción con histéresis | NORMAL → HEATING bajo T_set − dT y regreso al superar T_set | ✅ |
| Alarma por temperatura | Paso a ALARMA al superar T_max, con LED rojo, *buzzer*, "ALT TEMP!" y alerta | ✅ |
| Alarma por tapa abierta | Paso a ALARMA al superar el umbral de luz, con "TAPA ABIERTA!" | ✅ |
| Salida automática de ALARMA | Regreso a NORMAL sin intervención al normalizarse las condiciones | ✅ |
| Entrada a SET_UP desde ALARMA | La tecla 3 abre el menú de configuración | ✅ |
| Edición y guardado en SET_UP | T_set y T_max editados en pasos de 0,5 °C y guardados | ✅ |
| Cancelación y *timeout* de SET_UP | Se conservan los valores anteriores | ✅ |
| Persistencia tras corte de alimentación | Se recuperan los últimos valores guardados | ⬜ |
| Comandos `SET_T` y `SET_TMAX` | Valores válidos aceptados (`ACK`) e inválidos rechazados (`NACK`), también en ALARMA | ✅ |
| Telemetría periódica | Una trama por segundo con el formato de la sección 3.2.6 | ✅ |

<p align="center"><em>Tabla 4.2: Ensayos funcionales de firmware.</em></p>

### 4.3 Pruebas de integración

Se validó el funcionamiento conjunto de sensores, máquina de estados, señalización, interfaz local, EEPROM y aplicación web, recorriendo los cuatro casos de uso de la sección 2.2. Esto se validó en protoboard, queda pendiente corroborar que funcione en PCB.

### 4.4 Medición y análisis de consumo

El consumo se mide con un amperímetro en serie con la alimentación de 5 V del sistema completo, en cada modo y sin y con el modo *sleep* habilitado (sección 4.8). La corriente propia del microcontrolador puede medirse retirando el puente JP6 (IDD) de la NUCLEO e intercalando el amperímetro [1].

| **Modo** | **Corriente (mA)** | **Potencia (W)** | **Observaciones** |
| :--- | ---: | ---: | :--- |
| NORMAL | 100 mA | 0.50 W | Sensores, LCD y HM-10 conectado. |
| HEATING | 105 mA | 0.52 W | Con el calefactor encendido. |
| ALARMA | 110 mA | 0.55 W | *Buzzer* y LED rojo activos. |
| NORMAL con *sleep* | 85 mA | 0.43 W | `HAL_PWR_EnterSLEEPMode` habilitado. |

<p align="center"><em>Tabla 4.3: Consumo total medido a 5 V.</em></p>

### 4.5 Análisis de uso de memoria

A partir del archivo `tdse-tf_2026-2doC_1-01.elf` de la versión definitiva (compilación *Debug*), se obtuvieron con `arm-none-eabi-size` los siguientes tamaños:
- `.text` (código y constantes): 45 768 bytes
- `.data` (variables inicializadas): 260 bytes
- `.bss` (variables sin inicializar, incluye *heap* y *stack*): 3 852 bytes

Con 128 KB de FLASH y 20 KB de RAM en el STM32F103RB, el uso de memoria es:
- *Memoria FLASH:* `.text` + `.data` = 46 028 bytes de 131 072. *Ocupación: 35,1 %*
- *Memoria RAM:* `.data` + `.bss` = 4 112 bytes de 20 480. *Ocupación: 20,1 %*

Ambas memorias cuentan con amplio margen, lo que permite agregar funcionalidades en versiones futuras, como un registro histórico de mediciones.



### 4.6 Medición y análisis de WCET por tarea

El tiempo de ejecución de cada tarea se mide con el contador de ciclos DWT, registrado en el arreglo `task_dta_list` (Código 3.1). Las mediciones se tomaron en *Live Expressions*, con el *logger* deshabilitado, después de recorrer todos los escenarios: reposo, calefacción, edición y guardado en SET_UP (con escritura en EEPROM), alarma por temperatura y por tapa abierta, y recepción de comandos Bluetooth.

La primera medición, con la versión original del firmware, se resume en la Tabla 4.4 y la Figura 4.2. Cada posición del arreglo corresponde a una tarea, en el orden de la Tabla 3.4.



| **Tarea** | **Período [µs]** | **BCET [µs]** | **WCET [µs]** |
| :--- | ---: | ---: | ---: |
| `task_button` | 1000 | 12 | 24 |
| `task_sensor` | 1000 | 1 | 121 |
| `task_actuator` | 1000 | 11 | 24 |
| `task_display` | 1000 | 2 | 483 |
| `task_signaling` | 1000 | 3 | 15 |
| `task_ui` | 1000 | 3 | 16 |
| `task_bluetooth` | 1000 | 5 | 389 |
| `task_system` | 1000 | 3 | 107 |
| **Total** | | **40** | **1179** |

<p align="center"><em>Tabla 4.4: WCET por tarea, primera versión del firmware.</em></p>

<div align="center">
  <img src="img/wcet_version_inicial.png" alt="task_dta_list en Live Expressions, primera versión" width="55%">
  <p align="center"><em>Figura 4.2: Valores de task_dta_list en Live Expressions con la primera versión del firmware (unas 970 000 ejecuciones por tarea).</em></p>
</div>

La suma de los WCET superaba el período de 1000 µs. La tarea más pesada era `task_display`: escribía un carácter completo por *tick*, lo que en modo de 4 bits son cuatro bytes hacia el PCF8574 en una sola transacción I2C. A 100 kHz, con la dirección, son 45 bits, unos 450 µs, más el tiempo de la biblioteca HAL. Como el PCF8574 está especificado hasta 100 kHz, en lugar de aumentar la frecuencia del bus se dividió la escritura: cada carácter se envía en cuatro *ticks*, con un solo byte por transacción (unos 200 µs). El HD44780 toma cada nibble en el flanco descendente de EN, por lo que puede recibir el pulso repartido en dos *ticks*. Además, el armado de las pantallas dejó de usar `snprintf`, que es lento en el Cortex-M3, para que el *tick* en que se arma la pantalla no pase a ser el nuevo peor caso. La Tabla 4.5 y la Figura 4.3 muestran la medición con la versión final.

| **Tarea** | **Período [µs]** | **BCET [µs]** | **WCET [µs]** |
| :--- | ---: | ---: | ---: |
| `task_button` | 1000 | 12 | 24 |
| `task_sensor` | 1000 | 1 | 117 |
| `task_actuator` | 1000 | 11 | 24 |
| `task_display` | 1000 | 2 | 209 |
| `task_signaling` | 1000 | 3 | 15 |
| `task_ui` | 1000 | 3 | 13 |
| `task_bluetooth` | 1000 | 5 | 383 |
| `task_system` | 1000 | 3 | 107 |
| **Total** | | **40** | **892** |

<p align="center"><em>Tabla 4.5: WCET por tarea, versión final del firmware.</em></p>

El mejor caso (BCET) es el de un *tick* en el que la tarea no tiene nada que hacer; el peor caso (WCET), el de un *tick* en el que hace su trabajo más largo.

*Observaciones:*
- `task_display` bajó de 483 µs a 209 µs con la escritura de un byte por *tick*. Redibujar la pantalla pasó de 34 ms a 136 ms, lo que no se nota porque el refresco es cada 500 ms.
- `task_bluetooth` (383 µs) es ahora la tarea más pesada. Su pico ocurre una vez por segundo, cuando arma la trama de telemetría con `snprintf` y la entrega al USART, que la transmite por interrupciones.
- `task_sensor` (117 µs) tiene su pico cada 10 ms, cuando convierte los dos canales del ADC por *polling*.
- `task_system` (107 µs) tiene su pico en los cambios de modo y al guardar la configuración en la EEPROM.
- El resto de las tareas no supera los 24 µs.

<div align="center">
  <img src="img/wcet_version_final.png" alt="task_dta_list en Live Expressions, versión final" width="55%">
  <p align="center"><em>Figura 4.3: Valores de task_dta_list en Live Expressions con la versión final del firmware. El índice 3 corresponde a task_display.</em></p>
</div>

### 4.7 Cálculo del factor de uso de CPU

El factor de uso de la CPU se calcula como:

$$U = \sum_{i=1}^{n} \frac{C_i}{T_i}$$

donde C_i es el WCET de la tarea i y T_i = 1000 µs su período. Como todas las tareas tienen el mismo período, U es la suma de los WCET dividida por 1000 µs.

Con la primera versión del firmware (Tabla 4.4):

$$U = \frac{1179}{1000} = 1{,}179 \;\Rightarrow\; 117{,}9\ \%$$

Con la versión final (Tabla 4.5):

$$U = \frac{24 + 117 + 24 + 209 + 15 + 13 + 383 + 107}{1000} = \frac{892}{1000} = 0{,}892$$

**Factor de uso calculado:** U = 89,2 %

Como U < 100 %, aun si el peor caso de las ocho tareas coincidiera en el mismo milisegundo, todas terminan dentro del *tick*, y se cumple el requisito 7.3. En el mejor caso, la suma es de solo 40 µs (U = 4 %), es decir, la CPU está libre la mayor parte del tiempo. El margen restante (unos 108 µs) podría ampliarse armando la trama de telemetría sin `snprintf`, que es el próximo punto de mejora.

### 4.8 Gestión de bajo consumo

El firmware prevé una estrategia de bajo consumo: al terminar cada vuelta del *super-loop*, el microcontrolador entra en modo *sleep* con `HAL_PWR_EnterSLEEPMode(0, PWR_SLEEPENTRY_WFI)`. Así permanece detenido hasta la siguiente interrupción del *SysTick* (cada 1 ms) o de recepción del USART1. Como las tareas ocupan una fracción pequeña de cada milisegundo, la CPU pasaría la mayor parte del tiempo detenida sin afectar el comportamiento.

En la versión final esa línea se encuentra comentada en `app.c`, y para comparar el consumo con y sin bajo consumo (sección 4.4) basta con habilitarla. En una versión orientada a producto correspondería, además, reducir la frecuencia de reloj y evaluar el modo *Stop* entre eventos.

### 4.9 Cumplimiento de requisitos

La Tabla 4.6 resume el cumplimiento de los requisitos de la Tabla 2.2.

| **ID** | **Requisito (resumen)** | **Hardware** | **Firmware** | **Estado** |
| :---: | :--- | :---: | :---: | :---: |
| 1.1 | Temperatura con LM35 | 🟢 | 🟢 | ✅ |
| 1.2 | Luz con LDR, lectura invertida | 🟢 | 🟢 | ✅ |
| 1.3 | Muestreo cada 10 ms, promedio de 10 | N/A | 🟢 | ✅ |
| 1.4 | DIP switch y presets de prueba | 🟢 | N/A | ✅ |
| 2.1 | Calefactor ON/OFF con histéresis | 🟡 | 🟢 | 🟡 |
| 2.2 | LED RGB según el modo | 🟢 | 🟢 | ✅ |
| 2.3 | *Buzzer* pulsante y silenciable | 🟢 | 🟢 | ✅ |
| 2.4 | LED de funcionamiento | 🟢 | 🟢 | ✅ |
| 3.1 | LCD 16×2 por I2C | 🟢 | 🟢 | ✅ |
| 3.2 | Teclado con antirrebote no bloqueante | 🟢 | 🟢 | ✅ |
| 3.3 | Edición de T_set y T_max | N/A | 🟢 | ✅ |
| 3.4 | *Timeout* de SET_UP | N/A | 🟢 | ✅ |
| 4.1 | Máquinas de estado | N/A | 🟢 | ✅ |
| 4.2 | Alarma por temperatura o luz | N/A | 🟢 | ✅ |
| 4.3 | Salida automática de ALARMA | N/A | 🟢 | ✅ |
| 4.4 | SET_UP desde ALARMA | N/A | 🟢 | ✅ |
| 5.1 | USART1 con HM-10 | 🟢 | 🟢 | ✅ |
| 5.2 | Telemetría cada 1000 ms | N/A | 🟢 | ✅ |
| 5.3 | Comandos con validación y ACK/NACK | N/A | 🟢 | ✅ |
| 5.4 | Alerta por Bluetooth | N/A | 🟢 | ✅ |
| 6.1 | EEPROM AT24C256 por I2C | 🟢 | 🟢 | ✅ |
| 6.2 | Validación al inicio | N/A | 🟢 | ✅ |
| 6.3 | Valores por defecto | N/A | 🟢 | ✅ |
| 7.1 | Ejecutivo cíclico con colas de eventos | N/A | 🟢 | ✅ |
| 7.2 | Sin demoras bloqueantes | N/A | 🟢 | ✅ |
| 7.3 | Vuelta del *super-loop* menor a 1 ms | N/A | 🟢 | ✅ |
| 8.1 | Placa de expansión con todos los módulos | 🟡 | N/A | 🟡 |

<p align="center"><em>Tabla 4.6: Cumplimiento de requisitos.</em></p>

Leyenda: 🟢 implementado · 🟡 parcialmente cumplido o pendiente de verificación · 🔴 no implementado · ✅ cumplido

Observaciones:
- **Requisito 2.1:** el control funciona sobre la salida PB0, pero se ensayó con un LED en lugar del relé y la resistencia calefactora.
- **Requisito 7.2:** la única demora bloqueante está en la inicialización del LCD, antes del ciclo principal.
- **Requisito 7.3:** con la versión final, la suma de los WCET es de 892 µs (U = 89,2 %, sección 4.7). En la primera versión daba 1179 µs; se cumplió dividiendo la escritura del LCD en un byte por *tick*.
- **Requisito 8.1:** la placa está diseñada y lista para fabricar; actualizar su estado una vez armada.

---

## Capítulo 5: Conclusiones

El trabajo permitió implementar una estación de control ambiental completa sobre la NUCLEO-F103RB, que mide temperatura y luz, controla un calefactor con histéresis y detecta tanto la sobretemperatura como la apertura de la tapa, saliendo sola de la alarma cuando las condiciones se normalizan. La operación es posible desde el teclado y el LCD o desde un teléfono, mediante una aplicación web por Bluetooth, y los parámetros se conservan en una EEPROM externa.

El firmware se construyó a partir de *statecharts*, como un ejecutivo cíclico con tareas independientes que se comunican por colas de eventos y con medición de los tiempos de ejecución de cada una, lo que facilitó agregar funcionalidades durante el desarrollo (como la temperatura máxima configurable y el comando `SET_TMAX`) sin romper el resto del sistema. El diseño de una placa de expansión de simple faz, adaptada a las reglas de un fabricante sin agujeros metalizados, permitió además integrar todos los módulos sobre la NUCLEO.

El desarrollo permitió consolidar conocimientos sobre ADC, I2C (LCD y EEPROM), UART (Bluetooth), antirrebote por software, máquinas de estado no bloqueantes y diseño de circuitos impresos.

Como próximos pasos se proponen:
- reemplazar el control ON/OFF por un control proporcional o PID;
- usar el ADC con DMA en lugar de *polling*;
- habilitar el modo de bajo consumo y el pin STATE del HM-10;
- incorporar la etapa de potencia real con su aislación;
- agregar un registro histórico de mediciones en la EEPROM.

---

## Capítulo 6: Uso de herramientas de inteligencia artificial

Durante el desarrollo se utilizó Claude como herramienta de consulta técnica, codificación y redacción. Su uso se concentró en las siguientes áreas:

- **Firmware:** ayuda con la escritura del código en C a partir de los *statecharts* del repositorio, con la estructura modular de tareas del proyecto de ejemplo de la materia, y unificación de nombres de eventos, estados y variables entre las máquinas de estado.
- **Resolución de problemas:** durante las pruebas sobre la placa se diagnosticaron y corrigieron, entre otros, los límites de edición de T_set, la entrada a SET_UP desde ALARMA, la aceptación de comandos Bluetooth en ALARMA y errores de compilación del proyecto.
- **Aplicación web:** desarrollo de la página de control por Web Bluetooth y del comando `SET_TMAX`.
- **Hardware:** armado de las planillas de pines y materiales, y diseño del esquema eléctrico y de la placa de simple faz en KiCad, incluyendo la verificación de reglas de diseño.
- **Redacción y documentación:** asistencia en la redacción corrección ortográfica y estructuración en Markdown de esta memoria técnica así como en el armado de las tablas de requisitos, casos de uso y ensayos.


Todas las propuestas fueron revisadas por el equipo y validadas sobre el hardware real antes de incorporarlas al proyecto. Los resultados de los ensayos informados en el capítulo 4 corresponden a pruebas realizadas por el equipo.

---

## Capítulo 7: Bibliografía y referencias

[1] STMicroelectronics. *STM32 Nucleo-64 Boards (MB1136) — User Manual*. [En línea]. Disponible en: https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf

[2] STMicroelectronics. *Reference Manual STM32F103xB*. [En línea]. Disponible en: https://www.st.com/resource/en/reference_manual/cd00171190.pdf

[3] Texas Instruments. *LM35 Precision Centigrade Temperature Sensors*. [En línea]. Disponible en: https://www.ti.com/lit/ds/symlink/lm35.pdf

[4] O. Ridao, G. Taffernaberry, G. Stark y M. Crocce, *A Beginner's Guide to Designing Embedded System Applications on Arm Cortex-M Microcontrollers*. ARM Education Media, 2022.

[5] Microchip Technology. *AT24C256C I2C-Compatible (Two-Wire) Serial EEPROM 256-Kbit*. [En línea]. Disponible en: https://www.microchip.com/en-us/product/AT24C256C

[6] Jinan Huamao Technology. *HM-10 Bluetooth 4.0 BLE Module*. [En línea]. Disponible en: http://www.jnhuamao.cn

[7] Hitachi. *HD44780U (LCD-II) Dot Matrix Liquid Crystal Display Controller/Driver*. [En línea]. Disponible en: https://www.sparkfun.com/datasheets/LCD/HD44780.pdf

[8] Texas Instruments. *PCF8574 Remote 8-Bit I/O Expander for I2C Bus*. [En línea]. Disponible en: https://www.ti.com/lit/ds/symlink/pcf8574.pdf
