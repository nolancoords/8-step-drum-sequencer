#include <Arduino.h>

const int select_instrument = 2;
const int shift_right       = 3;
const int shift_left        = 4;
const int place             = 5;
const int playPin           = A0;  
const int speakerPin        = A5;
const int instrLedPin       = A1;  

const int ledPins[8] = {6, 7, 8, 9, 10, 11, 12, 13};

int tracks[4][8] = {
  {0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0}
};

int  cursorStep       = 0;
int  cursorInstrument = 0;
int  playStep         = 0;
bool isPlaying        = false;  

bool lastSelectState = HIGH;
bool lastRightState  = HIGH;
bool lastLeftState   = HIGH;
bool lastPlaceState  = HIGH;
bool lastPlayState   = HIGH;    

unsigned long lastDebounce = 0;
const unsigned long DEBOUNCE_MS = 50;

unsigned long lastStepTime = 0;
const unsigned long STEP_MS = 200;


void updateInstrLed(unsigned long now) {
  bool state;
  switch (cursorInstrument) {
    case 0: state = true;                  break;  // solid
    case 1: state = (now / 100)  % 2;     break;  // fast
    case 2: state = (now / 250)  % 2;     break;  // medium
    case 3: state = (now / 500)  % 2;     break;  // slow
    default: state = false;
  }
  digitalWrite(instrLedPin, state ? HIGH : LOW);
}
void playKick() {
  for (int f = 180; f > 60; f -= 6) { tone(speakerPin, f); delay(4); }
  noTone(speakerPin);
}

void playSnare() {
  for (int i = 0; i < 8; i++) { tone(speakerPin, random(200, 600)); delay(5); }
  noTone(speakerPin);
}

void playHihat() {
  tone(speakerPin, 800); delay(25); noTone(speakerPin);
}

void playClap() {
  for (int i = 0; i < 3; i++) {
    tone(speakerPin, random(300, 500)); delay(8);
    noTone(speakerPin); delay(3);
  }
}

void playTrack(int instrument) {
  switch (instrument) {
    case 0: playKick();  break;
    case 1: playSnare(); break;
    case 2: playHihat(); break;
    case 3: playClap();  break;
  }
}

void updateLEDs(bool blinkState) {
  for (int i = 0; i < 8; i++) {
    if (i == cursorStep) {
      digitalWrite(ledPins[i], blinkState ? HIGH : LOW);
    } else if (tracks[cursorInstrument][i]) {
      digitalWrite(ledPins[i], HIGH);
    } else {
      digitalWrite(ledPins[i], LOW);
    }
  }
}

void setup() {
  pinMode(select_instrument, INPUT_PULLUP);
  pinMode(shift_right,       INPUT_PULLUP);
  pinMode(shift_left,        INPUT_PULLUP);
  pinMode(place,             INPUT_PULLUP);
  pinMode(playPin,           INPUT_PULLUP);  // NEW

  pinMode(instrLedPin, OUTPUT);              // NEW
  digitalWrite(instrLedPin, LOW);

  for (int i = 0; i < 8; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void loop() {
  unsigned long now = millis();

  bool blinkState = (now / 250) % 2;
  updateLEDs(blinkState);
  updateInstrLed(now);  // NEW: drive the instrument indicator

  if (now - lastDebounce > DEBOUNCE_MS) {
    bool selState   = digitalRead(select_instrument);
    bool rightState = digitalRead(shift_right);
    bool leftState  = digitalRead(shift_left);
    bool placeState = digitalRead(place);
    bool playState  = digitalRead(playPin);  // NEW

    if (selState == LOW && lastSelectState == HIGH) {
      cursorInstrument = (cursorInstrument + 1) % 4;
    }
    if (rightState == LOW && lastRightState == HIGH) {
      cursorStep = (cursorStep + 1) % 8;
    }
    if (leftState == LOW && lastLeftState == HIGH) {
      cursorStep = (cursorStep + 7) % 8;
    }
    if (placeState == LOW && lastPlaceState == HIGH) {
      tracks[cursorInstrument][cursorStep] ^= 1;
    }

    if (playState == LOW && lastPlayState == HIGH) {
      isPlaying = !isPlaying;
      if (isPlaying) {
        playStep     = 0;
        lastStepTime = now;
      }
    }

    lastSelectState = selState;
    lastRightState  = rightState;
    lastLeftState   = leftState;
    lastPlaceState  = placeState;
    lastPlayState   = playState;  
    lastDebounce    = now;
  }

  if (isPlaying && now - lastStepTime >= STEP_MS) {
    lastStepTime = now;
    for (int t = 0; t < 4; t++) {
      if (tracks[t][playStep]) playTrack(t);
    }
    playStep = (playStep + 1) % 8;
  }
}
