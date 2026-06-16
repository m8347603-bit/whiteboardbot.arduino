// =========================================================
// --- 底層馬達腳位設定與驅動 ---
// =========================================================

void MotorSetup(){
  // 驅動輪馬達
  pinMode(MotorL_PWML, OUTPUT); 
  pinMode(MotorR_PWMR, OUTPUT);
  pinMode(MotorL_1, OUTPUT); 
  pinMode(MotorL_2, OUTPUT);
  pinMode(MotorR_1, OUTPUT); 
  pinMode(MotorR_2, OUTPUT);

  // 額外馬達方向控制腳位
  pinMode(ExtraMotor_AIN1, OUTPUT);
  pinMode(ExtraMotor_AIN2, OUTPUT);
  pinMode(ExtraMotor_BIN1, OUTPUT);
  pinMode(ExtraMotor_BIN2, OUTPUT);
  
  // 額外馬達 PWM 控制腳位
  pinMode(ExtraMotor_PWMA, OUTPUT);
  pinMode(ExtraMotor_PWMB, OUTPUT);

  // 預設為停止狀態
  digitalWrite(ExtraMotor_AIN1, LOW);
  digitalWrite(ExtraMotor_AIN2, LOW);
  digitalWrite(ExtraMotor_BIN1, LOW);
  digitalWrite(ExtraMotor_BIN2, LOW);
  analogWrite(ExtraMotor_PWMA, 0);
  analogWrite(ExtraMotor_PWMB, 0);
}

void MotorWriting(double vL, double vR){
  // 左輪
  if(vL >= 0){ 
    digitalWrite(MotorL_1, LOW);
    digitalWrite(MotorL_2, HIGH); 
  } else { 
    digitalWrite(MotorL_1, HIGH); 
    digitalWrite(MotorL_2, LOW); 
    vL = -vL;
  }
  
  // 右輪
  if(vR >= 0){ 
    digitalWrite(MotorR_1, HIGH); 
    digitalWrite(MotorR_2, LOW);
  } else { 
    digitalWrite(MotorR_1, LOW); 
    digitalWrite(MotorR_2, HIGH); 
    vR = -vR; 
  }
  
  analogWrite(MotorL_PWML, vL);
  analogWrite(MotorR_PWMR, vR);
}