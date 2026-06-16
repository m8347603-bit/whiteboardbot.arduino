#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h"
#include "Wire.h"

// ================= [ 系統與通訊設定 ] =================
#define CUSTOM_NAME "HM10_Mega"  // 藍牙名稱
const long BAUD_RATE_SERIAL = 115200;
const long BAUD_RATE_BLE = 9600;

// ================= [ 動態控制參數設定 (魔法數字集中區) ] =================
const double TURN_PROPORTION = 1.2;      // 轉向時的內外輪速差比例
const double BASE_SPEED_STRAIGHT = 200;  // 直行的基礎轉速 (0-255)
const float  KP_STRAIGHT = 4.5;          // 直行偏差修正強度 (P control)
const float  KP_TURN = 2.5;              // 轉向偏差修正強度 (P control)
const float  MIN_TURN_SPEED = 60.0;      // 轉向最低啟動轉速
const float  MAX_TURN_SPEED = 150.0;     // 轉向最高轉速限制
const float  ANGLE_TOLERANCE = 2.0;      // 角度容許誤差 (度)

// ================= [ IMU 校準參數 ] =================
const int CALIBRATION_DISCARD = 100;      // 校準時捨棄的前 N 筆不穩定資料
const int CALIBRATION_SAMPLES = 200;     // 校準時採集的有效資料筆數

// ================= [ 全域變數宣告 ] =================
bool moduleReady = false;
MPU6050 mpu;
bool dmpReady = false;  
uint8_t fifoBuffer[64]; 
Quaternion q;           
VectorFloat gravity;    

float angleOffset = 0.0; 
unsigned long lastPrintTime = 0; 
float finalAngle = 0.0; 

char currentCmd = 'S';       
float currentTarget = 0.0;   

const int MAX_BLE_LEN = 32;
char bleBuffer[MAX_BLE_LEN];
int bleIndex = 0;

// ================= [ 馬達腳位與參數 ] =================
const int MotorL_PWML = 10;
const int MotorL_2 = 6;
const int MotorL_1 = 7;
const int MotorR_1 = 8;
const int MotorR_2 = 9;
const int MotorR_PWMR = 11;
const double Motorate = 1.0; 

const int ExtraMotor_AIN2 = 50;
const int ExtraMotor_AIN1 = 51;
const int ExtraMotor_BIN2 = 52;
const int ExtraMotor_BIN1 = 53;
const int ExtraMotor_PWMA = 12;
const int ExtraMotor_PWMB = 13;
const int extraMotorSpeed = 128;

// ================= [ 系統初始化 ] =================
void setup() {
  Wire.begin();
  Wire.setWireTimeout(3000, true); 
  Wire.setClock(400000); 
  Serial.begin(BAUD_RATE_SERIAL);

  setupBluetooth();      // 1. 初始化藍牙模組 (位於 Bluetooth.ino)
  MotorSetup();          // 2. 初始化馬達 (位於 Motor.ino)
  MotorWriting(0, 0); 
  setupIMU();            // 3. 初始化 MPU6050 與校準 (位於 IMU.ino)
}

// ================= [ 主迴圈 ] =================
void loop() {
  if (!dmpReady) return;

  handleBluetooth();     // 1. 接收與解析藍牙指令 (位於 Bluetooth.ino)
  updateIMU();           // 2. 持續更新 MPU6050 角度 (位於 IMU.ino)
  
  // 3. 執行車輛控制 (位於 Control.ino)
  currentCmd = CarControl(currentCmd, currentTarget);
}