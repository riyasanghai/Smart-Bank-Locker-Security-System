
FINAL FINAL CODE

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include "HX711.h"

// ------------------ HX711 Load Cell ------------------
#define DOUT A1
#define SCK  A0
HX711 scale;

// ------------------ LCD ------------------
#define I2C_ADDR 0x27
LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);

// ------------------ KEYPAD ------------------
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ------------------ OTHER SENSORS ------------------
int Vibration_signal = 11;
int IRSensor = 13;
int SoundSensor = A3;
#define BUZZER_PIN 10

// ------------------ VARIABLES ------------------
String inputString = "";
float enteredWeight = 0.0;
float currentWeight = 0.0;
unsigned long lastAlertTime = 0;
bool alertShown = false;
int soundThreshold = 100;

// ------------------ NOTES for SIREN ------------------
#define NOTE_A4 440
#define NOTE_C5 523
#define NOTE_G4 392
#define NOTE_B4 494

int melody[] = {
  NOTE_A4, NOTE_C5, NOTE_A4, NOTE_C5,
  NOTE_G4, NOTE_B4, NOTE_G4, NOTE_B4
};

int noteDurations[] = { 8,8,8,8,8,8,8,8 };

// ------------------ FUNCTIONS ------------------
void showInputScreen() {
  lcd.clear();
  lcd.print("Enter weight(g):");
  lcd.setCursor(0, 1);
  lcd.print("Press D to save");
}

// Siren function — loud and repeating
void playSiren() {
  for (int repeat = 0; repeat < 6; repeat++) { // longer siren
    for (int thisNote = 0; thisNote < 8; thisNote++) {
      int noteDuration = 1000 / noteDurations[thisNote];
      tone(BUZZER_PIN, melody[thisNote], noteDuration);
      delay(noteDuration * 1.3);
      noTone(BUZZER_PIN);
    }
  }
}

// ------------------ SETUP ------------------
void setup() {
  Serial.begin(38400);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.print("Gold Locker System");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  showInputScreen();

  pinMode(Vibration_signal, INPUT);
  pinMode(IRSensor, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  scale.begin(DOUT, SCK);
  scale.set_scale(-434);
  scale.tare();

  Serial.println("System Initialized!");
}

// ------------------ LOOP ------------------
void loop() {
  char key = keypad.getKey();

  // ---------- KEYPAD INPUT ----------
  if (key) {
    Serial.print("Key Pressed: ");
    Serial.println(key);

    if (key >= '0' && key <= '9') {
      if (inputString.length() < 5) {
        inputString += key;
        lcd.setCursor(0, 1);
        lcd.print("                ");
        lcd.setCursor(0, 1);
        lcd.print(inputString);
      }
    } 
    else if (key == '#') {
      inputString = "";
      lcd.setCursor(0, 1);
      lcd.print("                ");
      Serial.println("Input cleared");
    } 
    else if (key == 'D') {
      if (inputString.length() > 0) {
        enteredWeight = inputString.toFloat();
        lcd.clear();
        lcd.print("Entered:");
        lcd.setCursor(0, 1);
        lcd.print(enteredWeight);
        lcd.print(" g");
        delay(1500);
        lcd.clear();
        lcd.print("Verifying...");
        delay(1000);
        inputString = "";
      }
    }
  }

  // ---------- READ LOAD CELL ----------
  currentWeight = -scale.get_units(10);
  Serial.print("Weight (g): ");
  Serial.println(currentWeight, 1);

  int vibState = digitalRead(Vibration_signal);
  int irState = digitalRead(IRSensor);
  int soundVal = analogRead(SoundSensor);

  // -------- SOUND DETECTION --------
  bool soundDetected = soundVal > soundThreshold;

  Serial.print("Vibration: "); Serial.println(vibState == 1 ? "Detected" : "No vibration");
  Serial.print("IR Sensor: "); Serial.println(irState == 1 ? "Detected" : "No motion");
  Serial.print("Sound Level: "); 
  Serial.print(soundVal);
  Serial.print("  |  ");
  Serial.println(soundDetected ? "Sound Detected" : "No Sound");
  Serial.println("--------------------------------");

  // ---------- THEFT DETECTION ----------
  if (enteredWeight > 0) {
    if (currentWeight < (enteredWeight)) {
      lcd.clear();
      lcd.print("THEFT DETECTED!");
      lcd.setCursor(0, 1);
      lcd.print("Check Locker!");
      Serial.println("🚨 Theft detected! Playing siren...");
      playSiren();  // 🔊 Play loud siren ONLY for theft
      lastAlertTime = millis();
      alertShown = true;
    } 
    else {
      lcd.clear();
      lcd.print("Weight OK");
      lastAlertTime = millis();
      alertShown = true;
    }
  }

  // ---------- AUTO RETURN TO INPUT ----------
  if (alertShown && millis() - lastAlertTime > 4000) {
    showInputScreen();
    enteredWeight = 0;
    alertShown = false;
  }

  delay(200);
}