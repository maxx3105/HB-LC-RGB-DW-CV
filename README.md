# HB-LC-RGB-DW-CV

[![License: CC BY-NC-SA 4.0](https://img.shields.io/badge/License-CC%20BY--NC--SA%204.0-lightgrey.svg)](https://creativecommons.org/licenses/by-nc-sa/4.0/)

AskSin++-basierter **RGB + Dual-White 5-Kanal PWM Dimmer** für Homematic/OpenCCU (Modell `0xFC66`).

Das zugehörige CCU-Addon befindet sich unter [HB-AddOn](https://github.com/maxx3105/HB-AddOn).

Basiert auf [AskSin++](https://github.com/pa-pa/AskSinPP) und nutzt die Kanal-/Programm-Architektur von [jp112sdl/HB-UNI-RGB-LED-CTRL](https://github.com/jp112sdl/HB-UNI-RGB-LED-CTRL), portiert von FastLED-Adressable-LEDs auf 5 analoge PWM-Ausgänge.

---

## Features

- **5 Kanäle** für 3× RGB (R/G/B) + 2× Dual-White (Warmweiß/Kaltweiß)
- **CCU-Sicht** wie ein HM-LC-RGBW-WM + HM-LC-DW-WM in einem:
  - Ch1 `DIMMER` – RGB-Gesamthelligkeit
  - Ch2 `RGBW_COLOR` – Farbe (HSV-Hue 0..199, 200 = weiß)
  - Ch3 `RGBW_AUTOMATIC` – Programm-Index (0 statisch, 1–3 Rainbow, 4 Fire, 5 Waterfall, 6 TV)
  - Ch4 `DUAL_WHITE_BRIGHTNESS` – WW/CW-Gesamthelligkeit
  - Ch5 `DUAL_WHITE_COLOR` – Farbtemperatur (0 = WW, 200 = CW)
- **DimmerStateMachine** mit `RampAlarm` (sanftes Dimmen)
- **`BUTTON_ON_BEHAVIOR`-Dropdown** in der CCU für Ch1+Ch4: Encoder-Klick rampt entweder auf den letzten ON-Wert (`LAST_STATE`) oder fix auf `SHORT_ON_LEVEL` (z.B. 100%)
- **2 Encoder** lokal: Ch1 (RGB-Helligkeit) und Ch4 (DW-Helligkeit) — Encoder-Peer wird beim First-Boot automatisch angelegt und bleibt persistent gegen Firmware-Updates

---

## Hardware

### Mikrocontroller

STM32F103C8T6 BluePill (kompatibel zur Pin-Belegung der bestehenden HB-LC-Dim5PWM-CV-Hardware von [pa-pa/STM32Dimmer](https://github.com/pa-pa/STM32Dimmer)).

### Funkmodul

CC1101 868 MHz auf SPI1.

### PWM-Pins

| Pin | Funktion |
|---|---|
| `PB1` | R (Rot) |
| `PA3` | G (Grün) |
| `PA2` | B (Blau) |
| `PA9` | WW (Warmweiß) |
| `PA8` | CW (Kaltweiß) |

### Encoder (optional)

| Pin | Funktion |
|---|---|
| `PB15` | Encoder 1 Switch (Ch1 RGB-Brightness) |
| `PB13` / `PB14` | Encoder 1 Clock / Data |
| `PB10` | Encoder 2 Switch (Ch4 DW-Brightness) |
| `PB9` / `PB8` | Encoder 2 Clock / Data |

### Sonstige Pins

| Pin | Funktion |
|---|---|
| `PA4` | CC1101 CS |
| `PB0` | CC1101 GDO0 |
| `PB12` | Config-Button |
| `LED_BUILTIN` | Status-LED |

---

## Verwendung in der CCU

1. **Addon installieren:** [HB-AddOn-Release](https://github.com/maxx3105/HB-AddOn/releases/latest) auf der CCU einspielen
2. **Anlernmodus** an der CCU starten
3. **Config-Button** am Gerät kurz drücken → Gerät wird gefunden
4. Es erscheint als `HB-LC-RGB-DW-CV` mit 5 Steuer-Kanälen + 1 Maintenance-Kanal

### Encoder-Verhalten konfigurieren

Geräte-Einstellungen → Ch1 oder Ch4 → `Verhalten beim Einschalten`:

- `LAST_STATE` (Default) – Encoder-Klick stellt den vor dem Aus zuletzt eingestellten Wert wieder her
- `ON_LEVEL_FULL` – Encoder-Klick geht immer auf `SHORT_ON_LEVEL` (typ. 100%)

---

## Build

Arduino IDE oder `arduino-cli` mit Board `stm32duino:STM32F1:genericSTM32F103C` (Maple-Kern).

Benötigte Bibliotheken:
- [AskSinPP](https://github.com/pa-pa/AskSinPP) ≥ 5.0.3
- `EnableInterrupt`
- `OneWireSTM` (bei DS18B20-Nutzung)

---

## Status

Funktional fertig. Beobachtbar:
- Volle Steuerung von der CCU via `LEVEL_SET` pro Kanal ✓
- Encoder-Drehung + Tastendruck mit Status-Rückmeldung an die CCU ✓
- Programme 0–6 auf RGB-Pins (Rainbow, Fire, Waterfall, TV) ✓
- DW-Brightness + Farbtemperatur-Mix ✓
- `BUTTON_ON_BEHAVIOR` Dropdown wirkt zur Laufzeit ✓

**Bekannte Einschränkungen:**
- Erweiterte HM-Frames `BRIGHTNESS_COLOR` (Subtype 0x80) und `BRIGHTNESS_AUTOMATIC` (0x81) werden vom Sketch noch nicht ausgewertet — `LEVEL_SET` pro Kanal reicht aber für alle CCU-Funktionen
- Programme Fire/Waterfall/TV sind globale Farbeffekte (3 PWMs), keine Pro-Pixel-Animationen wie auf adressierbaren Strips

---

## Lizenz

[Creative Commons BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)
