#include <TM1637Display.h>
#include <EEPROM.h>
TM1637Display screen(2, 3);
const byte trigger = 4, echoPin = 5, button = 9;
int stopCM = 15;
bool held = false;
const uint8_t dashes[] = {64,64,64,64};

int measure() {
  digitalWrite(trigger, LOW);
  delayMicroseconds(3);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  unsigned long echo = pulseIn(echoPin, HIGH, 24000);
  delay(65);
  return echo >= 116 && echo <= 17400 ? (echo+29)/58 : 0;
}

void setup() {
  pinMode(trigger, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(button, INPUT_PULLUP);
  for (byte i=6; i<=8; i++) pinMode(i, OUTPUT);
  byte saved = EEPROM.read(0);
  if (saved>=8 && saved<=100 && EEPROM.read(1)==(saved^0xA5)) stopCM=saved;
  screen.setBrightness(3);
  screen.showNumberDec(stopCM);
  delay(1200);
}

void loop() {
  int a=measure(), b=measure(), c=measure();
  int cm = a+b+c-min(a,min(b,c))-max(a,max(b,c));
  bool down = digitalRead(button)==LOW;
  if (down && !held && cm>=8 && cm<=100) {
    stopCM=cm;
    EEPROM.update(0,cm);
    EEPROM.update(1,cm^0xA5);
    screen.setSegments(dashes);
    delay(350);
  }
  held=down;
  if (cm) screen.showNumberDec(cm);
  else screen.setSegments(dashes);
  digitalWrite(6, cm && cm<=stopCM);
  digitalWrite(7, cm>stopCM && cm<=stopCM+15);
  digitalWrite(8, cm>stopCM+15);
}
