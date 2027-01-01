/*
  NEW YEAR COUNTDOWN 2027
  Arduino Nano + SSD1309 OLED
  Made by Thomas Hung
  12/31/2026
*/

// ===================================
// LIBRARIES
// ===================================

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <DIYables_OLED_SSD1309.h>

// ===================================
// OLED
// ===================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C

DIYables_OLED_SSD1309 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);

// ===================================
// PIN CONFIGURATION
// ===================================

#define RGB_R A0
#define RGB_G A2
#define RGB_B A3

#define BUTTON_PIN A1
#define BUZZER_PIN 13

const int redLEDs[]    = {12, 8, 4};
const int yellowLEDs[] = {11, 7, 3};
const int greenLEDs[]  = {10, 6, 2};
const int blueLEDs[]   = {9, 5, 0};

const int allLedPins[] = {
  12, 8, 4,
  11, 7, 3,
  10, 6, 2,
  9, 5, 0
};

const int TOTAL_LEDS = 12;

// ===================================
// COUNTDOWN VARIABLES
// ===================================

unsigned long duration = 60;
unsigned long remaining = 60;

unsigned long startTime = 0;
unsigned long lastDisplay = 0;

bool running = false;
bool celebrating = false;

// ===================================
// BUTTON VARIABLES
// ===================================

const unsigned long debounceDelay = 25;
const unsigned long doublePressWindow = 350;
const unsigned long confirmHoldTime = 3000;

int lastRawButtonState = HIGH;
int stableButtonState = HIGH;

unsigned long lastRawChange = 0;
unsigned long pressStarted = 0;
unsigned long firstTapTime = 0;

bool pendingTap = false;
bool secondTapCandidate = false;
bool longHoldHandled = false;

// ===================================
// CELEBRATION VARIABLES
// ===================================

unsigned long lastFlash = 0;
unsigned long lastSound = 0;
unsigned long lastBeepRemaining = 9999;

int celebrationStep = 0;
int soundStep = 0;

bool celebrationState = false;

// ===================================
// LED FUNCTIONS
// ===================================

void setGroup(const int pins[], int count, bool state) {

  for (int i = 0; i < count; i++) {
    digitalWrite(pins[i], state ? HIGH : LOW);
  }
}

void allLEDs(bool state) {

  for (int i = 0; i < TOTAL_LEDS; i++) {
    digitalWrite(allLedPins[i], state ? HIGH : LOW);
  }
}

void setRGB(bool r, bool g, bool b) {

  digitalWrite(RGB_R, r);
  digitalWrite(RGB_G, g);
  digitalWrite(RGB_B, b);
}

void allOff() {

  allLEDs(false);
  setRGB(false, false, false);
}

// ===================================
// START COUNTDOWN
// ===================================

void startCountdown() {

  running = true;
  startTime = millis();

  pendingTap = false;
  secondTapCandidate = false;

  allOff();

  tone(BUZZER_PIN, 1500, 250);
}

// ===================================
// OLED DISPLAY
// ===================================

void showTime(unsigned long seconds, bool settingMode) {

  unsigned long hours = seconds / 3600;
  unsigned long minutes = (seconds % 3600) / 60;
  unsigned long secs = seconds % 60;

  display.clearDisplay();
  display.setTextColor(SSD1309_PIXEL_ON);

  display.setTextSize(1);
  display.setCursor(22, 3);
  display.print("NEW YEAR COUNTDOWN");

  display.setTextSize(2);
  display.setCursor(16, 20);

  if (hours < 10) display.print("0");
  display.print(hours);
  display.print(":");

  if (minutes < 10) display.print("0");
  display.print(minutes);
  display.print(":");

  if (secs < 10) display.print("0");
  display.print(secs);

  display.setTextSize(1);

  if (settingMode) {

    display.setCursor(16, 42);
    display.print("PRESS: +10 SEC");

    display.setCursor(10, 50);
    display.print("DOUBLE: -10 SEC");

    display.setCursor(10, 58);
    display.print("HOLD >3 SEC: START");

  } else {

    display.setCursor(25, 52);
    display.print("COUNTDOWN ACTIVE");

  }

  display.display();
}

void showCelebration() {

  display.clearDisplay();
  display.setTextColor(SSD1309_PIXEL_ON);

  display.setTextSize(2);
  display.setCursor(5, 8);
  display.print("HAPPY NEW");

  display.setCursor(30, 32);
  display.print("YEAR!");

  display.setTextSize(1);
  display.setCursor(20, 55);
  display.print("WELCOME 2027!");

  display.display();
}

// ===================================
// BUTTON CONTROL
// ===================================

void adjustTime() {

  unsigned long now = millis();

  int rawState = digitalRead(BUTTON_PIN);

  if (rawState != lastRawButtonState) {

    lastRawChange = now;
    lastRawButtonState = rawState;
  }

  // Debouncing
  if (now - lastRawChange >= debounceDelay &&
      rawState != stableButtonState) {

    stableButtonState = rawState;

    // BUTTON PRESSED
    if (stableButtonState == LOW) {

      pressStarted = now;
      longHoldHandled = false;

      secondTapCandidate =
        pendingTap &&
        (now - firstTapTime <= doublePressWindow);
    }

    // BUTTON RELEASED
    else {

      unsigned long heldTime = now - pressStarted;

      if (heldTime > confirmHoldTime) {

        if (!longHoldHandled) {
          startCountdown();
          longHoldHandled = true;
          return;
        }

      } else if (secondTapCandidate) {

        // DOUBLE PRESS: -10 SECONDS

        if (duration >= 20) {
          duration -= 10;
        }

        pendingTap = false;
        secondTapCandidate = false;

        tone(BUZZER_PIN, 600, 70);

      } else {

        if (pendingTap) {
          duration += 10;
        }

        pendingTap = true;
        firstTapTime = now;
      }

      secondTapCandidate = false;
    }
  }

  // HOLD MORE THAN 3 SECONDS
  if (stableButtonState == LOW &&
      !longHoldHandled &&
      now - pressStarted > confirmHoldTime) {

    longHoldHandled = true;
    startCountdown();
    return;
  }

  // SINGLE PRESS: +10 SECONDS
  if (stableButtonState == HIGH &&
      pendingTap &&
      now - firstTapTime > doublePressWindow) {

    duration += 10;
    pendingTap = false;

    tone(BUZZER_PIN, 1000, 60);
  }

  remaining = duration;
}

// ===================================
// COUNTDOWN LIGHTS
// ===================================

void countdownLights() {

  unsigned long now = millis();

  int phase = (now / 250) % 4;

  setGroup(redLEDs, 3, phase == 0);
  setGroup(yellowLEDs, 3, phase == 1);
  setGroup(greenLEDs, 3, phase == 2);
  setGroup(blueLEDs, 3, phase == 3);

  switch (phase) {

    case 0: setRGB(true, false, false); break;
    case 1: setRGB(false, true, false); break;
    case 2: setRGB(false, false, true); break;
    case 3: setRGB(true, true, true); break;
  }
}

// ===================================
// FINAL 10 SECONDS
// ===================================

void finalCountdown() {

  unsigned long now = millis();

  int phase = (now / 100) % 2;

  allLEDs(phase);

  setRGB(phase, phase, phase);

  if (remaining != lastBeepRemaining) {

    lastBeepRemaining = remaining;

    tone(BUZZER_PIN, 1000, 100);
  }
}

// ===================================
// NEW YEAR FANFARE
// ===================================

void playNewYearFanfare() {

  // Original celebratory melody
  const int notes[] = {
    523, 659, 784, 1047,
    784, 1047, 1175, 1319,
    1568
  };

  const int noteLengths[] = {
    180, 180, 180, 400,
    180, 180, 180, 250,
    900
  };

  static int noteIndex = 0;
  static unsigned long noteStarted = 0;
  static bool notePlaying = false;

  unsigned long now = millis();

  if (noteIndex >= 9) {
    noTone(BUZZER_PIN);
    return;
  }

  if (!notePlaying) {

    tone(BUZZER_PIN, notes[noteIndex],
         noteLengths[noteIndex]);

    noteStarted = now;
    notePlaying = true;

  } else if (now - noteStarted >=
             (unsigned long)noteLengths[noteIndex] + 30) {

    noteIndex++;
    notePlaying = false;
  }
}

// ===================================
// CHAOTIC LIGHT STORM
// ===================================

void celebrateNewYear() {

  unsigned long now = millis();

  // Rapid random flashes
  if (now - lastFlash >= (unsigned long)random(30, 110)) {

    lastFlash = now;

    // Start with all LEDs off
    allLEDs(false);

    // Random number of LEDs to illuminate
    int flashes = random(2, TOTAL_LEDS + 1);

    for (int i = 0; i < flashes; i++) {

      int selected = random(0, TOTAL_LEDS);

      digitalWrite(allLedPins[selected], HIGH);
    }

    // Random RGB color
    setRGB(
      random(0, 2),
      random(0, 2),
      random(0, 2)
    );

    // Occasionally create a full flash
    if (random(0, 8) == 0) {

      allLEDs(true);
      setRGB(true, true, true);
    }
  }

  // Keep the fanfare running
  playNewYearFanfare();
}

// ===================================
// SETUP
// ===================================

void setup() {

  // Regular LEDs
  for (int i = 0; i < TOTAL_LEDS; i++) {

    pinMode(allLedPins[i], OUTPUT);
    digitalWrite(allLedPins[i], LOW);
  }

  // RGB LED
  pinMode(RGB_R, OUTPUT);
  pinMode(RGB_G, OUTPUT);
  pinMode(RGB_B, OUTPUT);

  // Button
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);

  allOff();

  // Random generator
  randomSeed(analogRead(A6));

  // OLED
  display.begin(SSD1309_SWITCHCAPVCC, SCREEN_ADDRESS);
  display.clearDisplay();
  display.display();

  showTime(duration, true);
}

// ===================================
// MAIN LOOP
// ===================================

void loop() {

  unsigned long now = millis();

  // SETTING MODE
  if (!running && !celebrating) {

    adjustTime();

    if (!running) {

      remaining = duration;

      if (now - lastDisplay >= 200) {

        lastDisplay = now;

        showTime(remaining, true);
      }

      return;
    }
  }

  // COUNTDOWN MODE
  if (running) {

    unsigned long elapsed = (now - startTime) / 1000;

    if (elapsed >= duration) {

      running = false;
      celebrating = true;

      showCelebration();
      allOff();

      // Reset fanfare state
      celebrationStep = 0;

      return;
    }

    remaining = duration - elapsed;

    if (remaining <= 10) {
      finalCountdown();
    } else {
      countdownLights();
    }

    if (now - lastDisplay >= 200) {

      lastDisplay = now;

      showTime(remaining, false);
    }
  }

  // CELEBRATION MODE
  if (celebrating) {

    celebrateNewYear();
  }
}
