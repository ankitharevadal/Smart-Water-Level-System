#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define RELAY 7
#define TRIG  9
#define ECHO  10
#define FLOW  2
#define FLOAT 6
#define LED   5

#define PUMP_ON_DISTANCE  20
#define PUMP_OFF_DISTANCE 10

volatile int flowCount = 0;
float flowRate         = 0;
unsigned long lastFlowTime = 0;
unsigned long lastLCDTime  = 0;
bool pumpState = false;

void flow() {
  flowCount++;
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void setPump(bool turnOn) {
  if (turnOn == pumpState) return;
  pumpState = turnOn;
  digitalWrite(RELAY, turnOn ? LOW : HIGH);
  digitalWrite(LED,   turnOn ? HIGH : LOW);
}

void setup() {
  pinMode(RELAY, OUTPUT);
  pinMode(TRIG,  OUTPUT);
  pinMode(ECHO,  INPUT);
  pinMode(FLOW,  INPUT);
  pinMode(FLOAT, INPUT_PULLUP);
  pinMode(LED,   OUTPUT);

  digitalWrite(RELAY, HIGH); // pump OFF on start
  digitalWrite(LED,   LOW);

  attachInterrupt(digitalPinToInterrupt(FLOW), flow, RISING);

  lcd.init();
  lcd.backlight();
  lcd.clear();
}

void loop() {
  long distance = getDistance();

  // Flow rate
  if (millis() - lastFlowTime >= 1000) {
    detachInterrupt(digitalPinToInterrupt(FLOW));
    flowRate   = flowCount / 7.5;
    flowCount  = 0;
    lastFlowTime = millis();
    attachInterrupt(digitalPinToInterrupt(FLOW), flow, RISING);
  }

  bool floatTriggered = digitalRead(FLOAT) == LOW;

  // Pump logic
  if (floatTriggered) {
    setPump(false);
  } else if (distance > PUMP_ON_DISTANCE) {
    setPump(true);
  } else if (distance < PUMP_OFF_DISTANCE) {
    setPump(false);
  }

  // LCD update every 500ms
  if (millis() - lastLCDTime >= 500) {
    lastLCDTime = millis();

    lcd.setCursor(0, 0);
    lcd.print("Lvl:");
    if (distance == 999) {
      lcd.print("ERR     ");
    } else {
      lcd.print(distance);
      lcd.print("cm      ");
    }

    lcd.setCursor(0, 1);
    lcd.print("F:");
    lcd.print(flowRate, 1);
    lcd.print(pumpState ? " PMP:ON " : " PMP:OFF");
  }

  delay(100);
}