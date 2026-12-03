
#include <LiquidCrystal.h>

const int trigPin = 2;
const int echoPin = 3;

const int greenLED = 4;
const int yellowLED = 5;
const int redLED = 6;
const int buzzerPin = 7;

LiquidCrystal lcd(8, 9, 10, 11, 12, 13);

const float SAFE_DISTANCE = 100.0;
const float CAUTION_DISTANCE = 50.0;
const float CRITICAL_DISTANCE = 20.0;

enum ParkingState {
  SAFE,
  CAUTION,
  WARNING,
  CRITICAL,
  NO_ECHO
};

ParkingState currentState = NO_ECHO;

unsigned long previousBeepTime = 0;
unsigned long previousMeasureTime = 0;

bool buzzerOn = false;

// Distance measurement
float measureDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration =
    pulseIn(echoPin, HIGH, 30000UL);

  if (duration == 0) {
    return -1;
  }

  return (duration * 0.0343) / 2.0;
}

// Distance classification
ParkingState classifyDistance(float distance) {

  if (distance < 0) return NO_ECHO;
  if (distance <= CRITICAL_DISTANCE) return CRITICAL;
  if (distance <= CAUTION_DISTANCE) return WARNING;
  if (distance <= SAFE_DISTANCE) return CAUTION;

  return SAFE;
}

// LED control
void controlLEDs(ParkingState state) {

  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);

  if (state == SAFE) {
    digitalWrite(greenLED, HIGH);
  }
  else if (state == CAUTION) {
    digitalWrite(yellowLED, HIGH);
  }
  else if (state == WARNING || state == CRITICAL) {
    digitalWrite(redLED, HIGH);
  }
}

// Buzzer control
void controlBuzzer(ParkingState state) {

  unsigned long now = millis();

  if (state == CRITICAL) {
    tone(buzzerPin, 2000);
    buzzerOn = true;
    return;
  }

  if (state == WARNING || state == CAUTION) {

    unsigned long interval;

    if (state == WARNING) {
      interval = buzzerOn ? 100 : 150;
    } else {
      interval = buzzerOn ? 100 : 700;
    }

    if (now - previousBeepTime >= interval) {

      buzzerOn = !buzzerOn;
      previousBeepTime = now;

      if (buzzerOn) {
        tone(buzzerPin, 1500);
      } else {
        noTone(buzzerPin);
      }
    }

    return;
  }

  noTone(buzzerPin);
  buzzerOn = false;
}

// LCD display
void displayLCD(float distance, ParkingState state) {

  lcd.setCursor(0, 0);

  if (state == NO_ECHO) {
    lcd.print("Dist: No Echo    ");
    lcd.setCursor(0, 1);
    lcd.print("Sensor checking  ");
    return;
  }

  lcd.print("Dist: ");
  lcd.print(distance, 1);
  lcd.print(" cm   ");

  lcd.setCursor(0, 1);

  switch (state) {

    case SAFE:
      lcd.print("Status: SAFE     ");
      break;

    case CAUTION:
      lcd.print("Status: CAUTION  ");
      break;

    case WARNING:
      lcd.print("Status: WARNING  ");
      break;

    case CRITICAL:
      lcd.print("STOP! TOO CLOSE  ");
      break;

    default:
      lcd.print("Sensor checking  ");
      break;
  }
}

// SETUP FUNCTION
void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(buzzerPin, OUTPUT);

  lcd.begin(16, 2);
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");

  lcd.setCursor(0, 1);
  lcd.print("ATmega328P");

  Serial.begin(9600);

  delay(1200);
  lcd.clear();
}

// MAIN LOOP
void loop() {

  unsigned long now = millis();

  if (now - previousMeasureTime >= 100) {

    previousMeasureTime = now;

    float distance = measureDistance();

    currentState = classifyDistance(distance);

    controlLEDs(currentState);
    displayLCD(distance, currentState);

    Serial.print("Distance: ");
    Serial.println(distance);
  }

  controlBuzzer(currentState);
}
