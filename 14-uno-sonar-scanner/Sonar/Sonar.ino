#include <Servo.h>
#include <TM1637Display.h>
TM1637Display screen(2,3);
Servo head;
int angle=90, stepDeg=3;
bool paused=false, held=false;
const uint8_t dashes[]={64,64,64,64};
void setup() {
  Serial.begin(115200);
  pinMode(4,OUTPUT); pinMode(5,INPUT); pinMode(7,INPUT_PULLUP);
  screen.setBrightness(3);
  head.attach(9,1000,2000);
  head.write(angle);
  delay(2000);
}
void loop() {
  bool press=!digitalRead(7);
  if (press && !held) paused=!paused;
  held=press;
  head.write(angle);
  delay(90);
  digitalWrite(4,HIGH);
  delayMicroseconds(10);
  digitalWrite(4,LOW);
  unsigned long us=pulseIn(5,HIGH,20000);
  int cm=(us>=116 && us<=11600) ? (us+29)/58 : 0;
  if (cm) screen.showNumberDec(cm);
  else screen.setSegments(dashes);
  Serial.print(angle); Serial.print(','); Serial.println(cm);
  if (!paused) {
    if (angle>=150) stepDeg=-3;
    if (angle<=30) stepDeg=3;
    angle+=stepDeg;
  }
}
