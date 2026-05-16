//- -----------------------------------------------------------------------------------------------------------------------
// RGBDWPrograms.h
// Animationen fuer den HB-LC-RGB-DW-CV
// Statt eines LED-Arrays (FastLED) schreiben die Programme nur drei Globals: progR, progG, progB (0..255).
// Der eigentliche PWM-Output erfolgt in handleLED() der Device-Klasse.
//- -----------------------------------------------------------------------------------------------------------------------

#ifndef __RGBDW_PROGRAMS_H__
#define __RGBDW_PROGRAMS_H__

#include <Arduino.h>

// Aktuelle Programm-Farbe (wird von handleLED() mit Ch1-Helligkeit skaliert auf R/G/B-Pins ausgegeben)
static uint8_t progR = 0;
static uint8_t progG = 0;
static uint8_t progB = 0;

// HSV (h,s,v alle 0..255) -> RGB (0..255). FastLED-kompatibel (rainbow-hue-table-aehnlich, aber sin-basiert).
static void hsv2rgb(uint8_t h, uint8_t s, uint8_t v, uint8_t& r, uint8_t& g, uint8_t& b) {
  uint8_t region   = h / 43;        // 0..5
  uint8_t remainder = (h - region * 43) * 6;   // 0..255
  uint8_t p = (uint16_t)v * (255 - s) / 255;
  uint8_t q = (uint16_t)v * (255 - ((uint16_t)s * remainder) / 255) / 255;
  uint8_t t = (uint16_t)v * (255 - ((uint16_t)s * (255 - remainder)) / 255) / 255;
  switch (region) {
    case 0:  r = v; g = t; b = p; break;
    case 1:  r = q; g = v; b = p; break;
    case 2:  r = p; g = v; b = t; break;
    case 3:  r = p; g = q; b = v; break;
    case 4:  r = t; g = p; b = v; break;
    default: r = v; g = p; b = q; break;
  }
}

// "HeatColor"-Gradient (FastLED-Stil): 0..255 -> schwarz -> rot -> orange -> gelb -> weiss
static void heatColorToRGB(uint8_t heat, uint8_t& r, uint8_t& g, uint8_t& b) {
  uint8_t t192 = (uint16_t)heat * 191 / 255;
  uint8_t heatramp = t192 & 0x3F;        // 0..63
  heatramp <<= 2;                        // 0..252
  if (t192 & 0x80) {                     // weisser Bereich
    r = 255; g = 255; b = heatramp;
  } else if (t192 & 0x40) {              // gelber Bereich
    r = 255; g = heatramp; b = 0;
  } else {                               // roter Bereich
    r = heatramp; g = 0; b = 0;
  }
}

// Rainbow: linear durch den HSV-Hue-Kreis. brightness wird hier nicht skaliert -- die globale Helligkeit
// macht Ch1 in handleLED(). brightness ist nur ein Saettigungs-Trigger (0 -> Programm aus).
static void RGBProgramRainbow(uint16_t speed_ms, uint8_t brightness) {
  static uint8_t       hue        = 0;
  static unsigned long lastmillis = 0;
  if (brightness == 0) { progR = progG = progB = 0; return; }
  if (millis() - lastmillis > speed_ms) {
    hue++;
    hsv2rgb(hue, 255, 255, progR, progG, progB);
    lastmillis = millis();
  }
}

// Feuer: simulierte Glut, alle ~15 ms ein neuer Heat-Wert
static void RGBProgramFire(uint8_t brightness) {
  static unsigned long lastmillis = 0;
  static uint8_t       heat       = 0;
  if (brightness == 0) { progR = progG = progB = 0; return; }
  if (millis() - lastmillis > 15) {
    // Cooling
    uint8_t cooling = random(0, ((FIRE_PROGRAM_COOLING * 10) / 16) + 2);
    heat = (cooling > heat) ? 0 : heat - cooling;
    // Sparkling
    if ((uint8_t)random(0, 255) < FIRE_PROGRAM_SPARKLING) {
      uint16_t add = random(160, 255);
      heat = (heat + add > 255) ? 255 : heat + add;
    }
    heatColorToRGB(heat, progR, progG, progB);
    lastmillis = millis();
  }
}

// Waterfall: pulsierendes Aqua-Blau (sinus-foermige Helligkeit auf einer festen Hue)
static void RGBProgramWaterfall(uint8_t brightness) {
  static unsigned long lastmillis = 0;
  static uint8_t       phase      = 0;
  if (brightness == 0) { progR = progG = progB = 0; return; }
  if (millis() - lastmillis > 30) {
    phase += 4;
    uint8_t v = 128 + (int8_t)(127 * sin((phase / 255.0f) * 2.0f * 3.14159f));
    hsv2rgb(140, 255, v, progR, progG, progB);    // 140 = aqua/cyan
    lastmillis = millis();
  }
}

// TV-Simulation: zufaellige Farbwechsel mit zufaelligem Intervall (10..2000 ms)
static void RGBProgramTVSimulation(uint8_t brightness) {
  static unsigned long lastmillis = 0;
  static unsigned long nextstep   = 50;
  if (brightness == 0) { progR = progG = progB = 0; return; }
  if (millis() - lastmillis > nextstep) {
    progR = random(0, 256);
    progG = random(0, 256);
    progB = random(0, 256);
    nextstep   = random(10, 2000);
    lastmillis = millis();
  }
}

#endif
