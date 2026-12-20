// Christmas Sound-and-Light Maker
// D2 red, D3 yellow, D4 light-green, D5 blue
// D6 switch to GND, D8 passive buzzer

const unsigned long SPEED = 1200;
const byte BEEP_PERCENT = 60;
const unsigned long REPEAT_PAUSE = 300;

const byte SWITCH_PIN = 6;
const byte BUZZER_PIN = 8;
const byte ledPins[] = {2, 3, 4, 5};

#define REST    0
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_FS4 370
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523
#define NOTE_D5 587
#define NOTE_E5 659

struct NoteEvent {
  int pitch;
  byte divisor;
};

const NoteEvent song[] = {
  // Dashing through the snow
  {NOTE_D4, 4}, {NOTE_B4, 4}, {NOTE_A4, 4}, {NOTE_G4, 4}, {NOTE_D4, 2}, {REST, 8},

  // In a one-horse open sleigh
  {NOTE_D4, 4}, {NOTE_D4, 4}, {NOTE_D4, 4}, {NOTE_B4, 4},
  {NOTE_A4, 4}, {NOTE_G4, 4}, {NOTE_E4, 2}, {REST, 8},

  // O'er the fields we go
  {NOTE_E4, 4}, {NOTE_C5, 4}, {NOTE_B4, 4},
  {NOTE_A4, 4}, {NOTE_FS4, 2}, {REST, 8},

  // Laughing all the way
  {NOTE_D5, 4}, {NOTE_D5, 4}, {NOTE_C5, 4},
  {NOTE_A4, 4}, {NOTE_B4, 2}, {REST, 8},

  // Bells on bobtails ring
  {NOTE_D4, 4}, {NOTE_B4, 4}, {NOTE_A4, 4},
  {NOTE_G4, 4}, {NOTE_D4, 2}, {REST, 8},

  // Making spirits bright
  {NOTE_D4, 4}, {NOTE_D4, 4}, {NOTE_D4, 4}, {NOTE_B4, 4},
  {NOTE_A4, 4}, {NOTE_G4, 4}, {NOTE_E4, 2}, {REST, 8},

  // What fun it is to ride and sing
  {NOTE_E4, 4}, {NOTE_C5, 4}, {NOTE_B4, 4}, {NOTE_A4, 2}, {REST, 8},

  // A sleighing song tonight
  {NOTE_D5, 4}, {NOTE_D5, 4}, {NOTE_D5, 4}, {NOTE_D5, 4},
  {NOTE_E5, 4}, {NOTE_D5, 4}, {NOTE_C5, 4},
  {NOTE_A4, 4}, {NOTE_G4, 4}, {NOTE_D4, 2}, {REST, 4},

  // Jingle bells, jingle bells
  {NOTE_B4, 4}, {NOTE_B4, 4}, {NOTE_B4, 2}, {REST, 8},
  {NOTE_B4, 4}, {NOTE_B4, 4}, {NOTE_B4, 2}, {REST, 8},

  // Jingle all the way
  {NOTE_B4, 4}, {NOTE_D5, 4}, {NOTE_G4, 4},
  {NOTE_A4, 4}, {NOTE_B4, 2}, {REST, 8},

  // Oh, what fun it is to ride
  {NOTE_C5, 4}, {NOTE_C5, 4}, {NOTE_C5, 4},
  {NOTE_C5, 4}, {NOTE_C5, 4}, {NOTE_B4, 4}, {NOTE_B4, 2},

  // In a one-horse open sleigh, hey!
  {NOTE_B4, 4}, {NOTE_B4, 4}, {NOTE_B4, 4},
  {NOTE_A4, 4}, {NOTE_A4, 4}, {NOTE_B4, 4},
  {NOTE_A4, 2}, {NOTE_D5, 2}
};

const byte SONG_LENGTH = sizeof(song) / sizeof(song[0]);
const byte CHORUS_START = 55;

byte songIndex = 0;
unsigned long eventStartedAt = 0;
bool eventActive = false;
bool inRepeatPause = false;
bool isPlaying = false;
bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;

const unsigned long DEBOUNCE_DELAY = 35;

void allOff() {
  noTone(BUZZER_PIN);

  for (byte i = 0; i < 4; i++) {
    digitalWrite(ledPins[i], LOW);
  }
}

void resetSong() {
  allOff();
  songIndex = 0; // Starts at Dashing through the snow
  eventActive = false;
  inRepeatPause = false;
}

void startEvent() {
  unsigned long length = SPEED / song[songIndex].divisor;

  if (song[songIndex].pitch == REST) {
    allOff();
  } else {
    byte activeLight = songIndex % 4;

    for (byte i = 0; i < 4; i++) {
      digitalWrite(ledPins[i], i == activeLight ? HIGH : LOW);
    }

    tone(BUZZER_PIN, song[songIndex].pitch,
         length * BEEP_PERCENT / 100);
  }

  eventStartedAt = millis();
  eventActive = true;
}
void updateButton() {
  bool reading = digitalRead(SWITCH_PIN);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime > DEBOUNCE_DELAY) {
    if (reading != stableButtonState) {
      stableButtonState = reading;

      if (stableButtonState == LOW) {
        isPlaying = !isPlaying;

        if (!isPlaying) {
          resetSong();
        }
      }
    }
  }

  lastButtonReading = reading;
}
void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  for (byte i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  resetSong();
}
void loop() {
 updateButton();

if (!isPlaying) {
  allOff();
  return;
}

  unsigned long now = millis();

  if (inRepeatPause) {
    if (now - eventStartedAt >= REPEAT_PAUSE) {
      songIndex = CHORUS_START; // Repeat Jingle Bells only
      eventActive = false;
      inRepeatPause = false;
    }
    return;
  }

  if (!eventActive) {
    startEvent();
    return;
  }

  unsigned long eventLength = SPEED / song[songIndex].divisor;

  if (now - eventStartedAt >= eventLength) {
    allOff();
    songIndex++;
    eventActive = false;

    if (songIndex >= SONG_LENGTH) {
      inRepeatPause = true;
      eventStartedAt = now;
    }
  }
}