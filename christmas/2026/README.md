# 🎄 Christmas 2026 Project

[🇺🇸 English](#-english) | [🇧🇷 Português](#-português) | [🇪🇸 Español](#-español)

---

## 🇺🇸 English

### Overview

Holiday display and sound project built on any microcontroller with enough GPIOs and an ADC. The reference implementation targets an **Arduino Nano/UNO** because it is 5 V-native, cheap, USB-powered, and works out of the box with a classic 16x2 LCD — but the same logic runs on ESP32, Raspberry Pi Pico, STM32, ATtiny, PIC, etc. with pin and voltage adaptations.

### Concept (MCU-agnostic)

- **Display**: 16x2 HD44780-compatible LCD, 4-bit parallel mode (6 GPIOs: RS, ENA, DB4–DB7)
- **Audio**: passive buzzer driven by PWM/timer
- **Light sensing**: LDR + 10 kΩ resistor voltage divider → ADC channel
- **Indicators**: 5 diffused 5 mm LEDs (2 green, 2 red, 1 yellow) → 5 GPIOs via 220 Ω
- **Contrast**: 10 kΩ linear potentiometer on LCD V0

Any MCU with ≥11 GPIOs and ≥1 ADC channel can run this project.

### Files

- [`code/christmas_2026/christmas_2026.ino`](./code/christmas_2026/christmas_2026.ino) — Arduino reference implementation
- [`doc/eng-bom.csv`](./doc/eng-bom.csv) — Bill of Materials
- [`doc/schematic.pdf`](./doc/schematic.pdf) — exported sheet/diagram
- [`assets/`](./assets/) — ThinkCAD screenshots (with and without callouts)

### Reference pinout (Arduino UNO / Nano)

> Pin numbers follow the Arduino reference implementation. For other MCUs, remap freely — only the peripheral types matter.

| Function | Arduino pin | Peripheral type |
|----------|-------------|-----------------|
| LCD RS | D12 | Digital out |
| LCD ENA | D11 | Digital out |
| LCD DB4–DB7 | D10, D9, D8, D13 | Digital out (4-bit) |
| Passive buzzer | D7 | PWM / timer |
| LDR divider | A0 | ADC |
| LEDs D1–D5 | D2–D6 | Digital out via 220 Ω |

### Hardware notes

- Classic 16x2 LCDs are **5 V**. On 3.3 V MCUs (ESP32, Pico, STM32) use a 3.3 V-compatible LCD or add a level shifter on the data/control lines.
- Real LCD modules usually include an internal backlight resistor. Still, a 220 Ω series resistor on `LED+` is recommended as best practice.
- ThinkCAD may warn that the LCD will burn because its virtual backlight model ignores the module's internal resistor. The physical circuit ran for hours on the bench without issues.

### Gallery

![Full assembly](./assets/all.png)
![Arduino connections](./assets/arduino-caption.png)
![Main protoboard](./assets/main-protoboard-caption.png)
![LCD, buzzer and LDR](./assets/lcd-buzzer-ldr-caption.png)

---

## 🇧🇷 Português

### Visão geral

Projeto natalino de exibição e som construído sobre qualquer microcontrolador com GPIOs suficientes e um ADC. A implementação de referência usa **Arduino Nano/UNO** por ser nativo em 5 V, barato, alimentado por USB e funcionar de imediato com um LCD 16x2 clássico — mas a mesma lógica roda em ESP32, Raspberry Pi Pico, STM32, ATtiny, PIC, etc. com adaptações de pinos e tensão.

### Conceito (agnóstico a MCU)

- **Display**: LCD 16x2 compatível com HD44780, modo paralelo 4 bits (6 GPIOs: RS, ENA, DB4–DB7)
- **Áudio**: buzzer passivo acionado por PWM/timer
- **Sensor de luz**: LDR + resistor de 10 kΩ (divisor de tensão) → canal ADC
- **Indicadores**: 5 LEDs difusos 5 mm (2 verdes, 2 vermelhos, 1 amarelo) → 5 GPIOs via 220 Ω
- **Contraste**: potenciômetro linear de 10 kΩ no V0 do LCD

Qualquer MCU com ≥11 GPIOs e ≥1 canal ADC executa este projeto.

### Arquivos

- [`code/christmas_2026/christmas_2026.ino`](./code/christmas_2026/christmas_2026.ino) — implementação de referência para Arduino
- [`doc/pt-bom.csv`](./doc/pt-bom.csv) — lista de materiais
- [`doc/schematic.pdf`](./doc/schematic.pdf) — folha/diagrama exportado
- [`assets/`](./assets/) — imagens do ThinkCAD (com e sem legendas)

### Pinagem de referência (Arduino UNO / Nano)

> Os números de pino seguem a implementação de referência em Arduino. Para outras MCUs, remapeie livremente — só o tipo de periférico importa.

| Função | Pino Arduino | Tipo de periférico |
|--------|--------------|--------------------|
| LCD RS | D12 | Saída digital |
| LCD ENA | D11 | Saída digital |
| LCD DB4–DB7 | D10, D9, D8, D13 | Saída digital (4 bits) |
| Buzzer passivo | D7 | PWM / timer |
| Divisor do LDR | A0 | ADC |
| LEDs D1–D5 | D2–D6 | Saída digital via 220 Ω |

### Notas de hardware

- LCDs 16x2 clássicos são **5 V**. Em MCUs 3,3 V (ESP32, Pico, STM32), use LCD compatível com 3,3 V ou adicione um level shifter nas linhas de dados/controle.
- Módulos LCD reais normalmente já têm resistor interno no backlight. Ainda assim, recomenda-se resistor de 220 Ω em série no `LED+` por segurança.
- O ThinkCAD pode acusar que o LCD vai queimar porque o modelo virtual ignora o resistor interno do módulo. Na bancada física o circuito funcionou por horas sem problemas.

### Galeria

![Montagem completa](./assets/all.png)
![Ligações do Arduino](./assets/arduino-caption.png)
![Protoboard principal](./assets/main-protoboard-caption.png)
![LCD, buzzer e LDR](./assets/lcd-buzzer-ldr-caption.png)

---

## 🇪🇸 Español

### Descripción general

Proyecto navideño de visualización y sonido construido sobre cualquier microcontrolador con suficientes GPIOs y un ADC. La implementación de referencia usa **Arduino Nano/UNO** por ser nativo en 5 V, económico, alimentado por USB y funcionar de inmediato con una LCD 16x2 clásica — pero la misma lógica corre en ESP32, Raspberry Pi Pico, STM32, ATtiny, PIC, etc. con adaptaciones de pines y tensión.

### Concepto (agnóstico al MCU)

- **Display**: LCD 16x2 compatible con HD44780, modo paralelo de 4 bits (6 GPIOs: RS, ENA, DB4–DB7)
- **Audio**: buzzer pasivo controlado por PWM/temporizador
- **Sensor de luz**: LDR + resistencia de 10 kΩ (divisor de tensión) → canal ADC
- **Indicadores**: 5 LEDs difusos de 5 mm (2 verdes, 2 rojos, 1 amarillo) → 5 GPIOs vía 220 Ω
- **Contraste**: potenciómetro lineal de 10 kΩ en V0 de la LCD

Cualquier MCU con ≥11 GPIOs y ≥1 canal ADC puede ejecutar este proyecto.

### Archivos

- [`code/christmas_2026/christmas_2026.ino`](./code/christmas_2026/christmas_2026.ino) — implementación de referencia para Arduino
- [`doc/es-bom.csv`](./doc/es-bom.csv) — lista de materiales
- [`doc/schematic.pdf`](./doc/schematic.pdf) — hoja/diagrama exportado
- [`assets/`](./assets/) — capturas de ThinkCAD (con y sin leyendas)

### Pinout de referencia (Arduino UNO / Nano)

> Los números de pin siguen la implementación de referencia en Arduino. Para otras MCUs, remapee libremente — solo importa el tipo de periférico.

| Función | Pin Arduino | Tipo de periférico |
|---------|-------------|--------------------|
| LCD RS | D12 | Salida digital |
| LCD ENA | D11 | Salida digital |
| LCD DB4–DB7 | D10, D9, D8, D13 | Salida digital (4 bits) |
| Buzzer pasivo | D7 | PWM / temporizador |
| Divisor del LDR | A0 | ADC |
| LEDs D1–D5 | D2–D6 | Salida digital vía 220 Ω |

### Notas de hardware

- Las LCD 16x2 clásicas son de **5 V**. En MCUs de 3,3 V (ESP32, Pico, STM32), use una LCD compatible con 3,3 V o agregue un level shifter en las líneas de datos/control.
- Los módulos LCD reales suelen incluir una resistencia interna en el backlight. Aun así, se recomienda una resistencia de 220 Ω en serie en `LED+` como buena práctica.
- ThinkCAD puede advertir que la LCD se quemará porque su modelo virtual ignora la resistencia interna del módulo. En banco real el circuito funcionó durante horas sin problemas.

### Galería

![Montaje completo](./assets/all.png)
![Conexiones del Arduino](./assets/arduino-caption.png)
![Protoboard principal](./assets/main-protoboard-caption.png)
![LCD, buzzer y LDR](./assets/lcd-buzzer-ldr-caption.png)
