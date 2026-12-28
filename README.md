# Microcontroller Holiday Projects

[🇺🇸 English](#-english) | [🇧🇷 Português](#-português) | [🇪🇸 Español](#-español)

A collection of small microcontroller-based hobby electronics projects built for holidays and seasonal events. Any MCU with enough GPIOs and an ADC can run them — an Arduino Nano/UNO is only used as the simplest, cheapest, 5 V-native reference platform in the examples.

---

## 🇺🇸 English

### Projects

| Holiday | Year | Project | Reference hardware | Status |
|---------|------|---------|--------------------|--------|
| 🎄 Christmas | 2026 | [Christmas 2026](./christmas/2026/) | Any 5 V MCU (ref.: Arduino UNO/Nano), LCD 16x2, passive buzzer, LDR, 5 LEDs | ✅ Tested on real hardware |

### Repository layout

```text
<holiday>/
└── <year>/
    ├── README.md      # Project description (EN / PT / ES)
    ├── code/          # Firmware — Arduino IDE layout (<sketch>/<sketch>.ino)
    ├── doc/           # BOM, schematic, datasheets
    └── assets/        # ThinkCAD screenshots and diagrams
```

Each project folder contains its own trilingual `README.md` with an MCU-agnostic overview, configuration notes, pinout by peripheral type, hardware notes, and images. The `code/` folder follows the Arduino IDE convention (`code/<sketch_name>/<sketch_name>.ino`) so the sketch can be opened with a double-click.

### Design philosophy

- **MCU-agnostic**: projects are described by peripherals (digital out, PWM, ADC) rather than by Arduino pin numbers. The `.ino` files are a reference implementation for the Arduino IDE; porting to ESP32, Raspberry Pi Pico, STM32, ATtiny, PIC, etc. only requires remapping pins and adapting voltage levels.
- **5 V reference**: classic 16x2 LCDs and 5 V buzzers are the default. On 3.3 V MCUs, use 3.3 V-compatible modules or add a level shifter.
- **Bench-tested**: every project is verified on real hardware before being documented. Simulator warnings (e.g. ThinkCAD reporting that an LCD will burn due to a simplified backlight model) are noted when they occur.
- **Compile-time configuration**: language and timezone are `#define`d at the top of each sketch — zero runtime cost, no EEPROM, no external dependencies.

### License

This repository is licensed under the **GNU General Public License v3.0 only** — not "or any later version". See [LICENSE](./LICENSE) for the full text.

---

## 🇧🇷 Português

### Projetos

| Data | Ano | Projeto | Hardware de referência | Status |
|------|-----|---------|------------------------|--------|
| 🎄 Natal | 2026 | [Christmas 2026](./christmas/2026/) | Qualquer MCU 5 V (ref.: Arduino UNO/Nano), LCD 16x2, buzzer passivo, LDR, 5 LEDs | ✅ Testado em bancada |

### Estrutura do repositório

```text
<feriado>/
└── <ano>/
    ├── README.md      # Descrição do projeto (EN / PT / ES)
    ├── code/          # Firmware — layout da Arduino IDE (<sketch>/<sketch>.ino)
    ├── doc/           # BOM, esquemático, datasheets
    └── assets/        # Imagens e diagramas do ThinkCAD
```

Cada pasta de projeto contém seu próprio `README.md` trilíngue com visão geral independente de MCU, notas de configuração, pinagem por tipo de periférico, notas de hardware e imagens. A pasta `code/` segue a convenção da Arduino IDE (`code/<nome_do_sketch>/<nome_do_sketch>.ino`) para o sketch abrir com dois cliques.

### Filosofia de design

- **Agnóstico a MCU**: os projetos são descritos por periféricos (saída digital, PWM, ADC) em vez de por pinos do Arduino. Os arquivos `.ino` são uma implementação de referência para a Arduino IDE; portar para ESP32, Raspberry Pi Pico, STM32, ATtiny, PIC, etc. exige apenas remapear pinos e ajustar níveis de tensão.
- **Referência em 5 V**: LCDs 16x2 clássicos e buzzers 5 V são o padrão. Em MCUs 3,3 V, use módulos compatíveis com 3,3 V ou adicione um level shifter.
- **Testado em bancada**: todo projeto é verificado em hardware real antes de ser documentado. Avisos de simulador (ex.: o ThinkCAD acusar que o LCD vai queimar por causa do modelo simplificado de backlight) são registrados quando ocorrem.
- **Configuração em tempo de compilação**: idioma e fuso horário são `#define`ados no topo de cada sketch — custo zero em runtime, sem EEPROM, sem dependências externas.

### Licença

Este repositório está licenciado sob a **GNU General Public License v3.0 apenas** — não "ou qualquer versão posterior". Consulte [LICENSE](./LICENSE) para o texto completo.

---

## 🇪🇸 Español

### Proyectos

| Festividad | Año | Proyecto | Hardware de referencia | Estado |
|------------|-----|----------|------------------------|--------|
| 🎄 Navidad | 2026 | [Christmas 2026](./christmas/2026/) | Cualquier MCU 5 V (ref.: Arduino UNO/Nano), LCD 16x2, buzzer pasivo, LDR, 5 LEDs | ✅ Probado en banco real |

### Estructura del repositorio

```text
<festividad>/
└── <año>/
    ├── README.md      # Descripción del proyecto (EN / PT / ES)
    ├── code/          # Firmware — layout del Arduino IDE (<sketch>/<sketch>.ino)
    ├── doc/           # BOM, esquemático, datasheets
    └── assets/        # Capturas y diagramas de ThinkCAD
```

Cada carpeta de proyecto incluye su propio `README.md` trilingüe con descripción general independiente del MCU, notas de configuración, pinout por tipo de periférico, notas de hardware e imágenes. La carpeta `code/` sigue la convención del Arduino IDE (`code/<nombre_del_sketch>/<nombre_del_sketch>.ino`) para abrir el sketch con doble clic.

### Filosofía de diseño

- **Agnóstico al MCU**: los proyectos se describen por periféricos (salida digital, PWM, ADC) en lugar de por pines de Arduino. Los archivos `.ino` son una implementación de referencia para el Arduino IDE; portar a ESP32, Raspberry Pi Pico, STM32, ATtiny, PIC, etc. solo requiere remapear pines y adaptar niveles de tensión.
- **Referencia en 5 V**: las LCD 16x2 clásicas y los buzzers de 5 V son el estándar. En MCUs de 3,3 V, use módulos compatibles con 3,3 V o agregue un level shifter.
- **Probado en banco**: cada proyecto se verifica en hardware real antes de documentarse. Las advertencias del simulador (p. ej. ThinkCAD indicando que la LCD se quemará por su modelo simplificado de backlight) se registran cuando ocurren.
- **Configuración en tiempo de compilación**: el idioma y la zona horaria se `#define`an al principio de cada sketch — coste cero en runtime, sin EEPROM, sin dependencias externas.

### Licencia

Este repositorio está licenciado bajo la **GNU General Public License v3.0 únicamente** — no "o cualquier versión posterior". Consulte [LICENSE](./LICENSE) para el texto completo.
