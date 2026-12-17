#include <HX711.h>
#include <TM1637Display.h>
#include <EEPROM.h>
HX711 adc;
TM1637Display screen(2,3);
const uint8_t dashes[]={64,64,64,64};
const float known=200.0f;
long zeroCounts;
float factor=0;
bool tareHeld=false, calHeld=false;

bool average(byte count,long &value) {
  long sum=0;
  for(byte i=0;i<count;i++) {
    if (!adc.wait_ready_timeout(500)) return false;
    sum+=adc.read();
  }
  value=sum/count;
  return true;
}
void setup() {
  screen.setBrightness(3);
  screen.setSegments(dashes);
  adc.begin(4,5);
  pinMode(6,INPUT_PULLUP);
  pinMode(7,INPUT_PULLUP);
  Serial.begin(115200);
  if (EEPROM.read(16)==0xB4) EEPROM.get(17,factor);
  if (!isfinite(factor) || abs(factor)<1 || abs(factor)>85000) factor=0;
  delay(800);
  while(!average(10,zeroCounts)) delay(300);
}
void loop() {
  long raw;
  if (!average(3,raw)) { screen.setSegments(dashes); return; }
  bool tare=!digitalRead(6), cal=!digitalRead(7);
  if (tare && !tareHeld && !cal) {
    if (!average(10,raw)) { screen.setSegments(dashes); return; }
    zeroCounts=raw;
    Serial.println("Tared");
  } else if (cal && !calHeld && !tare) {
    if (!average(12,raw)) { screen.setSegments(dashes); return; }
    float trial=(raw-zeroCounts)/known;
    if (abs(trial)>=1) {
      factor=trial;
      EEPROM.update(16,0);
      EEPROM.put(17,factor);
      EEPROM.update(16,0xB4);
      Serial.println("Saved counts per gram");
      Serial.println(factor);
    } else Serial.println("Calibration rejected");
  }
  tareHeld=tare; calHeld=cal;
  if (!factor) { screen.setSegments(dashes); return; }
  long g=lround((raw-zeroCounts)/factor);
  if (g < -999 || g > 1000) screen.setSegments(dashes);
  else screen.showNumberDec(g);
}
