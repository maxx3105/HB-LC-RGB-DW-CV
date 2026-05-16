//- -----------------------------------------------------------------------------------------------------------------------
// RGBDWCtrl.h
// Eine RGBLEDChannel-Klasse fuer alle 5 Kanaele, dispatch per this->number():
//   Ch1 DIMMER                  -> RGB-Gesamthelligkeit (skaliert R/G/B-Pins)
//   Ch2 RGBW_COLOR              -> Farbe (LEVEL = Hue 0..199, 200 = weiss)
//   Ch3 RGBW_AUTOMATIC          -> Programm-Index (0..6)
//   Ch4 DUAL_WHITE_BRIGHTNESS   -> WW/CW-Gesamthelligkeit
//   Ch5 DUAL_WHITE_COLOR        -> WW<->CW Mix (0=warmweiss, 200=kaltweiss)
//- -----------------------------------------------------------------------------------------------------------------------

#ifndef __RGBDW_CTRL_H__
#define __RGBDW_CTRL_H__

#include <MultiChannelDevice.h>
#include <Register.h>
#include "RGBDWPrograms.h"

#define LOGIC_INACTIVE 0
#define LOGIC_OR 1
#define LOGIC_AND 2
#define LOGIC_XOR 3
#define LOGIC_NOR 4
#define LOGIC_NAND 5
#define LOGIC_ORINVERS 6
#define LOGIC_ANDINVERS 7
#define LOGIC_PLUS 8
#define LOGIC_MINUS 9
#define LOGIC_MUL 10
#define LOGIC_PLUSINVERS 11
#define LOGIC_MINUSINVERS 12
#define LOGIC_MULINVERS 13
#define LOGIC_INVERSPLUS 14
#define LOGIC_INVERSMINUS 15
#define LOGIC_INVERSMUL 16

// PWM-Pins werden vom Sketch via diese Defines vor #include "RGBDWCtrl.h" gesetzt.
#ifndef PWM_R_PIN
#error "PWM_R_PIN/PWM_G_PIN/PWM_B_PIN/PWM_WW_PIN/PWM_CW_PIN muessen vor #include \"RGBDWCtrl.h\" definiert werden"
#endif

namespace as {

// Reg 0x5A bit 0 = BUTTON_ON_BEHAVIOR (0 = LAST_STATE, 1 = ON_LEVEL_FULL)
DEFREGISTER(DimmerReg1, CREG_AES_ACTIVE, CREG_TRANSMITTRYMAX, CREG_OVERTEMPLEVEL,
            CREG_REDUCETEMPLEVEL, CREG_REDUCELEVEL, CREG_POWERUPACTION, CREG_STATUSINFO,
            CREG_CHARACTERISTIC, CREG_LOGICCOMBINATION, 0x5A)

class DimmerList1 : public RegList1<DimmerReg1> {
  public:
    DimmerList1 (uint16_t addr) : RegList1<DimmerReg1>(addr) {}

    // BUTTON_ON_BEHAVIOR (Reg 0x5A bit 0): 0 = LAST_STATE, 1 = ON_LEVEL_FULL
    bool    buttonOnBehavior (uint8_t v) const { return this->writeRegister(0x5A, 0x01, 0, v); }
    uint8_t buttonOnBehavior () const          { return this->readRegister (0x5A, 0x01, 0, 0); }

    void defaults () {
      clear();
      transmitTryMax(6);
      statusInfoMinDly(4);
      statusInfoRandom(1);
      overTempLevel(80);
      reduceTempLevel(75);
      reduceLevel(80);
      characteristic(true);
      logicCombination(LOGIC_OR);
      buttonOnBehavior(0);   // 0 = LAST_STATE (Default)
    }
};

DEFREGISTER(DimmerReg3, PREG_CTRAMPONOFF, PREG_CTDELAYONOFF, PREG_CTONOFF,
            PREG_CONDVALUELOW, PREG_CONDVALUEHIGH, PREG_ONDELAYTIME, PREG_ONTIME,
            PREG_OFFDELAYTIME, PREG_OFFTIME, PREG_ACTIONTYPE, PREG_JTONOFF,
            PREG_JTDELAYONOFF, PREG_JTRAMPONOFF, PREG_DELAYMODE, PREG_OFFLEVEL,
            PREG_ONMINLEVEL, PREG_ONLEVEL, PREG_RAMPSTARTSTEP, PREG_RAMPONTIME,
            PREG_RAMPOFFTIME, PREG_DIMMINLEVEL, PREG_DIMMAXLEVEL, PREG_DIMSTEP,
            PREG_OFFDELAYSTEP, PREG_OFFDELAYNEWTIME, PREG_OFFDELAYOLDTIME,
            PREG_ELSEACTIONTYPE, PREG_ELSEJTONOFF, PREG_ELSEJTDELAYONOFF,
            PREG_ELSEJTRAMPONOFF)

typedef RegList3<DimmerReg3> DimmerPeerList;

class DimmerList3 : public ShortLongList<DimmerPeerList> {
  public:
    DimmerList3 (uint16_t addr) : ShortLongList<DimmerPeerList>(addr) {}
    void defaults() {
      DimmerPeerList ssl = sh();
      ssl.clear();
      ssl.ctValLo(0x32);
      ssl.ctValHi(0x64);
      ssl.onTime(0xff);
      ssl.offTime(0xff);
      ssl.actionType(AS_CM_ACTIONTYPE_JUMP_TO_TARGET);
      ssl.offDelayBlink(true);
      ssl.onMinLevel(20);
      ssl.onLevel(200);
      ssl.rampStartStep(10);
      ssl.dimMaxLevel(200);
      ssl.dimStep(5);
      ssl.offDelayStep(10);
      ssl.offDelayNewTime(5);
      ssl.offDelayOldTime(5);
      ssl.elseActionType(AS_CM_ACTIONTYPE_INACTIVE);
      ssl.elseJtOn(AS_CM_JT_ONDELAY);
      ssl.elseJtOff(AS_CM_JT_ONDELAY);
      ssl.elseJtDlyOn(AS_CM_JT_ONDELAY);
      ssl.elseJtDlyOff(AS_CM_JT_ONDELAY);
      ssl.elseJtRampOn(AS_CM_JT_ONDELAY);
      ssl.elseJtRampOff(AS_CM_JT_ONDELAY);

      ssl = lg();
      ssl.clear();
      ssl.ctValLo(0x32);
      ssl.ctValHi(0x64);
      ssl.onTime(0xff);
      ssl.offTime(0xff);
      ssl.actionType(AS_CM_ACTIONTYPE_JUMP_TO_TARGET);
      ssl.multiExec(true);
      ssl.offDelayBlink(true);
      ssl.onMinLevel(20);
      ssl.onLevel(200);
      ssl.rampStartStep(10);
      ssl.dimMaxLevel(200);
      ssl.dimStep(5);
      ssl.offDelayStep(10);
      ssl.offDelayNewTime(5);
      ssl.offDelayOldTime(5);
      ssl.elseActionType(AS_CM_ACTIONTYPE_INACTIVE);
      ssl.elseJtOn(AS_CM_JT_ONDELAY);
      ssl.elseJtOff(AS_CM_JT_ONDELAY);
      ssl.elseJtDlyOn(AS_CM_JT_ONDELAY);
      ssl.elseJtDlyOff(AS_CM_JT_ONDELAY);
      ssl.elseJtRampOn(AS_CM_JT_ONDELAY);
      ssl.elseJtRampOff(AS_CM_JT_ONDELAY);
    }

    void odd() {
      defaults();
      DimmerPeerList ssl = sh();
      ssl.jtOn(AS_CM_JT_OFFDELAY);
      ssl.jtOff(AS_CM_JT_OFF);
      ssl.jtDlyOn(AS_CM_JT_RAMPOFF);
      ssl.jtDlyOff(AS_CM_JT_RAMPOFF);
      ssl.jtRampOn(AS_CM_JT_RAMPOFF);
      ssl.jtRampOff(AS_CM_JT_OFF);
      ssl = lg();
      ssl.actionType(AS_CM_ACTIONTYPE_DOWNDIM);
    }

    void even() {
      defaults();
      DimmerPeerList ssl = sh();
      ssl.jtOn(AS_CM_JT_ON);
      ssl.jtOff(AS_CM_JT_ONDELAY);
      ssl.jtDlyOn(AS_CM_JT_RAMPON);
      ssl.jtDlyOff(AS_CM_JT_RAMPON);
      ssl.jtRampOn(AS_CM_JT_ON);
      ssl.jtRampOff(AS_CM_JT_RAMPON);
      ssl = lg();
      ssl.actionType(AS_CM_ACTIONTYPE_UPDIM);
    }

    void single() {
      defaults();
      DimmerPeerList ssl = sh();
      ssl.jtOn(AS_CM_JT_OFFDELAY);
      ssl.jtOff(AS_CM_JT_ONDELAY);
      ssl.jtDlyOn(AS_CM_JT_RAMPON);
      ssl.jtDlyOff(AS_CM_JT_RAMPOFF);
      ssl.jtRampOn(AS_CM_JT_ON);
      ssl.jtRampOff(AS_CM_JT_OFF);
      ssl = lg();
      ssl.actionType(AS_CM_ACTIONTYPE_TOGGLEDIM_TO_COUNTER);
    }
};


class DimmerStateMachine {

#define DELAY_NO 0x00
#define DELAY_INFINITE 0xffffffff

    class RampAlarm : public Alarm {
      public:
        DimmerStateMachine& sm;
        DimmerPeerList      lst;
        uint32_t            delay, tack;
        uint8_t             destlevel;
        uint8_t             dx;
        uint8_t             brightness;

        RampAlarm (DimmerStateMachine& m) : Alarm(0), sm(m), lst(0), delay(0), tack(0), destlevel(0), dx(5), brightness(0) {}
        void list (DimmerPeerList l) {
          lst = l; delay = tack = 0; destlevel = sm.status();
        }
        void init (uint8_t state, DimmerPeerList l) {
          uint8_t destlevel = state == AS_CM_JT_RAMPOFF ? 0 : 200;
          if ( l.valid() == true ) {
            destlevel = state == AS_CM_JT_RAMPOFF ? l.offLevel() : l.onLevel();
          }
          // BUTTON_ON_BEHAVIOR = LAST_STATE: beim RAMPON statt onLevel den letzten ON-Wert nehmen
          if ( state == AS_CM_JT_RAMPON && sm.useLastOnLevel ) {
            destlevel = 201;   // 201 = Marker fuer "lastonlevel" im inneren init()
          }
          init(sm.getDelayForState(state, l), destlevel, l.valid() ? 0 : DELAY_INFINITE, l);
        }
        void init (uint32_t ramptime, uint8_t level, uint32_t dly, DimmerPeerList l = DimmerPeerList(0)) {
          lst = l;
          destlevel = level == 201 ? sm.lastonlevel : level;
          delay = dly;
          sm.updateState(destlevel == 0 ? AS_CM_JT_RAMPOFF : AS_CM_JT_RAMPON);
          uint8_t curlevel = sm.status();
          uint32_t diff = (curlevel > destlevel) ? (curlevel - destlevel) : (destlevel - curlevel);
          if ( ramptime > diff ) {
            dx = 1;
            tack = ramptime / diff;
          } else {
            tack = 1;
            dx = uint8_t(diff / (ramptime > 0 ? ramptime : 1));
          }
        }
        virtual void trigger (AlarmClock& clock) {
          uint8_t curlevel = sm.status();
          if ( sm.status() != destlevel ) {
            if ( curlevel > destlevel ) {
              uint8_t rest = curlevel - destlevel;
              sm.updateLevel( curlevel - (rest < dx ? rest : dx));
            } else {
              uint8_t rest = destlevel - curlevel;
              sm.updateLevel( curlevel + (rest < dx ? rest : dx));
            }
          }
          if ( sm.status() == destlevel ) {
            uint8_t next = sm.getNextState();
            if ( delay == 0 && lst.valid() == true ) {
              delay = sm.getDelayForState(next, lst);
            }
            sm.setState(next, delay, lst);
          } else {
            set(tack);
            clock.add(*this);
          }
        }
    };

    void updateLevel (uint8_t newlevel) {
      level = newlevel;
    }

    void updateState (uint8_t next) {
      if ( state != next ) { switchState(state, next); state = next; changed = true; }
    }

    void setState (uint8_t next, uint32_t delay, const DimmerPeerList& lst = DimmerPeerList(0), uint8_t deep = 0) {
      if ( next != AS_CM_JT_NONE && deep < 4) {
        sysclock.cancel(alarm);
        if (state != next) { updateState(next); }
        if ( state == AS_CM_JT_RAMPON || state == AS_CM_JT_RAMPOFF ) {
          alarm.init(state, lst);
          sysclock.add(alarm);
        } else {
          if (delay == DELAY_NO) {
            next = getNextState();
            delay = getDelayForState(next, lst);
            setState(next, delay, lst, ++deep);
          } else if (delay != DELAY_INFINITE) {
            alarm.list(lst);
            alarm.set(delay);
            sysclock.add(alarm);
          }
        }
      }
    }

  protected:
    uint8_t    state : 4;
    bool       changed : 1;
    bool       toggledimup : 1;
    bool       useLastOnLevel : 1;   // gesetzt von RGBLEDChannel je nach BUTTON_ON_BEHAVIOR
    uint8_t    level, lastonlevel;
    RampAlarm  alarm;

  public:
    DimmerStateMachine() : state(AS_CM_JT_NONE), changed(false), toggledimup(true), useLastOnLevel(false), level(0), lastonlevel(200), alarm(*this) {}

    void setUseLastOnLevel (bool v) { useLastOnLevel = v; }
    virtual ~DimmerStateMachine () {}

    virtual void switchState(__attribute__ ((unused)) uint8_t oldstate, uint8_t newstate) {
      if ( newstate == AS_CM_JT_ON ) { lastonlevel = level; }
    }

    void jumpToTarget(const DimmerPeerList& lst) {
      uint8_t next = getJumpTarget(state, lst);
      if ( next != AS_CM_JT_NONE ) { setState(next, getDelayForState(next, lst), lst); }
    }

    void toggleState () {
      if ( state == AS_CM_JT_OFF ) setLevel(lastonlevel, 5, 0xffff);
      else setLevel(0, 5, 0xffff);
    }

    uint8_t getNextState () {
      switch ( state ) {
        case AS_CM_JT_ONDELAY:  return AS_CM_JT_RAMPON;
        case AS_CM_JT_RAMPON:   return AS_CM_JT_ON;
        case AS_CM_JT_ON:       return AS_CM_JT_OFFDELAY;
        case AS_CM_JT_OFFDELAY: return AS_CM_JT_RAMPOFF;
        case AS_CM_JT_RAMPOFF:  return AS_CM_JT_OFF;
        case AS_CM_JT_OFF:      return AS_CM_JT_ONDELAY;
      }
      return AS_CM_JT_NONE;
    }

    uint8_t getJumpTarget(uint8_t stat, const DimmerPeerList& lst) const {
      switch ( stat ) {
        case AS_CM_JT_ONDELAY:  return lst.jtDlyOn();
        case AS_CM_JT_RAMPON:   return lst.jtRampOn();
        case AS_CM_JT_ON:       return lst.jtOn();
        case AS_CM_JT_OFFDELAY: return lst.jtDlyOff();
        case AS_CM_JT_RAMPOFF:  return lst.jtRampOff();
        case AS_CM_JT_OFF:      return lst.jtOff();
      }
      return AS_CM_JT_NONE;
    }

    uint8_t getConditionForState(uint8_t stat, const DimmerPeerList& lst) const {
      switch ( stat ) {
        case AS_CM_JT_ONDELAY:  return lst.ctDlyOn();
        case AS_CM_JT_RAMPON:   return lst.ctRampOn();
        case AS_CM_JT_ON:       return lst.ctOn();
        case AS_CM_JT_OFFDELAY: return lst.ctDlyOff();
        case AS_CM_JT_RAMPOFF:  return lst.ctRampOff();
        case AS_CM_JT_OFF:      return lst.ctOff();
      }
      return AS_CM_CT_X_GE_COND_VALUE_LO;
    }

    uint32_t getDelayForState(uint8_t stat, const DimmerPeerList& lst) const {
      if ( lst.valid() == false ) return getDefaultDelay(stat);
      uint8_t value = 0;
      switch ( stat ) {
        case AS_CM_JT_ONDELAY:  value = lst.onDly(); break;
        case AS_CM_JT_RAMPON:   value = lst.rampOnTime(); break;
        case AS_CM_JT_ON:       value = lst.onTime(); break;
        case AS_CM_JT_OFFDELAY: value = lst.offDly(); break;
        case AS_CM_JT_RAMPOFF:  value = lst.rampOffTime(); break;
        case AS_CM_JT_OFF:      value = lst.offTime(); break;
      }
      return AskSinBase::byteTimeCvt(value);
    }

    uint32_t getDefaultDelay(uint8_t stat) const {
      switch ( stat ) {
        case AS_CM_JT_ON:
        case AS_CM_JT_OFF:      return DELAY_INFINITE;
        case AS_CM_JT_RAMPON:
        case AS_CM_JT_RAMPOFF:  return decis2ticks(5);
      }
      return DELAY_NO;
    }

    bool delayActive () const { return sysclock.get(alarm) > 0; }

    void dimUp (const DimmerPeerList& lst) {
      uint8_t dx = lst.dimStep();
      uint8_t newlevel = level + dx;
      if ( newlevel > lst.dimMaxLevel() ) newlevel = lst.dimMaxLevel();
      updateState(AS_CM_JT_RAMPON);
      updateLevel(newlevel);
      updateState(AS_CM_JT_ON);
    }

    void dimDown (const DimmerPeerList& lst) {
      uint8_t dx = lst.dimStep();
      uint8_t newlevel = level - (dx < level ? dx : level);
      if ( newlevel < lst.dimMinLevel() ) newlevel = lst.dimMinLevel();
      updateState(newlevel > lst.onMinLevel() ? AS_CM_JT_RAMPON : AS_CM_JT_RAMPOFF);
      updateLevel(newlevel);
      updateState(newlevel > lst.onMinLevel() ? AS_CM_JT_ON : AS_CM_JT_OFF);
    }

    void remote (const DimmerPeerList& lst, uint8_t counter) {
      switch (lst.actionType()) {
        case AS_CM_ACTIONTYPE_JUMP_TO_TARGET:           jumpToTarget(lst); break;
        case AS_CM_ACTIONTYPE_TOGGLE_TO_COUNTER:
        case AS_CM_ACTIONTYPE_TOGGLE_INVERSE_TO_COUNTER:
          setState((counter & 0x01) == 0x01 ? AS_CM_JT_RAMPON : AS_CM_JT_RAMPOFF, DELAY_INFINITE, lst); break;
        case AS_CM_ACTIONTYPE_UPDIM:                    dimUp(lst); break;
        case AS_CM_ACTIONTYPE_DOWNDIM:                  dimDown(lst); break;
        case AS_CM_ACTIONTYPE_TOGGLEDIM:
          if ( toggledimup == true ) dimUp(lst); else dimDown(lst);
          toggledimup = ! toggledimup; break;
        case AS_CM_ACTIONTYPE_TOGGLEDIM_TO_COUNTER:
          (counter & 0x01) == 0x01 ? dimUp(lst) : dimDown(lst); break;
        case AS_CM_ACTIONTYPE_TOGGLEDIM_TO_COUNTER_INVERSE:
          (counter & 0x01) == 0x00 ? dimUp(lst) : dimDown(lst); break;
      }
    }

    void sensor (const DimmerPeerList& lst, uint8_t counter, uint8_t value) {
      uint8_t cond = getConditionForState(state, lst);
      bool doit = false;
      switch ( cond ) {
        case AS_CM_CT_X_GE_COND_VALUE_LO:                          doit = (value >= lst.ctValLo()); break;
        case AS_CM_CT_X_GE_COND_VALUE_HI:                          doit = (value >= lst.ctValHi()); break;
        case AS_CM_CT_X_LT_COND_VALUE_LO:                          doit = (value < lst.ctValLo()); break;
        case AS_CM_CT_X_LT_COND_VALUE_HI:                          doit = (value < lst.ctValHi()); break;
        case AS_CM_CT_COND_VALUE_LO_LE_X_LT_COND_VALUE_HI:         doit = ((lst.ctValLo() <= value) && (value < lst.ctValHi())); break;
        case AS_CM_CT_X_LT_COND_VALUE_LO_OR_X_GE_COND_VALUE_HI:    doit = ((value < lst.ctValLo()) || (value >= lst.ctValHi())); break;
      }
      if ( doit == true ) remote(lst, counter);
    }

    void setLevel (uint8_t level, uint16_t ramp, uint16_t delay) {
      if ( ramp == 0 ) {
        alarm.destlevel = level;
        updateLevel(level);
        setState(level == 0 ? AS_CM_JT_OFF : AS_CM_JT_ON, AskSinBase::intTimeCvt(delay));
      } else {
        sysclock.cancel(alarm);
        alarm.init(AskSinBase::intTimeCvt(ramp), level, AskSinBase::intTimeCvt(delay));
        sysclock.add(alarm);
      }
    }

    uint8_t status () const { return level; }

    uint8_t flags () const {
      uint8_t f = delayActive() ? 0x40 : 0x00;
      if ( alarm.destlevel < level)      f |= AS_CM_EXTSTATE_DOWN;
      else if ( alarm.destlevel > level) f |= AS_CM_EXTSTATE_UP;
      return f;
    }
};

static uint8_t physical(0);
static uint8_t brightness(0);          // Ch1-Zielwert
static uint8_t currentProgram(0);      // Ch3
static uint8_t currentColor(0);        // Ch2
static uint8_t dwBrightnessTarget(0);  // Ch4-Zielwert
static uint8_t dwColor(0);             // Ch5

template <class HalType, int PeerCount, class List0Type>
class RGBLEDChannel : public Channel<HalType, DimmerList1, DimmerList3, EmptyList, PeerCount, List0Type>, public DimmerStateMachine {

    uint8_t lastmsgcnt;

  protected:
    typedef Channel<HalType, DimmerList1, DimmerList3, EmptyList, PeerCount, List0Type> BaseChannel;

  public:
    RGBLEDChannel () : BaseChannel(), lastmsgcnt(0xff) {}
    virtual ~RGBLEDChannel() {}

    void setup(Device<HalType, List0Type>* dev, uint8_t number, uint16_t addr) {
      BaseChannel::setup(dev, number, addr);
    }

    bool changed () const     { return DimmerStateMachine::changed; }
    void changed (bool c)     { DimmerStateMachine::changed = c; }

    // True wenn der angegebene Peer bereits in der Peer-Liste dieses Kanals steht.
    bool hasPeer (const Peer& p) const {
      for ( uint8_t i = 0; i < this->peers(); ++i ) {
        if ( this->peerat(i) == p ) return true;
      }
      return false;
    }

    void patchStatus (Message& msg) {
      switch (this->number()) {
        case 1: if ( msg.length() == 0x0e ) { msg.length(0x0f); msg.data()[3] = physical; } break;
        case 2: if ( msg.length() == 0x0e ) { msg.data()[0] = currentColor; } break;
        case 3: if ( msg.length() == 0x0e ) { msg.data()[0] = currentProgram; } break;
        case 4: if ( msg.length() == 0x0e ) { msg.length(0x0f); msg.data()[3] = physical; } break;
        case 5: if ( msg.length() == 0x0e ) { msg.data()[0] = dwColor; } break;
      }
    }

    bool process (const Message& msg) { return true; }

    bool process (const ActionSetMsg& msg) {
      switch (this->number()) {
        case 1:
          brightness = msg.value();
          setLevel( msg.value(), msg.ramp(), msg.delay() );
          break;
        case 2:
          currentColor = msg.value();
          // keine Ramp/Delay-Logik fuer Farbe -- sofort uebernehmen
          setLevel( msg.value(), 0, 0 );
          break;
        case 3:
          currentProgram = msg.value();
          setLevel( msg.value(), 0, 0 );
          break;
        case 4:
          dwBrightnessTarget = msg.value();
          setLevel( msg.value(), msg.ramp(), msg.delay() );
          break;
        case 5:
          dwColor = msg.value();
          setLevel( msg.value(), 0, 0 );
          break;
      }
      return true;
    }

    bool process (const RemoteEventMsg& msg) {
      bool lg = msg.isLong();
      Peer p(msg.peer());
      uint8_t cnt = msg.counter();
      typename BaseChannel::List3 l3 = BaseChannel::getList3(p);
      if ( l3.valid() == true ) {
        typename BaseChannel::List3::PeerList pl = lg ? l3.lg() : l3.sh();
        if ( cnt != lastmsgcnt || (lg == true && pl.multiExec() == true) ) {
          lastmsgcnt = cnt;
          // BUTTON_ON_BEHAVIOR nur fuer Helligkeitskanaele (Ch1 RGB, Ch4 DW) auswerten.
          // 0 = LAST_STATE (letzten ON-Wert wiederherstellen), 1 = ON_LEVEL_FULL (peer onLevel verwenden)
          uint8_t num = this->number();
          if ( num == 1 || num == 4 ) {
            this->setUseLastOnLevel( this->getList1().buttonOnBehavior() == 0 );
          } else {
            this->setUseLastOnLevel(false);
          }
          remote(pl, cnt);
        }
        return true;
      }
      return false;
    }

    bool process (const SensorEventMsg & msg) {
      bool lg = msg.isLong();
      Peer p(msg.peer());
      uint8_t cnt = msg.counter();
      uint8_t value = msg.value();
      typename BaseChannel::List3 l3 = BaseChannel::getList3(p);
      if ( l3.valid() == true ) {
        typename BaseChannel::List3::PeerList pl = lg ? l3.lg() : l3.sh();
        sensor(pl, cnt, value);
        return true;
      }
      return false;
    }
};


template<class HalType, class ChannelType, int ChannelCount, class List0Type>
class RGBDWDevice : public MultiChannelDevice<HalType, ChannelType, ChannelCount, List0Type> {

    bool firstInit;

  public:
    typedef MultiChannelDevice<HalType, ChannelType, ChannelCount, List0Type> DeviceType;

    RGBDWDevice (const DeviceInfo& info, uint16_t addr) : DeviceType(info, addr), firstInit(false) {}
    virtual ~RGBDWDevice () {}

    bool isFirstInit () const { return firstInit; }

    // Hinweis: MultiChannelDevice::firstinit() ist NICHT virtual -- ein Override hier
    // wuerde von init() nicht aufgerufen. Stattdessen den bool-Return von init() abfangen.

    virtual void configChanged () {
      DeviceType::configChanged();
      pinMode(PWM_R_PIN,  OUTPUT);
      pinMode(PWM_G_PIN,  OUTPUT);
      pinMode(PWM_B_PIN,  OUTPUT);
      pinMode(PWM_WW_PIN, OUTPUT);
      pinMode(PWM_CW_PIN, OUTPUT);
      analogWrite(PWM_R_PIN,  0);
      analogWrite(PWM_G_PIN,  0);
      analogWrite(PWM_B_PIN,  0);
      analogWrite(PWM_WW_PIN, 0);
      analogWrite(PWM_CW_PIN, 0);
    }

    bool init (HalType& hal) {
      bool first = DeviceType::init(hal);
      firstInit = first;
      if ( first ) {
        // Beim First-Init: Ch1 als logic-OR (Helligkeit), Ch2..N inaktiv
        DeviceType::channel(1).getList1().logicCombination(LOGIC_OR);
        for ( uint8_t i = 2; i <= DeviceType::channels(); ++i ) {
          DeviceType::channel(i).getList1().logicCombination(LOGIC_INACTIVE);
        }
      }
      DeviceType::channel(1).setLevel(0, 0, 0xffff);
      DeviceType::channel(2).setLevel(0, 0, 0xffff);
      DeviceType::channel(3).setLevel(0, 0, 0xffff);
      DeviceType::channel(4).setLevel(0, 0, 0xffff);
      DeviceType::channel(5).setLevel(0, 0, 0xffff);
      return first;
    }

    // Wird in loop() jeden Tick aufgerufen. Liest die aktuellen (geramten) Levels
    // aller Kanaele und schreibt R/G/B/WW/CW auf die PWM-Pins.
    bool handleLED() {
      uint16_t rgbLevel = DeviceType::channel(1).status();           // 0..200
      uint16_t rgbBright = (rgbLevel * 1275L) / 1000;                // 0..255
      if (rgbBright > 255) rgbBright = 255;

      uint8_t  prog = DeviceType::channel(3).status();
      uint8_t  col  = DeviceType::channel(2).status();
      uint8_t  r, g, b;
      if (prog == 0) {
        hsv2rgb((col * 1275L) / 1000, (col < 200) ? 255 : 0, 255, r, g, b);
      } else {
        switch (prog) {
          case 1: RGBProgramRainbow(SLOW_PROGRAM_TIMER,   rgbBright); break;
          case 2: RGBProgramRainbow(NORMAL_PROGRAM_TIMER, rgbBright); break;
          case 3: RGBProgramRainbow(FAST_PROGRAM_TIMER,   rgbBright); break;
          case 4: RGBProgramFire(rgbBright);          break;
          case 5: RGBProgramWaterfall(rgbBright);     break;
          case 6: RGBProgramTVSimulation(rgbBright);  break;
          default: progR = progG = progB = 0; break;
        }
        r = progR; g = progG; b = progB;
      }
      analogWrite(PWM_R_PIN, (uint16_t)r * rgbBright / 255);
      analogWrite(PWM_G_PIN, (uint16_t)g * rgbBright / 255);
      analogWrite(PWM_B_PIN, (uint16_t)b * rgbBright / 255);

      uint16_t dwLevel  = DeviceType::channel(4).status();           // 0..200
      uint16_t dwBright = (dwLevel * 1275L) / 1000;                  // 0..255
      if (dwBright > 255) dwBright = 255;
      uint16_t dwCol    = DeviceType::channel(5).status();           // 0..200, 0=warm, 200=kalt
      uint16_t coldRatio = (dwCol * 1275L) / 1000;                   // 0..255
      if (coldRatio > 255) coldRatio = 255;
      uint16_t warmRatio = 255 - coldRatio;
      analogWrite(PWM_WW_PIN, (uint16_t)dwBright * warmRatio / 255);
      analogWrite(PWM_CW_PIN, (uint16_t)dwBright * coldRatio / 255);
      return true;
    }
};

}

#endif
