// =========================================================
// --- 高階車輛任務設定與動態控制 ---
// =========================================================

void setCarTask(char cmd, float target) {
  currentCmd = cmd;
  currentTarget = target;
  Serial.print(">>> 設定新任務！指令: "); 
  Serial.print(cmd); 
  Serial.print(" , 目標角度: "); 
  Serial.println(target);
}

char CarControl(char cmd, float target){
  // 魔法數字已移至 main.ino 集中管理
  
  if (cmd == 'F' || cmd == 'B') {
    float diff = target - finalAngle;
    if (diff > 180.0) diff -= 360.0;
    if (diff < -180.0) diff += 360.0;

    float correction = diff * KP_STRAIGHT; // 使用全域參數
    double baseL = BASE_SPEED_STRAIGHT * Motorate; 
    double baseR = BASE_SPEED_STRAIGHT; 
    double vL, vR;

    if (cmd == 'F') {
      vL = baseL - correction;
      vR = baseR + correction;
      if (vL > 255) vL = 255; if (vL < 0) vL = 0;
      if (vR > 255) vR = 255; if (vR < 0) vR = 0;
    } 
    else {
      vL = -(baseL + correction);
      vR = -(baseR - correction);
      if (vL < -255) vL = -255; if (vL > 0) vL = 0;
      if (vR < -255) vR = -255; if (vR > 0) vR = 0;
    }

    MotorWriting(vL, vR);
    return cmd;
  }
  else if (cmd == 'S') {
    MotorWriting(0, 0);
    return 'S';
  }
  else if (cmd == 'R' || cmd == 'L') {
    float diff = target - finalAngle;
    if (diff > 180.0) diff -= 360.0;
    if (diff < -180.0) diff += 360.0;

    if (abs(diff) <= ANGLE_TOLERANCE) { // 使用全域參數
      MotorWriting(0, 0);
      Serial.println(">>> 抵達目標角度，停止轉向！");
      return 'S';
    } 
    else {
      // 計算轉向速度，並限制在最小與最大轉速之間
      float turnSpeed = (abs(diff) * KP_TURN) + MIN_TURN_SPEED; 
      if (turnSpeed > MAX_TURN_SPEED) turnSpeed = MAX_TURN_SPEED; 

      if (cmd == 'R') {
        MotorWriting(-turnSpeed * TURN_PROPORTION, turnSpeed * TURN_PROPORTION); 
      } 
      else if (cmd == 'L') {
        MotorWriting(turnSpeed * TURN_PROPORTION, -turnSpeed * TURN_PROPORTION); 
      }
      return cmd;
    }
  }
  return 'S';
}