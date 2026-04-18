const byte NUM_CH = 8;

const byte switchPins[NUM_CH] = {2, 3, 4, 5, 6, 7, 8, 9};
const byte relayPins[NUM_CH]  = {10, 11, 12, 13, A0, A1, A2, A3};

const unsigned long TOTAL_TIME = 5000;
const unsigned long SHOW_TIME  = 3000;
const unsigned long DEBOUNCE_MS = 40;

const unsigned long PHASE1_TIME = 900;
const unsigned long PHASE2_TIME = 1800;

int activeChannel = -1;
unsigned long activeStart = 0;

bool rawLast[NUM_CH];
bool stableState[NUM_CH];
unsigned long lastChangeTime[NUM_CH];

void allLampsOff() {
  for (byte i = 0; i < NUM_CH; i++) {
    digitalWrite(relayPins[i], HIGH);
  }
}

void lampOn(byte index) {
  digitalWrite(relayPins[index], LOW);
}

void lampOff(byte index) {
  digitalWrite(relayPins[index], HIGH);
}

void setOnlyOneLamp(byte index) {
  for (byte i = 0; i < NUM_CH; i++) {
    lampOff(i);
  }
  lampOn(index);
}

void setPair(byte a, byte b) {
  allLampsOff();
  lampOn(a);
  lampOn(b);
}

void setup() {
  for (byte i = 0; i < NUM_CH; i++) {
    pinMode(switchPins[i], INPUT_PULLUP);
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], HIGH);

    rawLast[i] = digitalRead(switchPins[i]);
    stableState[i] = rawLast[i];
    lastChangeTime[i] = millis();
  }
}

void handleButtons() {
  unsigned long now = millis();

  for (byte i = 0; i < NUM_CH; i++) {
    bool raw = digitalRead(switchPins[i]);

    if (raw != rawLast[i]) {
      rawLast[i] = raw;
      lastChangeTime[i] = now;
    }

    if ((now - lastChangeTime[i]) > DEBOUNCE_MS && raw != stableState[i]) {
      stableState[i] = raw;

      if (stableState[i] == LOW && activeChannel == -1) {
        activeChannel = i;
        activeStart = now;
      }
    }
  }
}

void theatricalShow(unsigned long elapsed) {
  if (elapsed < PHASE1_TIME) {
    byte step = (elapsed / 120) % NUM_CH;
    byte mirror = NUM_CH - 1 - step;
    setPair(step, mirror);
    return;
  }

  if (elapsed < PHASE2_TIME) {
    byte step = (elapsed - PHASE1_TIME) / 90;
    switch (step % 4) {
      case 0:
        setPair(0, 7);
        break;
      case 1:
        setPair(1, 6);
        break;
      case 2:
        setPair(2, 5);
        break;
      default:
        setPair(3, 4);
        break;
    }
    return;
  }

  byte burst = ((elapsed - PHASE2_TIME) / 100) % 8;
  allLampsOff();
  for (byte i = 0; i <= burst; i++) {
    lampOn(i);
  }
}

void loop() {
  handleButtons();

  unsigned long now = millis();

  if (activeChannel >= 0) {
    unsigned long elapsed = now - activeStart;

    if (elapsed < SHOW_TIME) {
      theatricalShow(elapsed);
    } else if (elapsed < TOTAL_TIME) {
      setOnlyOneLamp(activeChannel);
    } else {
      allLampsOff();
      activeChannel = -1;
    }
  } else {
    allLampsOff();
  }
}
