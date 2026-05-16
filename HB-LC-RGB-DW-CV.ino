//- -----------------------------------------------------------------------------------------------------------------------
// HB-LC-RGB-DW-CV  -  Kombinierter RGBW + Dual-White 5-PWM Controller
// Hardware:   STM32 BluePill, CC1101, 5x PWM-Endstufen (R/G/B/WW/CW)
//
// Kanal-Layout:
//   Ch0 MAINTENANCE
//   Ch1 DIMMER                    -> Gesamthelligkeit der RGB-Seite (skaliert R/G/B)
//   Ch2 RGBW_COLOR                -> Farbe (LEVEL = Hue, 200 = weiss)
//   Ch3 RGBW_AUTOMATIC            -> Programm-Index (0 = statisch, 1-3 Rainbow, 4 Fire, 5 Waterfall, 6 TV)
//   Ch4 DUAL_WHITE_BRIGHTNESS     -> Gesamthelligkeit der DW-Seite (skaliert WW+CW)
//   Ch5 DUAL_WHITE_COLOR          -> Farbtemperatur (0 = WW, 200 = CW)
//
// ci-test=yes board=bluepill aes=no
//- -----------------------------------------------------------------------------------------------------------------------

// #define USE_OTA_BOOTLOADER

#define STORAGEDRIVER at24cX<0x50,128,32>
#define TICKS_PER_SECOND 500UL

#define USE_HW_SERIAL

#include <SPI.h>
#include <Wire.h>
#include <EEPROM.h>
#include <OneWireSTM.h>
#include <AskSinPP.h>
#include <Register.h>

// Pin-Belegung
#define LED_PIN           LED_BUILTIN
#define CONFIG_BUTTON_PIN PB12

#define CC1101_CS         PA4
#define CC1101_GDO0       PB0

#define PWM_R_PIN         PB1
#define PWM_G_PIN         PA3
#define PWM_B_PIN         PA2
#define PWM_WW_PIN        PA9
#define PWM_CW_PIN        PA8

#define ENCODER1_SWITCH   PB15
#define ENCODER1_CLOCK    PB13
#define ENCODER1_DATA     PB14

#define ENCODER2_SWITCH   PB10
#define ENCODER2_CLOCK    PB9
#define ENCODER2_DATA     PB8

// Animations-Parameter (werden in RGBDWPrograms.h benutzt)
#define SLOW_PROGRAM_TIMER     30
#define NORMAL_PROGRAM_TIMER   15
#define FAST_PROGRAM_TIMER     2
#define FIRE_PROGRAM_COOLING   55
#define FIRE_PROGRAM_SPARKLING 120

#include "RGBDWCtrl.h"

#define PEERS_PER_CHANNEL 6

using namespace as;

const struct DeviceInfo PROGMEM devinfo = {
    {0x00,0x00,0x00},          // Device ID (aus STM32-UUID, USE_HW_SERIAL)
    "0000000000",              // Device Serial (aus STM32-UUID)
    {0xFC,0x66},               // Device Model: HB-LC-RGB-DW-CV
    0x10,                      // Firmware Version
    as::DeviceType::Dimmer,
    {0x01,0x00}
};

typedef LibSPI<CC1101_CS> RadioSPI;
typedef AskSin<StatusLed<LED_BUILTIN>,NoBattery,Radio<RadioSPI,CC1101_GDO0> > HalType;


DEFREGISTER(Reg0, MASTERID_REGS, 0x20, 0x21)
class RGBDWList0 : public RegList0<Reg0> {
  public:
    RGBDWList0(uint16_t addr) : RegList0<Reg0>(addr) {}
    void defaults () { clear(); }
};

typedef RGBLEDChannel<HalType, PEERS_PER_CHANNEL, RGBDWList0> ChannelType;
typedef RGBDWDevice<HalType, ChannelType, 5, RGBDWList0>      RGBDWType;

HalType   hal;
RGBDWType sdev(devinfo, 0x20);
ConfigButton<RGBDWType>      cfgBtn(sdev);
InternalEncoder<RGBDWType>   enc1(sdev, 1);  // RGB-Helligkeit (Ch1)
InternalEncoder<RGBDWType>   enc2(sdev, 4);  // DW-Helligkeit  (Ch4)

void setup () {
  delay(2000);
  DINIT(57600, ASKSIN_PLUS_PLUS_IDENTIFIER);
  Wire.begin();
  sdev.init(hal);
  buttonISR(cfgBtn, CONFIG_BUTTON_PIN);
  buttonISR(enc1,   ENCODER1_SWITCH);
  encoderISR(enc1,  ENCODER1_CLOCK, ENCODER1_DATA);
  buttonISR(enc2,   ENCODER2_SWITCH);
  encoderISR(enc2,  ENCODER2_CLOCK, ENCODER2_DATA);

  // Encoder als Default-Peer anlegen wenn noch nicht vorhanden.
  // Vorhandene Peers (z.B. mit CCU-Customizations in der L3) werden NICHT angefasst,
  // ueberlebt also Firmware-Updates / EEPROM-Layout-Aenderungen ohne Factory-Reset.
  if ( !sdev.channel(1).hasPeer(enc1.peer()) ) sdev.channel(1).peer(enc1.peer());
  if ( !sdev.channel(4).hasPeer(enc2.peer()) ) sdev.channel(4).peer(enc2.peer());

  sdev.initDone();
  sdev.led().invert(true);

  DDEVINFO(sdev);
}

void loop () {
  enc1.process<ChannelType>(sdev.channel(1));
  enc2.process<ChannelType>(sdev.channel(4));

  bool worked = hal.runready();
  bool poll   = sdev.pollRadio();
  if ( worked == false && poll == false ) {
//    hal.activity.savePower<Idle<true> >(hal);
  }

  // PWM aus aktuellen Channel-States neu berechnen (jeden Tick)
  sdev.handleLED();
}
