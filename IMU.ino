// =========================================================
// --- MPU6050 初始化與角度計算 ---
// =========================================================

void setupIMU() {
  Serial.println("初始化 MPU6050...");
  mpu.initialize();
  
  if (!mpu.testConnection()) {
    Serial.println("MPU6050 連線失敗，請檢查接線！");
    while(1);
  }

  uint8_t devStatus = mpu.dmpInitialize();

  if (devStatus == 0) {
    Serial.println("========================================");
    Serial.println("等待藍牙指令...");
    Serial.println("請連線後將車體擺正並保持靜止，接著透過 APP 傳送大寫 'Z' 開始校準。");

    bool readyToCalibrate = false;
    while (!readyToCalibrate) {
      if (Serial3.available() > 0) {
        char c = Serial3.read();
        if (c == 'Z' || c == 'z') {
          readyToCalibrate = true;
          Serial3.print("開始校準");
          delay(1000); 
        }
      }
    }

    Serial.println("消除飄移");
    mpu.CalibrateGyro(6);
    mpu.setDMPEnabled(true);
    dmpReady = true;

    Serial.println("========================================");
    Serial.println("抓0度");
    delay(100);
    calibrateWallAngle();
    Serial.println("========================================");
    Serial.println(">>> 系統準備就緒！請透過藍牙傳送指令 (例如: R-30, L50, F, S, P, Y) <<<");
    
    Serial3.print('d');
    Serial.println(">>> 已透過藍牙發送 'd' 通知 APP 校準完成 <<<");
  } else {
    Serial.print("DMP 初始化失敗，錯誤碼: ");
    Serial.println(devStatus);
  }
}

void updateIMU() {
  if (mpu.dmpGetCurrentFIFOPacket(fifoBuffer)) {
    mpu.dmpGetQuaternion(&q, fifoBuffer);
    mpu.dmpGetGravity(&gravity, &q);
    
    float rawAngle = atan2(gravity.y, -gravity.x) * 180.0 / M_PI;
    finalAngle = rawAngle - angleOffset;

    if (finalAngle > 180.0) finalAngle -= 360.0;
    if (finalAngle < -180.0) finalAngle += 360.0;
  }
}

void calibrateWallAngle() {
  float sumGy = 0, sumGx = 0;
  int validSamples = 0;
  int discard = 0;

  // 捨棄剛啟動時的雜訊資料
  while(discard < CALIBRATION_DISCARD) { 
    if (mpu.dmpGetCurrentFIFOPacket(fifoBuffer)) discard++;
  }
  
  // 收集有效樣本
  while (validSamples < CALIBRATION_SAMPLES) { 
    if (mpu.dmpGetCurrentFIFOPacket(fifoBuffer)) {
      mpu.dmpGetQuaternion(&q, fifoBuffer);
      mpu.dmpGetGravity(&gravity, &q);
      sumGx += gravity.x;
      sumGy += gravity.y;
      validSamples++;
    }
  }
  
  // 計算平均偏移角度
  angleOffset = atan2(sumGy / (float)CALIBRATION_SAMPLES, -(sumGx / (float)CALIBRATION_SAMPLES)) * 180.0 / M_PI; 
  Serial.print(">> 基準偏移角為: ");
  Serial.println(angleOffset);
}