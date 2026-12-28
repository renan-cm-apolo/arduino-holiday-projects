// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Renan CM
//
// This file is part of Microcontroller Holiday Projects.
// Licensed under the GNU General Public License v3.0 (only, not "or later").
// See the LICENSE file in the repository root for the full text.
// https://www.gnu.org/licenses/gpl-3.0.html

// ============================================================================
//  Christmas 2026 Project — countdown + LEDs + Christmas tree + 7 melodies
//  Autor: Renan CM | Última atualização / Last update: 24/12/2026
// ============================================================================
//
//  EN — Overview
//    Displays a countdown to midnight on 25/12/2026 (local timezone, see
//    TZ_OFFSET_MINUTES below) on a 16x2 LCD. In the last 30 s it plays
//    "O Christmas Tree", at 00:00 it shows "Merry Christmas" with a
//    "Ho ho ho" jingle and 15 s of LED animation, then loops through 7
//    Christmas songs on the passive buzzer. If no time sync is received
//    within 30 s of boot, it skips the countdown and jumps straight into
//    the song loop.
//
//  PT — Visão geral
//    Exibe uma contagem regressiva até a meia-noite de 25/12/2026 (fuso
//    local do usuário, ver TZ_OFFSET_MINUTES abaixo) em um LCD 16x2. Nos
//    últimos 30 s toca "O Christmas Tree", à 00:00 mostra "Feliz Natal"
//    com um jingle "Ho ho ho" e 15 s de animação nos LEDs, depois entra
//    em loop com 7 músicas natalinas no buzzer passivo. Se não receber
//    sincronização de hora em 30 s após o boot, pula a contagem e vai
//    direto para o loop de músicas.
//
//  ES — Descripción general
//    Muestra una cuenta regresiva hasta la medianoche del 25/12/2026
//    (zona local del usuario, ver TZ_OFFSET_MINUTES abajo) en una LCD
//    16x2. En los últimos 30 s toca "O Christmas Tree", a las 00:00
//    muestra "Feliz Navidad" con un jingle "Ho ho ho" y 15 s de animación
//    en los LEDs, luego repite 7 villancicos en el buzzer pasivo. Si no
//    recibe sincronización de hora en 30 s tras el arranque, salta la
//    cuenta y va directo al bucle de canciones.
//
// ============================================================================
//  LANGUAGE SELECTION / SELEÇÃO DE IDIOMA / SELECCIÓN DE IDIOMA
// ============================================================================
//  Set LANG below. All LCD strings are chosen at compile time — zero
//  runtime cost, and no flash wasted on the two unused languages.
//
//  Ajuste LANG abaixo. Todas as strings do LCD são escolhidas em tempo
//  de compilação — custo zero em runtime e nada de flash desperdiçado.
//
//  Ajuste LANG abajo. Todas las cadenas de la LCD se eligen en tiempo
//  de compilación — coste cero en runtime y cero flash desperdiciado.
//
//    1 = Português (PT)   [default / padrão / predeterminado]
//    2 = English   (ENG)
//    3 = Español   (ES)
//
//  Changing LANG does NOT affect behavior — only the text shown on the LCD.
//  Mudar LANG NÃO altera o comportamento — apenas o texto exibido no LCD.
//  Cambiar LANG NO altera el comportamiento — solo el texto de la LCD.
// ============================================================================
#define LANG 1

// ============================================================================
//  TIMEZONE / FUSO HORÁRIO / ZONA HORARIA
// ============================================================================
//  EN: Offset from UTC in MINUTES (positive = east of UTC, negative = west).
//      The countdown targets midnight of 25/12/2026 in the local timezone
//      defined here, regardless of where the board is physically located.
//      The Unix epoch sent over serial (T:<unix_epoch>) is always UTC, so
//      any standard tool (e.g. `date +%s`) sends the right value — only
//      this offset needs to match the user's timezone.
//
//      Common values:
//        BRT (Brazil, UTC-3):       -180   [default / padrão / predeterminado]
//        UTC (UTC+0):                  0
//        EST (US East, UTC-5):      -300
//        CST (US Central, UTC-6):   -360
//        PST (US West, UTC-8):      -480
//        CET (Central EU, UTC+1):    +60
//        IST (India, UTC+5:30):     +330
//        JST (Japan, UTC+9):        +540
//
//  PT: Deslocamento em relação ao UTC em MINUTOS (positivo = leste do UTC,
//      negativo = oeste). A contagem mira a meia-noite de 25/12/2026 no
//      fuso horário local definido aqui, independente de onde a placa
//      esteja fisicamente. O epoch Unix enviado via serial (T:<unix_epoch>)
//      é sempre UTC, então qualquer ferramenta padrão (ex.: `date +%s`)
//      envia o valor certo — só este offset precisa bater com o fuso do
//      usuário.
//
//      Valores comuns:
//        BRT (Brasil, UTC-3):       -180   [padrão]
//        UTC (UTC+0):                  0
//        EST (EUA Leste, UTC-5):    -300
//        CST (EUA Central, UTC-6):  -360
//        PST (EUA Oeste, UTC-8):    -480
//        CET (Europa Central, +1):   +60
//        IST (Índia, UTC+5:30):     +330
//        JST (Japão, UTC+9):        +540
//
//  ES: Desplazamiento respecto a UTC en MINUTOS (positivo = este de UTC,
//      negativo = oeste). La cuenta apunta a la medianoche del 25/12/2026
//      en la zona horaria local definida aquí, sin importar dónde esté la
//      placa. El epoch Unix enviado por serial (T:<unix_epoch>) siempre es
//      UTC, así que cualquier herramienta estándar (p. ej. `date +%s`) envía
//      el valor correcto — solo este offset debe coincidir con la zona del
//      usuario.
//
//      Valores comunes:
//        BRT (Brasil, UTC-3):       -180   [predeterminado]
//        UTC (UTC+0):                  0
//        EST (EE.UU. Este, UTC-5):  -300
//        CST (EE.UU. Central, UTC-6):-360
//        PST (EE.UU. Oeste, UTC-8): -480
//        CET (Europa Central, +1):   +60
//        IST (India, UTC+5:30):     +330
//        JST (Japón, UTC+9):        +540
// ============================================================================
#define TZ_OFFSET_MINUTES -180

// ============================================================================
//  LCD STRINGS PER LANGUAGE (reference — actual strings in #defines below)
// ============================================================================
//    EN : "Natal em: 0HH:MM  " | "   Faltam SSs   " | "FELIZ NATAL!    "
//         → "Xmas in: 0HH:MM   " | "   Left  SSs    " | "MERRY XMAS!     "
//    ES : "Natal em: 0HH:MM  " | "   Faltam SSs   " | "FELIZ NATAL!    "
//         → "Navidad: 0HH:MM   " | "  Faltan SSs    " | "FELIZ NAVIDAD!  "
//
//    PT : "Aguardando hora" | "SEM HORA PC     " | "Tocando agora   "
//    EN : "Waiting time   " | "NO PC TIME      " | "Now playing     "
//    ES : "Esperando hora " | "SIN HORA PC     " | "Reproduciendo   "
// ============================================================================

#if LANG == 1
  #define TXT_XMAS_IN_SHORT  "Natal em: 0%lu:%02lu  "
  #define TXT_XMAS_IN_LONG   "Natal em: %lu:%02lu   "
  #define TXT_XMAS_IN_DAYS   "Natal em: %lud %02luh "
  #define TXT_LEFT_SECS      "   Faltam %02lus   "
  #define TXT_MERRY_XMAS     "FELIZ NATAL!    "
  #define TXT_WAITING        "Aguardando hora"
  #define TXT_NO_PC_TIME     "SEM HORA PC     "
  #define TXT_PLAYING_NOW    "Tocando agora   "
  #define TXT_SERIAL_HINT    "Envie: T:<unix_epoch>"
#elif LANG == 2
  #define TXT_XMAS_IN_SHORT  "Xmas in: 0%lu:%02lu  "
  #define TXT_XMAS_IN_LONG   "Xmas in: %lu:%02lu   "
  #define TXT_XMAS_IN_DAYS   "Xmas in: %lud %02luh "
  #define TXT_LEFT_SECS      "   Left  %02lus    "
  #define TXT_MERRY_XMAS     "MERRY XMAS!     "
  #define TXT_WAITING        "Waiting time   "
  #define TXT_NO_PC_TIME     "NO PC TIME      "
  #define TXT_PLAYING_NOW    "Now playing     "
  #define TXT_SERIAL_HINT    "Send: T:<unix_epoch>"
#elif LANG == 3
  #define TXT_XMAS_IN_SHORT  "Navidad: 0%lu:%02lu  "
  #define TXT_XMAS_IN_LONG   "Navidad: %lu:%02lu   "
  #define TXT_XMAS_IN_DAYS   "Navidad: %lud %02luh "
  #define TXT_LEFT_SECS      "  Faltan %02lus    "
  #define TXT_MERRY_XMAS     "FELIZ NAVIDAD!  "
  #define TXT_WAITING        "Esperando hora "
  #define TXT_NO_PC_TIME     "SIN HORA PC     "
  #define TXT_PLAYING_NOW    "Reproduciendo   "
  #define TXT_SERIAL_HINT    "Enviar: T:<unix_epoch>"
#else
  #error "LANG must be 1 (PT), 2 (ENG) or 3 (ES)"
#endif

#include <LiquidCrystal.h>
#include <avr/pgmspace.h>

// LCD in 4-bit mode: RS=D8, E=D9, D4..D7 = D10..D13
LiquidCrystal lcd(8, 9, 10, 11, 12, 13);
const int buzzer = 7;

// ---------- LEDs ----------
//  EN: individual LED control; PWM only on D5 and D6.
//  PT: controle individual dos LEDs; PWM só em D5 e D6.
//  ES: control individual de los LEDs; PWM solo en D5 y D6.
const int ledPins[5] = {2, 3, 4, 5, 6};
const bool ledIsPwm[5] = {false, false, false, true, true};
uint8_t ledDuty[5] = {255, 255, 255, 255, 255};
const int photoPin = A1;
unsigned long lastPhotoUpdate = 0;

// ---------- Musical notes (frequency in Hz) ----------
//  EN: note name → frequency. A4 = 440 Hz reference.
//  PT: nome da nota → frequência. A4 = 440 Hz como referência.
//  ES: nombre de la nota → frecuencia. A4 = 440 Hz como referencia.
#define N_C4  262
#define N_CS4 277
#define N_D4  294
#define N_DS4 311
#define N_E4  330
#define N_F4  349
#define N_FS4 370
#define N_G4  392
#define N_GS4 415
#define N_A4  440
#define N_AS4 466
#define N_B4  494
#define N_C5  523
#define N_CS5 554
#define N_D5  587
#define N_DS5 622
#define N_E5  659
#define N_F5  698
#define N_FS5 740
#define N_G5  784
#define N_GS5 831
#define N_A5  880
#define N_AS5 932
#define N_B5  988
#define N_C6  1047
#define N_D6  1175
#define N_E6  1319
#define N_F6  1397

// ---------- Note struct ----------
//  EN: packed so each Note is 3 bytes (uint16 freq + uint8 duration).
//  PT: packed para que cada Note ocupe 3 bytes (uint16 freq + uint8 dur).
//  ES: empaquetado para que cada Note ocupe 3 bytes (uint16 freq + uint8 dur).
struct Note {
  uint16_t freq;
  uint8_t  dur;
} __attribute__((packed));

// ---------- Melodies ----------
//  EN: 7 Christmas songs, each stored in PROGMEM (flash, not RAM).
//      dur is a duration multiplier (1 = shortest, 8 = longest).
//  PT: 7 músicas natalinas, cada uma em PROGMEM (flash, não RAM).
//      dur é multiplicador de duração (1 = mais curta, 8 = mais longa).
//  ES: 7 villancicos, cada uno en PROGMEM (flash, no RAM).
//      dur es multiplicador de duración (1 = más corta, 8 = más larga).
const Note m1[] PROGMEM = {
  {N_B4,2},{N_B4,2},{N_B4,4},{N_B4,2},{N_B4,2},{N_B4,4},{N_B4,2},{N_D5,2},{N_G4,3},{N_A4,1},{N_B4,8},
  {N_C5,2},{N_C5,2},{N_C5,3},{N_C5,1},{N_C5,2},{N_B4,2},{N_B4,2},{N_B4,1},{N_B4,1},{N_B4,2},{N_A4,2},{N_A4,2},{N_B4,2},{N_A4,4},{N_D5,4},
  {N_B4,2},{N_B4,2},{N_B4,4},{N_B4,2},{N_B4,2},{N_B4,4},{N_B4,2},{N_D5,2},{N_G4,3},{N_A4,1},{N_B4,8},
  {N_C5,2},{N_C5,2},{N_C5,3},{N_C5,1},{N_C5,2},{N_B4,2},{N_B4,2},{N_B4,1},{N_B4,1},{N_B4,2},{N_A4,2},{N_A4,2},{N_B4,2},{N_A4,4},{N_D5,4},
  {N_B4,2},{N_B4,2},{N_B4,4},{N_B4,2},{N_B4,2},{N_B4,4},{N_B4,2},{N_D5,2},{N_G4,3},{N_A4,1},{N_B4,8},
  {N_C5,2},{N_C5,2},{N_C5,3},{N_C5,1},{N_C5,2},{N_B4,2},{N_B4,2},{N_B4,1},{N_B4,1},{N_B4,2},{N_A4,2},{N_A4,2},{N_B4,2},{N_A4,4},{N_D5,4},
  {N_B4,2},{N_B4,2},{N_B4,4},{N_B4,2},{N_B4,2},{N_B4,4},{N_B4,2},{N_D5,2},{N_G4,3},{N_A4,1},{N_B4,8},
  {N_C5,2},{N_C5,2},{N_C5,3},{N_C5,1},{N_C5,2},{N_B4,2},{N_B4,2},{N_B4,1},{N_B4,1},{N_B4,2},{N_A4,2},{N_A4,2},{N_B4,2},{N_A4,4},{N_D5,4}
};

const Note m2[] PROGMEM = {
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_D5,4},{N_D5,2},{N_B4,6},
  {N_C5,4},{N_C5,2},{N_G4,6},
  {N_A4,3},{N_A4,1},{N_C5,2},{N_B4,3},{N_A4,3},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_A4,3},{N_A4,1},{N_C5,2},{N_B4,3},{N_A4,3},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_D5,3},{N_D5,1},{N_F5,2},{N_D5,3},{N_B4,1},{N_C5,2},
  {N_E5,6},
  {N_C5,3},{N_G4,1},{N_E4,2},{N_G4,3},{N_F4,1},{N_D4,2},
  {N_C4,6},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_D5,4},{N_D5,2},{N_B4,6},
  {N_C5,4},{N_C5,2},{N_G4,6},
  {N_A4,3},{N_A4,1},{N_C5,2},{N_B4,3},{N_A4,3},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_A4,3},{N_A4,1},{N_C5,2},{N_B4,3},{N_A4,3},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_D5,3},{N_D5,1},{N_F5,2},{N_D5,3},{N_B4,1},{N_C5,2},
  {N_E5,6},
  {N_C5,3},{N_G4,1},{N_E4,2},{N_G4,3},{N_F4,1},{N_D4,2},
  {N_C4,6},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_D5,4},{N_D5,2},{N_B4,6},
  {N_C5,4},{N_C5,2},{N_G4,6},
  {N_A4,3},{N_A4,1},{N_C5,2},{N_B4,3},{N_A4,3},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_A4,3},{N_A4,1},{N_C5,2},{N_B4,3},{N_A4,3},
  {N_G4,3},{N_A4,1},{N_G4,2},{N_E4,6},
  {N_D5,3},{N_D5,1},{N_F5,2},{N_D5,3},{N_B4,1},{N_C5,2},
  {N_E5,6},
  {N_C5,3},{N_G4,1},{N_E4,2},{N_G4,3},{N_F4,1},{N_D4,2},
  {N_C4,6}
};

const Note m3[] PROGMEM = {
  {N_G4,2},{N_G4,2},{N_F4,2},{N_C4,2},{N_G4,2},{N_G4,2},{N_A4,2},{N_F4,2},
  {N_D4,2},{N_D4,2},{N_G4,2},{N_G4,2},{N_A4,2},{N_F4,2},{N_D4,2},{N_E4,2},{N_F4,2},{N_E4,2},{N_D4,4},
  {N_A4,2},{N_D4,2},{N_F4,2},{N_G4,2},{N_A4,2},{N_A4,2},{N_A4,2},{N_D4,2},{N_F4,2},{N_G4,4},
  {N_F4,2},{N_E4,2},{N_F4,2},{N_E4,2},{N_E4,2},{N_F4,2},{N_E4,2},{N_C4,4}
};

const Note m4[] PROGMEM = {
  {N_C5,2},
  {N_F5,2},{N_F5,1},{N_G5,1},{N_F5,1},{N_E5,1},
  {N_D5,2},{N_D5,2},{N_D5,2},
  {N_G5,2},{N_G5,1},{N_A5,1},{N_G5,1},{N_F5,1},
  {N_E5,2},{N_C5,2},{N_C5,2},
  {N_A5,2},{N_A5,1},{N_AS5,1},{N_A5,1},{N_G5,1},
  {N_F5,2},{N_D5,2},{N_C5,1},{N_C5,1},
  {N_D5,2},{N_G5,2},{N_E5,2},
  {N_F5,6},
  {N_C5,2},
  {N_F5,2},{N_F5,1},{N_F5,1},{N_E5,1},{N_E5,1},
  {N_F5,2},{N_E5,2},{N_D5,2},{N_C5,2},
  {N_G5,2},{N_A5,1},{N_G5,1},{N_G5,1},{N_F5,1},
  {N_C5,2},{N_C5,2},{N_C5,1},{N_D5,1},
  {N_G5,2},{N_E5,2},{N_F5,2},
  {N_F5,6}
};

const Note m5[] PROGMEM = {
  {N_G4,1},{N_C5,1},{N_B4,1},{N_C5,1},{N_A4,2},
  {N_A4,1},{N_D5,1},{N_C5,1},{N_A4,1},{N_G4,2},
  {N_G4,1},{N_C5,1},{N_B4,1},{N_C5,1},{N_A4,2},
  {N_F4,1},{N_A4,1},{N_A4,1},{N_G4,1},{N_G4,1},{N_A4,1},{N_G4,1},{N_F4,1},{N_F4,1},{N_E4,4},
  {N_E5,1},{N_E5,1},{N_E5,1},{N_E5,1},{N_D5,1},{N_C5,1},{N_C5,1},{N_A4,1},{N_A4,1},{N_C5,3},
  {N_D5,1},{N_D5,1},{N_D5,1},{N_D5,1},{N_C5,1},{N_A4,1},{N_A4,1},{N_G4,1},{N_FS4,1},{N_G4,3},
  {N_E5,1},{N_E5,1},{N_E5,1},{N_E5,1},{N_D5,1},{N_C5,1},{N_C5,1},{N_A4,1},{N_A4,1},{N_A4,3},
  {N_D5,2},{N_C5,2},{N_B4,1},{N_B4,1},{N_C5,2},{N_D5,2},{N_D5,1},{N_E5,1},{N_D5,1},{N_C5,3}
};

const Note m6[] PROGMEM = {
  {N_C4,2},{N_C4,2},{N_D4,2},{N_E4,2},{N_C4,2},
  {N_D4,2},{N_D4,2},{N_E4,2},{N_F4,2},{N_D4,2},
  {N_E4,2},{N_E4,2},{N_F4,2},{N_G4,2},{N_E4,2},
  {N_G4,2},{N_G4,2},{N_A4,2},{N_B4,2},{N_G4,2},
  {N_C5,2},{N_C5,2},{N_B4,2},{N_A4,2},{N_G4,2},
  {N_A4,2},{N_A4,2},{N_G4,2},{N_F4,2},{N_E4,2},
  {N_F4,2},{N_F4,2},{N_E4,2},{N_D4,2},{N_C4,2},
  {N_D4,2},{N_E4,2},{N_F4,2},{N_G4,2},{N_C4,4},
  {N_C4,2},{N_C4,2},{N_D4,2},{N_E4,2},{N_C4,2},
  {N_D4,2},{N_D4,2},{N_E4,2},{N_F4,2},{N_D4,2},
  {N_E4,2},{N_E4,2},{N_F4,2},{N_G4,2},{N_E4,2},
  {N_G4,2},{N_G4,2},{N_A4,2},{N_B4,2},{N_G4,2},
  {N_C5,2},{N_C5,2},{N_B4,2},{N_A4,2},{N_G4,2},
  {N_A4,2},{N_A4,2},{N_G4,2},{N_F4,2},{N_E4,2},
  {N_F4,2},{N_F4,2},{N_E4,2},{N_D4,2},{N_C4,2},
  {N_D4,2},{N_E4,2},{N_F4,2},{N_G4,2},{N_C4,4},
  {N_C4,2},{N_C4,2},{N_D4,2},{N_E4,2},{N_C4,2},
  {N_D4,2},{N_D4,2},{N_E4,2},{N_F4,2},{N_D4,2},
  {N_E4,2},{N_E4,2},{N_F4,2},{N_G4,2},{N_E4,2},
  {N_G4,2},{N_G4,2},{N_A4,2},{N_B4,2},{N_G4,2},
  {N_C5,2},{N_C5,2},{N_B4,2},{N_A4,2},{N_G4,2},
  {N_A4,2},{N_A4,2},{N_G4,2},{N_F4,2},{N_E4,2},
  {N_F4,2},{N_F4,2},{N_E4,2},{N_D4,2},{N_C4,2},
  {N_D4,2},{N_E4,2},{N_F4,2},{N_G4,2},{N_C4,4},
  {N_C4,2},{N_C4,2},{N_D4,2},{N_E4,2},{N_C4,2},
  {N_D4,2},{N_D4,2},{N_E4,2},{N_F4,2},{N_D4,2},
  {N_E4,2},{N_E4,2},{N_F4,2},{N_G4,2},{N_E4,2},
  {N_G4,2},{N_G4,2},{N_A4,2},{N_B4,2},{N_G4,2},
  {N_C5,2},{N_C5,2},{N_B4,2},{N_A4,2},{N_G4,2},
  {N_A4,2},{N_A4,2},{N_G4,2},{N_F4,2},{N_E4,2},
  {N_F4,2},{N_F4,2},{N_E4,2},{N_D4,2},{N_C4,2},
  {N_D4,2},{N_E4,2},{N_F4,2},{N_G4,2},{N_C4,4}
};

const Note m7[] PROGMEM = {
  {N_G4,3},{N_A4,1},{N_B4,2},{N_A4,3},{N_G4,1},{N_FS4,2},
  {N_G4,3},{N_A4,1},{N_B4,2},{N_A4,3},{N_G4,1},{N_FS4,2},
  {N_G4,3},{N_B4,1},{N_D5,2},{N_C5,3},{N_B4,1},{N_A4,2},
  {N_G4,3},{N_A4,1},{N_B4,2},{N_A4,3},{N_G4,1},{N_FS4,2},
  {N_G4,3},{N_A4,1},{N_B4,2},{N_A4,3},{N_G4,1},{N_FS4,2},
  {N_G4,3},{N_B4,1},{N_D5,2},{N_C5,3},{N_B4,1},{N_A4,2},
  {N_G4,3},{N_A4,1},{N_B4,2},{N_A4,3},{N_G4,1},{N_FS4,2},
  {N_G4,3},{N_A4,1},{N_B4,2},{N_A4,3},{N_G4,1},{N_FS4,2},
  {N_G4,3},{N_B4,1},{N_D5,2},{N_C5,3},{N_B4,1},{N_A4,2},
  {N_G4,6}
};

// ---------- O Christmas Tree (for the -30 s window) ----------
//  EN: Key of G major. F#4 fixed (G major has F#, not F natural).
//      63 notes, 115 BPM, ~27 s.
//  PT: Tom de Sol maior. F#4 corrigido (Sol maior tem F#, não F natural).
//      63 notas, 115 BPM, ~27 s.
//  ES: Tonalidad de Sol mayor. F#4 corregido (Sol mayor tiene F#, no Fa
//      natural). 63 notas, 115 BPM, ~27 s.
//
//  EN: Note encoding: positive = normal note, negative = dotted (1.5x).
//  PT: Codificação: positivo = nota normal, negativo = pontuada (1,5x).
//  ES: Codificación: positivo = nota normal, negativo = punteada (1,5x).
const int16_t oChristmasTree[] PROGMEM = {
  N_D4,4,  N_G4,-8, N_G4,16, N_G4,4,  N_A4,4,  N_B4,-8, N_B4,16, N_B4,-4, N_B4,8,
  N_A4,8,  N_B4,8,  N_C5,4,  N_FS4,4, N_A4,4,  N_G4,4,  N_D4,2,  0,16,

  N_G4,-8, N_G4,16, N_G4,4,  N_A4,4,  N_B4,-8, N_B4,16, N_B4,-4, N_B4,8,
  N_A4,8,  N_B4,8,  N_C5,4,  N_FS4,4, N_A4,4,  N_G4,-4, 0,4,     N_D5,8,

  N_D5,8,  N_D5,8,  N_B4,8,  N_E5,-4, N_D5,8,  N_D5,8,  N_C5,8,  N_C5,-4,
  N_C5,8,  N_C5,8,  N_A4,8,  N_D5,-4, N_C5,8,  N_C5,8,  N_B4,8,  N_B4,4,  N_D4,4,

  N_G4,-8, N_G4,16, N_G4,4,  N_A4,4,  N_B4,-8, N_B4,16, N_B4,-4, N_B4,8,
  N_A4,8,  N_B4,8,  N_C5,4,  N_FS4,4, N_A4,4,  N_G4,2
};

// ---------- Song lookup tables ----------
//  EN: pointers + lengths + tempo (ms per whole note) + display names.
//  PT: ponteiros + tamanhos + tempo (ms por semibreve) + nomes de exibição.
//  ES: punteros + tamaños + tempo (ms por redonda) + nombres de pantalla.
//  Note: songNames holds PT names — the LCD title is displayed in PT
//        regardless of LANG, since these are proper song titles.
//        songNames guarda os nomes em PT — o título no LCD é exibido em
//        PT independentemente de LANG (são nomes próprios de músicas).
//        songNames guarda los nombres en PT — el título en la LCD se
//        muestra en PT sin importar LANG (son nombres propios).
const Note* const songPtrs[] PROGMEM = { m1, m2, m3, m4, m5, m6, m7 };
const uint8_t songLens[] PROGMEM = {
  sizeof(m1)/sizeof(Note), sizeof(m2)/sizeof(Note), sizeof(m3)/sizeof(Note),
  sizeof(m4)/sizeof(Note), sizeof(m5)/sizeof(Note), sizeof(m6)/sizeof(Note),
  sizeof(m7)/sizeof(Note)
};
const uint16_t songTempos[] PROGMEM = { 139, 400, 300, 260, 280, 280, 320 };
const char songNames[7][17] PROGMEM = {
  "Bate o Sino", "Noite Feliz", "Last Christmas", "We Wish You",
  "Feliz Navidad", "O Velhinho", "Pastorale"
};

// ---------- LEDs ----------
//  EN: setLed(i, on) respects PWM vs digital per pin (see ledIsPwm).
//  PT: setLed(i, on) respeita PWM vs digital por pino (ver ledIsPwm).
//  ES: setLed(i, on) respeta PWM vs digital por pin (ver ledIsPwm).
void setLed(int i, bool on) {
  if (ledIsPwm[i]) analogWrite(ledPins[i], on ? ledDuty[i] : 0);
  else             digitalWrite(ledPins[i], on ? HIGH : LOW);
}
//  EN: ledChase(which, true) lights only LED `which` (0..4); passing
//      `on=false` turns all LEDs off.
//  PT: ledChase(which, true) acende só o LED `which` (0..4); com
//      `on=false` apaga todos.
//  ES: ledChase(which, true) enciende solo el LED `which` (0..4); con
//      `on=false` apaga todos.
void ledChase(int which, bool on) {
  for (int i = 0; i < 5; i++) setLed(i, on && (i == which));
}
void allLedsOff() {
  for (int i = 0; i < 5; i++) setLed(i, false);
}
//  EN: readPhoto() samples the LDR and scales all LEDs' brightness via
//      map(v, 0, 1023, 100, 255) — brighter ambient → stronger LEDs.
//  PT: readPhoto() lê o LDR e escala o brilho de todos os LEDs via
//      map(v, 0, 1023, 100, 255) — mais luz ambiente → LEDs mais fortes.
//  ES: readPhoto() lee el LDR y escala el brillo de todos los LEDs via
//      map(v, 0, 1023, 100, 255) — más luz ambiente → LEDs más intensos.
void readPhoto() {
  int v = analogRead(photoPin);
  int duty = map(v, 0, 1023, 100, 255);
  for (int i = 0; i < 5; i++) ledDuty[i] = duty;
}

// ---------- Timekeeping ----------
//  EN: syncedEpoch is the Unix timestamp sent over serial; syncedMillis
//      is millis() at the moment of sync. getCurrentEpoch() extrapolates.
//      targetEpoch is the instant of local midnight 25/12/2026, computed
//      from the UTC base + TZ_OFFSET_MINUTES (see top of file).
//  PT: syncedEpoch é o timestamp Unix recebido via serial; syncedMillis
//      é o millis() no momento da sincronização. getCurrentEpoch()
//      extrapola. targetEpoch é o instante da meia-noite local de
//      25/12/2026, calculado a partir da base UTC + TZ_OFFSET_MINUTES
//      (ver topo do arquivo).
//  ES: syncedEpoch es el timestamp Unix recibido por serial; syncedMillis
//      es el millis() en el momento de la sincronización. getCurrentEpoch()
//      extrapola. targetEpoch es el instante de la medianoche local del
//      25/12/2026, calculado desde la base UTC + TZ_OFFSET_MINUTES
//      (ver arriba del archivo).
unsigned long bootMillis;
uint32_t syncedEpoch = 0;
unsigned long syncedMillis = 0;
bool timeSynced = false;
//  EN: 2026-12-25 00:00 UTC = 1798156800. Shifting by TZ_OFFSET_MINUTES
//      gives midnight 25/12/2026 in the configured local timezone.
//      With the default TZ_OFFSET_MINUTES = -180 (BRT), this yields
//      1798167600 — the same value the original hardcoded constant used.
//  PT: 25/12/2026 00:00 UTC = 1798156800. Deslocando por TZ_OFFSET_MINUTES
//      obtemos a meia-noite de 25/12/2026 no fuso local configurado. Com
//      o padrão TZ_OFFSET_MINUTES = -180 (BRT), resulta em 1798167600 —
//      o mesmo valor que a constante original fixa usava.
//  ES: 25/12/2026 00:00 UTC = 1798156800. Desplazando por TZ_OFFSET_MINUTES
//      obtenemos la medianoche del 25/12/2026 en la zona local configurada.
//      Con el valor predeterminado TZ_OFFSET_MINUTES = -180 (BRT), da
//      1798167600 — el mismo valor que usaba la constante original.
const uint32_t targetEpoch =
    (uint32_t)(1798156800L - (int32_t)TZ_OFFSET_MINUTES * 60L);
bool oTreeStarted = false;

uint32_t getCurrentEpoch() {
  if (!timeSynced) return 0;
  return syncedEpoch + (millis() - syncedMillis) / 1000UL;
}

// ---------- Serial sync ----------
//  EN: reads a line "T:<unix_epoch>\n" from Serial (9600 baud), validates
//      that it is > 2020-01-01 (1577836800), and updates the clock.
//      Emits "OK <epoch>" on success (silent on invalid lines).
//  PT: lê a linha "T:<unix_epoch>\n" da Serial (9600 baud), valida que
//      é > 01/01/2020 (1577836800) e atualiza o relógio. Emite
//      "OK <epoch>" em caso de sucesso (silencioso em linhas inválidas).
//  ES: lee la línea "T:<unix_epoch>\n" del Serial (9600 baud), valida
//      que sea > 01/01/2020 (1577836800) y actualiza el reloj. Emite
//      "OK <epoch>" en caso de éxito (silencioso en líneas inválidas).
char serialBuf[32];
uint8_t serialPos = 0;
void parseSerial() {
  if (serialPos > 1 && serialBuf[0] == 'T' && serialBuf[1] == ':') {
    uint32_t epoch = 0;
    for (uint8_t i = 2; i < serialPos; i++) {
      char c = serialBuf[i];
      if (c >= '0' && c <= '9') epoch = epoch * 10UL + (c - '0');
    }
    if (epoch > 1577836800UL) {
      syncedEpoch = epoch;
      syncedMillis = millis();
      timeSynced = true;
      Serial.print("OK "); Serial.println(epoch);
    }
  }
}
void checkSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      serialBuf[serialPos] = '\0';
      parseSerial();
      serialPos = 0;
    } else if (serialPos < sizeof(serialBuf) - 1) {
      serialBuf[serialPos++] = c;
    }
  }
}

// ---------- Vibrato (applied to long notes) ----------
//  EN: adds a triangular ±1% pitch wobble to long notes (duration ≥ 3)
//      to make the buzzer sound less mechanical. 160 ms period.
//  PT: aplica um vibrato triangular de ±1% em notas longas (dur ≥ 3) para
//      deixar o buzzer menos mecânico. Período de 160 ms.
//  ES: añade un vibrato triangular de ±1 % en notas largas (dur ≥ 3) para
//      que el buzzer suene menos mecánico. Período de 160 ms.
uint16_t vibratoFreq(uint16_t f, uint32_t elapsedUs) {
  uint32_t ph = (elapsedUs + 40000UL) % 160000UL;
  uint32_t tri = (ph < 80000UL) ? ph : 160000UL - ph;
  int32_t off = (int32_t)tri - 40000L;
  return (uint16_t)(f + (int32_t)f * off / 4000000L);
}

// ---------- State machine ----------
//  EN: WAIT_TIME → COUNTDOWN → O_TREE_PRE → TREE → PLAYING → (loops back
//      to COUNTDOWN if a resync moves the clock back before midnight).
//  PT: WAIT_TIME → COUNTDOWN → O_TREE_PRE → TREE → PLAYING → (volta a
//      COUNTDOWN se uma ressincronização recuar o relógio para antes da
//      meia-noite).
//  ES: WAIT_TIME → COUNTDOWN → O_TREE_PRE → TREE → PLAYING → (vuelve a
//      COUNTDOWN si una resincronización retrasa el reloj antes de
//      medianoche).
enum AppState { WAIT_TIME, COUNTDOWN, O_TREE_PRE, TREE, PLAYING };
AppState appState = WAIT_TIME;
unsigned long stateStartMillis = 0;
unsigned long lastLcdUpdate = 0;
uint32_t lastRemaining = 0xFFFFFFFFUL;

// ---------- Display: countdown ----------
//  EN: shows "Natal em: HH:MM" (top) and "Faltam SSs" (bottom).
//      Strings come from TXT_XMAS_IN_* / TXT_LEFT_SECS (LANG-aware).
//  PT: mostra "Natal em: HH:MM" (linha 0) e "Faltam SSs" (linha 1).
//      Strings vêm de TXT_XMAS_IN_* / TXT_LEFT_SECS (respeitam LANG).
//  ES: muestra "Navidad: HH:MM" (línea 0) y "Faltan SSs" (línea 1).
//      Las cadenas vienen de TXT_XMAS_IN_* / TXT_LEFT_SECS (según LANG).
void showCountdown(uint32_t remaining) {
  uint32_t h = remaining / 3600;
  uint32_t m = (remaining % 3600) / 60;
  uint32_t s = remaining % 60;
  char line0[17];
  if (h < 100) {
    if (h < 10) snprintf(line0, sizeof(line0), TXT_XMAS_IN_SHORT, h, m);
    else        snprintf(line0, sizeof(line0), TXT_XMAS_IN_LONG, h, m);
  } else {
    uint32_t days = h / 24;
    snprintf(line0, sizeof(line0), TXT_XMAS_IN_DAYS, days, h % 24);
  }
  lcd.setCursor(0, 0); lcd.print(line0);
  char line1[17];
  snprintf(line1, sizeof(line1), TXT_LEFT_SECS, s);
  lcd.setCursor(0, 1); lcd.print(line1);
}

// ---------- Display: "Merry Christmas" screen ----------
//  EN: top line is decorative stars, bottom is the LANG-selected greeting.
//  PT: linha de cima são estrelas decorativas, a de baixo é a saudação
//      escolhida pelo LANG.
//  ES: línea superior son estrellas decorativas, la inferior es el saludo
//      elegido por LANG.
void showTree() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(" * * * * * * *  ");
  lcd.setCursor(0, 1); lcd.print(TXT_MERRY_XMAS);
}

// ---------- Ho ho ho (Santa jingle) ----------
//  EN: three descending tones (G4 → E4 → C4) with all LEDs on, then a
//      300 ms vibrato tail on C4 (200 µs steps × 15). This is the "Ho ho
//      ho" at the TREE state entry.
//  PT: três tons descendentes (G4 → E4 → C4) com todos os LEDs acesos,
//      depois um vibrato de 300 ms em C4 (passos de 200 µs × 15). É o
//      "Ho ho ho" na entrada do estado TREE.
//  ES: tres tonos descendentes (G4 → E4 → C4) con todos los LEDs
//      encendidos, luego un vibrato de 300 ms en C4 (pasos de 200 µs ×
//      15). Es el "Ho ho ho" al entrar al estado TREE.
void playHoHoHo() {
  tone(buzzer, N_G4);
  for (int i = 0; i < 5; i++) setLed(i, true);
  delay(150);
  noTone(buzzer); allLedsOff(); delay(70);

  tone(buzzer, N_E4);
  for (int i = 0; i < 5; i++) setLed(i, true);
  delay(150);
  noTone(buzzer); allLedsOff(); delay(70);

  tone(buzzer, N_C4);
  for (int i = 0; i < 5; i++) setLed(i, true);
  delay(200);

  for (uint8_t i = 0; i < 15; i++) {
    uint32_t ph = ((uint32_t)i * 20000UL + 40000UL) % 160000UL;
    uint32_t tri = (ph < 80000UL) ? ph : 160000UL - ph;
    int32_t off = (int32_t)tri - 40000L;
    uint16_t f = N_C4 + (int32_t)N_C4 * off / 4000000L;
    tone(buzzer, f);
    delay(20);
  }
  noTone(buzzer); delay(150); allLedsOff();
}

// ---------- O Christmas Tree (for the -30 s window) ----------
//  EN: plays the melody with LED chase. Aborts early (returns false) if
//      the current epoch reaches midnight while playing — so the TREE
//      state is not delayed.
//  PT: toca a melodia com chase nos LEDs. Aborta cedo (retorna false) se
//      o epoch atual atingir a meia-noite durante a reprodução — assim
//      o estado TREE não é atrasado.
//  ES: toca la melodía con chase en los LEDs. Aborta antes (devuelve
//      false) si el epoch actual alcanza la medianoche durante la
//      reproducción — así el estado TREE no se retrasa.
bool playOChristmasTree() {
  const uint8_t numNotes = sizeof(oChristmasTree) / sizeof(int16_t) / 2;
  const uint32_t wholeNoteMs = (60000UL * 4) / 115;

  for (uint8_t i = 0; i < numNotes; i++) {
    if (timeSynced && getCurrentEpoch() >= targetEpoch) {
      noTone(buzzer); allLedsOff(); return false;
    }

    // EN: refresh LDR every 8 notes to keep LED brightness current.
    // PT: atualiza o LDR a cada 8 notas para manter o brilho dos LEDs.
    // ES: refresca el LDR cada 8 notas para mantener el brillo de los LEDs.
    if (i % 8 == 0) readPhoto();

    uint16_t f = (uint16_t)pgm_read_word(&oChristmasTree[i * 2]);
    int8_t noteType = (int8_t)pgm_read_word(&oChristmasTree[i * 2 + 1]);

    uint32_t noteDuration;
    if (noteType > 0) noteDuration = wholeNoteMs / noteType;
    else              noteDuration = wholeNoteMs * 3 / (abs(noteType) * 2);

    if (f > 0) {
      tone(buzzer, f);
      if (i % 3 == 0) ledChase(i % 5, true);
    } else {
      allLedsOff();
    }

    uint32_t onTime = noteDuration * 90 / 100;
    unsigned long start = millis();
    while (millis() - start < onTime) {
      if (timeSynced && getCurrentEpoch() >= targetEpoch) {
        noTone(buzzer); allLedsOff(); return false;
      }
    }
    noTone(buzzer);

    uint32_t restTime = noteDuration - onTime;
    start = millis();
    while (millis() - start < restTime) {
      if (timeSynced && getCurrentEpoch() >= targetEpoch) {
        allLedsOff(); return false;
      }
    }
  }
  noTone(buzzer); allLedsOff();
  return true;
}

// ---------- Play one song from the playlist ----------
//  EN: idx selects the song (0..6). Uses micros() for precise timing so
//      vibrato can be applied on long notes. Aborts early if the clock
//      is resynced to before midnight (returns to COUNTDOWN).
//  PT: idx seleciona a música (0..6). Usa micros() para timing preciso,
//      permitindo vibrato em notas longas. Aborta cedo se o relógio for
//      ressincronizado para antes da meia-noite (volta a COUNTDOWN).
//  ES: idx selecciona la canción (0..6). Usa micros() para timing
//      preciso, permitiendo vibrato en notas largas. Aborta antes si el
//      reloj se resincroniza a antes de medianoche (vuelve a COUNTDOWN).
void playSong(int idx) {
  const Note* notes = (const Note*)pgm_read_word(&songPtrs[idx]);
  uint8_t noteCount = pgm_read_byte(&songLens[idx]);
  uint16_t tempoMs  = pgm_read_word(&songTempos[idx]);

  // EN: header shows LANG-selected greeting + the song's PT title.
  // PT: cabeçalho mostra a saudação do LANG + o título PT da música.
  // ES: cabecera muestra el saludo del LANG + el título PT de la canción.
  lcd.setCursor(0, 0); lcd.print(TXT_MERRY_XMAS);
  lcd.setCursor(0, 1);
  char buf[17];
  strcpy_P(buf, songNames[idx]);
  lcd.print(buf);
  for (uint8_t p = strlen(buf); p < 16; p++) lcd.print(' ');

  unsigned long t0 = micros();
  uint32_t noteTimeUs = 0;

  for (uint8_t i = 0; i < noteCount; i++) {
    if (i % 10 == 0) {
      readPhoto();
      checkSerial();
      if (timeSynced && getCurrentEpoch() < targetEpoch) {
        noTone(buzzer); allLedsOff(); return;
      }
    }

    uint16_t f = pgm_read_word(&notes[i].freq);
    uint8_t  d = pgm_read_byte(&notes[i].dur);
    uint32_t durUs = (uint32_t)d * tempoMs * 1000UL;

    // EN: articulation — short notes get 80% on-time, long notes 95%,
    //     mid notes 88%. Leaves a small gap between notes for clarity.
    // PT: articulação — notas curtas ficam 80% do tempo em som, longas
    //     95%, médias 88%. Deixa um pequeno silêncio entre notas.
    // ES: articulación — notas cortas suenan 80% del tiempo, largas 95%,
    //     medias 88%. Deja un pequeño silencio entre notas.
    uint32_t onUs;
    if (d <= 1)      onUs = durUs * 80 / 100;
    else if (d >= 4) onUs = durUs * 95 / 100;
    else             onUs = durUs * 88 / 100;

    uint32_t noteStartUs = noteTimeUs;
    uint32_t noteOnEndUs = noteStartUs + onUs;
    uint32_t noteEndUs   = noteStartUs + durUs;

    if (f > 0) {
      tone(buzzer, f);
      if (d >= 4) { for (int j = 0; j < 5; j++) setLed(j, true); }
      else        { ledChase(i % 5, true); }
    } else {
      allLedsOff();
    }

    // EN: apply vibrato only to notes ≥ 3 (long) for less robotic sound.
    // PT: aplica vibrato só em notas ≥ 3 (longas) para soar menos robótico.
    // ES: aplica vibrato solo a notas ≥ 3 (largas) para sonar menos robótico.
    if (f > 0 && d >= 3) {
      uint16_t lastF = f;
      while ((uint32_t)(micros() - t0) < noteOnEndUs) {
        uint32_t el = (uint32_t)(micros() - t0) - noteStartUs;
        uint16_t nf = vibratoFreq(f, (el / 10000UL) * 10000UL);
        if (nf != lastF) { tone(buzzer, nf); lastF = nf; }
      }
    } else {
      while ((uint32_t)(micros() - t0) < noteOnEndUs) {}
    }
    noTone(buzzer);
    while ((uint32_t)(micros() - t0) < noteEndUs) {}
    noteTimeUs += durUs;
  }
  noTone(buzzer); allLedsOff();
}

// ---------- Setup ----------
//  EN: init Serial (9600 baud), LCD, LEDs, LDR. Show TXT_WAITING on line 0
//      and TXT_SERIAL_HINT on line 1 while waiting for time sync.
//  PT: inicializa Serial (9600 baud), LCD, LEDs, LDR. Mostra TXT_WAITING
//      na linha 0 e TXT_SERIAL_HINT na linha 1 enquanto espera o sync.
//  ES: inicializa Serial (9600 baud), LCD, LEDs, LDR. Muestra
//      TXT_WAITING en la línea 0 y TXT_SERIAL_HINT en la línea 1
//      mientras espera el sync.
void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.clear();
  for (int i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
  pinMode(photoPin, INPUT);
  lcd.setCursor(0, 0); lcd.print(TXT_WAITING);
  lcd.setCursor(0, 1); lcd.print("T:<unix_epoch>");
  Serial.println(TXT_SERIAL_HINT);
  bootMillis = millis();
  lastPhotoUpdate = 0;
}

// ---------- Main loop ----------
//  EN: one pass per state. Photo is refreshed once per second globally;
//      checkSerial() runs at the top so resync is picked up promptly.
//  PT: uma passada por estado. Foto é atualizada a cada segundo globalmente;
//      checkSerial() roda no topo para o resync ser detectado rápido.
//  ES: una pasada por estado. La foto se refresca una vez por segundo
//      globalmente; checkSerial() corre arriba para detectar el resync
//      rápido.
void loop() {
  checkSerial();

  if (millis() - lastPhotoUpdate >= 1000) {
    lastPhotoUpdate = millis();
    readPhoto();
  }

  switch (appState) {

    case WAIT_TIME:
      // EN: wait up to 30 s for a sync. If it arrives, enter COUNTDOWN.
      //     If not, jump straight to PLAYING (song loop, no countdown).
      // PT: espera até 30 s por um sync. Se chegar, entra em COUNTDOWN.
      //     Se não, vai direto para PLAYING (loop de músicas, sem contagem).
      // ES: espera hasta 30 s por un sync. Si llega, entra en COUNTDOWN.
      //     Si no, pasa directo a PLAYING (bucle de canciones, sin cuenta).
      if (timeSynced) {
        appState = COUNTDOWN;
        lcd.clear();
        lastLcdUpdate = 0;
      } else if (millis() - bootMillis > 30000) {
        appState = PLAYING;
        lcd.clear();
        lcd.setCursor(0, 0); lcd.print(TXT_NO_PC_TIME);
        lcd.setCursor(0, 1); lcd.print(TXT_PLAYING_NOW);
        delay(2000);
      }
      break;

    case COUNTDOWN: {
      uint32_t now = getCurrentEpoch();
      if (now >= targetEpoch) {
        appState = TREE;
        stateStartMillis = millis();
        showTree();
        allLedsOff();
      } else {
        uint32_t remaining = targetEpoch - now;

        // EN: last 30 s → pre-tree song, so the melody fits before midnight.
        // PT: últimos 30 s → música pré-árvore, para caber antes da meia-noite.
        // ES: últimos 30 s → canción pre-árbol, para que quepa antes de medianoche.
        if (remaining <= 30 && !oTreeStarted) {
          oTreeStarted = true;
          appState = O_TREE_PRE;
          stateStartMillis = millis();
          showTree();
          allLedsOff();
          break;
        }

        if (millis() - lastLcdUpdate >= 1000) {
          lastLcdUpdate = millis();
          showCountdown(remaining);
        }
        if (remaining != lastRemaining) {
          lastRemaining = remaining;
          ledChase(remaining % 5, true);
        }
      }
      break;
    }

    case O_TREE_PRE: {
      static bool oTreePlayed = false;

      // EN: if a resync moves us back before the -30 s window, abandon.
      // PT: se um resync recuar para antes da janela de -30 s, abandona.
      // ES: si un resync retrocede antes de la ventana de -30 s, abandona.
      if (timeSynced && getCurrentEpoch() < targetEpoch - 30) {
        appState = COUNTDOWN;
        oTreeStarted = false;
        oTreePlayed = false;
        lcd.clear();
        break;
      }

      // EN: if midnight arrives while O_TREE_PRE is still active (song too
      //     slow / resync), jump to TREE to not delay the reveal.
      // PT: se a meia-noite chegar com O_TREE_PRE ainda ativo (música lenta
      //     / resync), pula para TREE para não atrasar a revelação.
      // ES: si la medianoche llega con O_TREE_PRE aún activo (canción lenta
      //     / resync), salta a TREE para no retrasar la revelación.
      if (timeSynced && getCurrentEpoch() >= targetEpoch) {
        appState = TREE;
        stateStartMillis = millis();
        showTree();
        allLedsOff();
        oTreePlayed = false;
        break;
      }

      if (!oTreePlayed) {
        oTreePlayed = true;
        playOChristmasTree();
      }

      // EN: LED chase as filler if the song finished early.
      // PT: chase de LEDs como enchimento se a música terminou antes.
      // ES: chase de LEDs como relleno si la canción terminó antes.
      unsigned long elapsed = millis() - stateStartMillis;
      static unsigned long lastLedUpdate = 0;
      if (millis() - lastLedUpdate >= 200) {
        lastLedUpdate = millis();
        ledChase((elapsed / 200) % 5, true);
      }
      break;
    }

    case TREE: {
      static bool hoPlayed = false;

      if (!hoPlayed) {
        hoPlayed = true;
        playHoHoHo();
      }

      // EN: 15 s of LED animation after "Ho ho ho", then start the playlist.
      // PT: 15 s de animação nos LEDs depois do "Ho ho ho", então inicia a
      //     playlist.
      // ES: 15 s de animación en los LEDs tras el "Ho ho ho", luego inicia
      //     la lista de reproducción.
      unsigned long elapsed = millis() - stateStartMillis;
      static unsigned long lastLedUpdate = 0;
      if (millis() - lastLedUpdate >= 200) {
        lastLedUpdate = millis();
        ledChase((elapsed / 200) % 5, true);
      }
      if (elapsed >= 15000) {
        appState = PLAYING;
        allLedsOff();
        lcd.clear();
        hoPlayed = false;
      }
      break;
    }

    case PLAYING:
      // EN: if the clock is resynced back before midnight, go back to
      //     countdown and re-arm the -30 s window.
      // PT: se o relógio for ressincronizado para antes da meia-noite,
      //     volta para a contagem e rearma a janela de -30 s.
      // ES: si el reloj se resincroniza a antes de medianoche, vuelve a
      //     la cuenta y rearma la ventana de -30 s.
      if (timeSynced && getCurrentEpoch() < targetEpoch) {
        appState = COUNTDOWN;
        lastLcdUpdate = 0;
        lcd.clear();
        oTreeStarted = false;
        break;
      }
      // EN: cycle through all 7 songs. checkSerial() inside the loop
      //     allows an external resync to abort mid-song.
      // PT: percorre as 7 músicas. checkSerial() dentro do loop permite
      //     que um resync externo aborte no meio da música.
      // ES: recorre las 7 canciones. checkSerial() dentro del bucle permite
      //     que un resync externo aborte a mitad de la canción.
      for (int i = 0; i < 7; i++) {
        checkSerial();
        if (timeSynced && getCurrentEpoch() < targetEpoch) break;
        playSong(i);
        if (timeSynced && getCurrentEpoch() < targetEpoch) break;
        delay(800);
      }
      // EN: safety re-check after the loop in case the last abort left us
      //     in PLAYING with the clock already back before midnight.
      // PT: rechecagem de segurança após o loop caso o último abort tenha
      //     deixado em PLAYING com o relógio já antes da meia-noite.
      // ES: rechequeo de seguridad tras el bucle por si el último abort
      //     dejó en PLAYING con el reloj ya antes de medianoche.
      if (timeSynced && getCurrentEpoch() < targetEpoch) {
        oTreeStarted = false;
        appState = COUNTDOWN;
        lastLcdUpdate = 0;
        lcd.clear();
      }
      break;
  }
}