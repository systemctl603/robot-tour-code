#include <avr/wdt.h>
#include "DeviceDriverSet_xxx0.h"
#include "ApplicationFunctionSet_xxx0.cpp"

DeviceDriverSet_Motor AppMotor;
Application_xxx Application_ConquerorCarxxx0;
MPU6050_getdata AppMPU6050getdata;
DeviceDriverSet_ULTRASONIC myUltrasonic;
ConquerorCarMotionControl status = Forward;

bool ran = false;

unsigned int ultrasonic(void)
{

  unsigned int tempda = 0;
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  tempda = ((unsigned int)pulseIn(ECHO_PIN, HIGH) / 58);

  // if (tempda_x > 50)
  // {
  //   tempda_x = 50;
  // }

  return tempda;
}

void setup() {
  Serial.begin(9600);
  myUltrasonic.DeviceDriverSet_ULTRASONIC_Init();
  AppMotor.DeviceDriverSet_Motor_Init();
  AppMPU6050getdata.MPU6050_dveInit();
  delay(2000);
  AppMPU6050getdata.MPU6050_calibration();
}


void loop() {
  int dist = ultrasonic();
  int currentOptimalAngle = 0;

  printAngle();
  
  if (dist > 20 && ran == false) {
    delay(2000);
    ran = true;

    initialize(&currentOptimalAngle);

    

    
    
    
    terminate();
  }
}
