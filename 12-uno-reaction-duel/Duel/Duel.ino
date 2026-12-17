#include <TM1637Display.h>
TM1637Display screen(2,3);
const uint8_t dashes[] = {64,64,64,64};
byte score[2]={0,0};
byte players() {
  // D9 and D10 share port B on the ATmega328P. Sample together.
  return ((~PINB) >> 1) & 3;
}
void lights(byte mask) {
  digitalWrite(6,mask&1); digitalWrite(8,(mask&2)!=0);
}
void setup() {
  for(byte p=6;p<=8;p++) pinMode(p,OUTPUT);
  for(byte p=9;p<=11;p++) pinMode(p,INPUT_PULLUP);
  screen.setBrightness(3);
}
void loop() {
  lights(0);
  screen.showNumberDec(score[0]*100+score[1],true);
  while (players() || !digitalRead(11)) delay(5);
  while (digitalRead(11)) delay(1);
  randomSeed(micros());
  delay(30);
  while (!digitalRead(11)) delay(1);
  screen.clear();
  unsigned long waitMS=random(1500,4501), t=millis();
  byte hit=0;
  while (millis()-t < waitMS && !hit) hit=players();
  if (hit) {
    lights(hit);
    screen.setSegments(dashes);
    delay(1700);
    return;
  }
  digitalWrite(7,HIGH);
  t=millis();
  while (millis()-t<5000 && !hit) hit=players();
  unsigned long elapsed=millis()-t;
  digitalWrite(7,LOW);
  lights(hit);
  if (hit==1 || hit==2) {
    byte i=hit-1;
    if (score[i]<99) ++score[i];
    screen.showNumberDec(elapsed);
  } else screen.setSegments(dashes);
  delay(2400);
}
