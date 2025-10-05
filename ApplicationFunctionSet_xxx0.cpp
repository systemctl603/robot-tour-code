#include "DeviceDriverSet_xxx0.h"
#include "MPU6050_getdata.h"
extern DeviceDriverSet_Motor AppMotor;
extern MPU6050_getdata AppMPU6050getdata;
/*运动方向控制序列*/
enum ConquerorCarMotionControl
{
  Forward,       //(1)
  Backward,      //(2)
  Left,          //(3)
  Right,         //(4)
  LeftForward,   //(5)
  LeftBackward,  //(6)
  RightForward,  //(7)
  RightBackward, //(8)
  stop_it        //(9)
};               //direction方向:（1）、（2）、 （3）、（4）、（5）、（6）

struct Application_xxx
{
  ConquerorCarMotionControl Motion_Control;
};

extern Application_xxx Application_ConquerorCarxxx0;



static void turnRight(int* currentOptimalAngle) {
  float currentAngle;
  float targetAngle;
  float diff;

  AppMPU6050getdata.MPU6050_dveGetEulerAngles(&currentAngle);
  targetAngle = 90 + currentAngle;
  diff = 90;


  AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_back, /*speed_A*/ 100,
      /*direction_B*/ direction_just, /*speed_B*/ 100, /*controlED*/ control_enable);
  while (diff > 2) {
    float motorSpeed = 90 * diff / 90;
    if (motorSpeed < 40)
      motorSpeed = 40;
    AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_back, /*speed_A*/ motorSpeed,
        /*direction_B*/ direction_just, /*speed_B*/ motorSpeed, /*controlED*/ control_enable);
    delay(10);
    AppMPU6050getdata.MPU6050_dveGetEulerAngles(&currentAngle);
    diff = targetAngle - currentAngle;
  }

  AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_void, /*speed_A*/ 0,
      /*direction_B*/ direction_void, /*speed_B*/ 0, /*controlED*/ control_enable); //Motor control

  *currentOptimalAngle = *currentOptimalAngle + 90;
  return;
}



static void turnLeft(int* currentOptimalAngle) {
  float currentAngle;
  float targetAngle;
  float diff;

  AppMPU6050getdata.MPU6050_dveGetEulerAngles(&currentAngle);
  targetAngle = *currentOptimalAngle - 90;
  diff = 90;


  AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_just, /*speed_A*/ 100,
      /*direction_B*/ direction_back, /*speed_B*/ 100, /*controlED*/ control_enable);
  while (diff > 0.02) {
    float motorSpeed = 90 * diff / 90;
    if (motorSpeed < 40)
      motorSpeed = 40;
    AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_just, /*speed_A*/ motorSpeed,
        /*direction_B*/ direction_back, /*speed_B*/ motorSpeed, /*controlED*/ control_enable);
    delay(10);
    AppMPU6050getdata.MPU6050_dveGetEulerAngles(&currentAngle);
    diff = currentAngle - targetAngle;
  }

  AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_void, /*speed_A*/ 0,
      /*direction_B*/ direction_void, /*speed_B*/ 0, /*controlED*/ control_enable); //Motor control

  *currentOptimalAngle = *currentOptimalAngle - 90;
  return;
}

static void printAngle() {
  float angle;

  AppMPU6050getdata.MPU6050_dveGetEulerAngles(&angle);
  Serial.println(angle);
}

static void ApplicationFunctionSet_ConquerorCarLinearMotionControl(ConquerorCarMotionControl direction, uint8_t directionRecord, uint8_t speed, uint8_t Kp, uint8_t UpperLimit)
{


  //加入比例常数Kp

}

static void ApplicationFunctionSet_ConquerorCarMotionControl(ConquerorCarMotionControl direction, uint8_t is_speed)
{
  //  ApplicationFunctionSet Application_FunctionSet;
  static uint8_t directionRecord = 0;
  uint8_t Kp, UpperLimit;
  uint8_t speed = is_speed;
  Kp = 10;
  UpperLimit = 255;
  switch (direction)
  {
    case /* constant-expression */
        Forward:
      ApplicationFunctionSet_ConquerorCarLinearMotionControl(Forward, directionRecord, speed, Kp, UpperLimit);
      directionRecord = 1;
      break;
    case /* constant-expression */ Backward:
      /* code */
      ApplicationFunctionSet_ConquerorCarLinearMotionControl(Backward, directionRecord, speed, Kp, UpperLimit);
      directionRecord = 2;
      break;
    case /* constant-expression */ Left:
      /* code */
      directionRecord = 1;
      break;
    case /* constant-expression */ Right:
      /* code */
      directionRecord = 4;
      AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_back, /*speed_A*/ speed,
          /*direction_B*/ direction_just, /*speed_B*/ speed, /*controlED*/ control_enable); //Motor control
      break;
    case /* constant-expression */ LeftForward:
      /* code */
      directionRecord = 5;
      AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_just, /*speed_A*/ speed,
          /*direction_B*/ direction_just, /*speed_B*/ speed / 2, /*controlED*/ control_enable); //Motor control
      break;
    case /* constant-expression */ LeftBackward:
      /* code */
      directionRecord = 6;
      AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_back, /*speed_A*/ speed,
          /*direction_B*/ direction_back, /*speed_B*/ speed / 2, /*controlED*/ control_enable); //Motor control
      break;
    case /* constant-expression */ RightForward:
      /* code */
      directionRecord = 7;
      AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_just, /*speed_A*/ speed / 2,
          /*direction_B*/ direction_just, /*speed_B*/ speed, /*controlED*/ control_enable); //Motor control
      break;
    case /* constant-expression */ RightBackward:
      /* code */
      directionRecord = 8;
      AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_back, /*speed_A*/ speed / 2,
          /*direction_B*/ direction_back, /*speed_B*/ speed, /*controlED*/ control_enable); //Motor control
      break;
    case /* constant-expression */ stop_it:
      /* code */
      directionRecord = 9;
      AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_void, /*speed_A*/ 0,
          /*direction_B*/ direction_void, /*speed_B*/ 0, /*controlED*/ control_enable); //Motor control
      break;
    default:
      directionRecord = 10;
      break;
  }
}

static void terminate() {
  AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_void, /*speed_A*/ 0,
          /*direction_B*/ direction_void, /*speed_B*/ 0, /*controlED*/ control_enable); //Motor control
}

static void initialize(int* currentOptimalAngle) {
  float initialTime = millis();
  float currentTime = millis();
  float Yaw = 0; //偏航
  float yaw_So = 0;
  AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_void, /*speed_A*/ 0,
      /*direction_B*/ direction_void, /*speed_B*/ 0, /*controlED*/ control_enable); //Motor control
  AppMPU6050getdata.MPU6050_dveGetEulerAngles(&Yaw);
  Serial.println(Yaw);
  *currentOptimalAngle = Yaw;

  
  while ((currentTime - initialTime) < 700) {
    Serial.println(Yaw - yaw_So);
    AppMPU6050getdata.MPU6050_dveGetEulerAngles(&yaw_So);
    int R = (yaw_So - Yaw) * 30 + 150;
    if (R > 255)
    {
      R = 255;
    }
    int L = (Yaw - yaw_So) * 30 + 150;
    if (L > 255)
    {
      L = 255;
    }
    AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_just, /*speed_A*/ R,
        /*direction_B*/ direction_just, /*speed_B*/ L, /*controlED*/ control_enable);

    currentTime = millis();
  }
  terminate();
}

static void forward(int* currentOptimalAngle) {
  float initialTime = millis();
  float currentTime = millis();
  float Yaw = *currentOptimalAngle; //偏航
  float yaw_So = 0;
//  AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_void, /*speed_A*/ 0,
//      /*direction_B*/ direction_void, /*speed_B*/ 0, /*controlED*/ control_enable); //Motor control
//  AppMPU6050getdata.MPU6050_dveGetEulerAngles(&Yaw);
//  Serial.println(Yaw);

  while ((currentTime - initialTime) < 1045) {
    Serial.println(Yaw - yaw_So);
    AppMPU6050getdata.MPU6050_dveGetEulerAngles(&yaw_So);
    int R = (yaw_So - Yaw) * 30 + 150;
    if (R > 255)
    {
      R = 255;
    }
    else if (R < 10)
    {
      R = 10;
    }
    int L = (Yaw - yaw_So) * 30 + 150;
    if (L > 255)
    {
      L = 255;
    }
    else if (L < 10)
    {
      L = 10;
    }
    AppMotor.DeviceDriverSet_Motor_control(/*direction_A*/ direction_just, /*speed_A*/ R,
        /*direction_B*/ direction_just, /*speed_B*/ L, /*controlED*/ control_enable);

    currentTime = millis();
  }
  terminate();
}
