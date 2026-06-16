// =========================================================
// --- 藍牙初始化與指令解析 ---
// =========================================================

void setupBluetooth() {
  Serial.println("Initializing HM-10...");
  Serial.println("Continuously testing connection at 9600 baud...");

  while (!moduleReady) {
    Serial3.begin(9600);
    Serial3.setTimeout(100);
    delay(100);

    Serial3.print("AT");
    
    if (waitForResponse("OK", 800)) {
      Serial.println("\n✅ HM-10 detected and ready at 9600 baud.");
      moduleReady = true; 
    } else {
      Serial.println("⚠️ HM-10 not found. Retrying in 2 seconds...");
      Serial3.end();
      delay(2000); 
    }
  }

  sendATCommand("AT+RENEW"); 
  delay(500);

  String nameCmd = "AT+NAME" + String(CUSTOM_NAME);
  sendATCommand(nameCmd.c_str());
  sendATCommand("AT+NOTI1");
  sendATCommand("AT+ADDR?");
  sendATCommand("AT+RESET"); 
  delay(1000);
  
  Serial3.begin(9600);
  Serial3.setTimeout(10); 
}

void sendATCommand(const char* command) {
  Serial3.print(command);
  waitForResponse("", 1000);
}

bool waitForResponse(const char* expected, unsigned long timeout) {
  unsigned long start = millis();
  Serial3.setTimeout(timeout);
  String response = Serial3.readString();
  if (response.length() > 0) {
    Serial.print("HM10 Response: ");
    Serial.println(response);
  }
  return (response.indexOf(expected) != -1);
}

void handleBluetooth() {
  while (Serial3.available() > 0) {
    char c = Serial3.read();
    // 如果收到換行符號，代表指令接收完畢
    if (c == '\n'|| c == '\r') {
      bleBuffer[bleIndex] = '\0';
      
      if (bleIndex > 0) {
        
        // ==========================================
        // 收到什麼指令，就原封不動直接回傳
        // ==========================================
        Serial3.println(bleBuffer);

        char cmd = toupper(bleBuffer[0]);

        // --- 額外馬達控制邏輯 ---
        if (cmd == 'P') {
          digitalWrite(ExtraMotor_AIN1, LOW);
          digitalWrite(ExtraMotor_AIN2, HIGH);
          digitalWrite(ExtraMotor_BIN1, HIGH);
          digitalWrite(ExtraMotor_BIN2, LOW);
          analogWrite(ExtraMotor_PWMA, extraMotorSpeed);
          analogWrite(ExtraMotor_PWMB, extraMotorSpeed);
          
          Serial.print(">>> 收到指令 P：開啟額外馬達，設定轉速: ");
          Serial.println(extraMotorSpeed);
        } 
        else if (cmd == 'Y') {
          digitalWrite(ExtraMotor_AIN1, LOW);
          digitalWrite(ExtraMotor_AIN2, LOW);
          digitalWrite(ExtraMotor_BIN1, LOW);
          digitalWrite(ExtraMotor_BIN2, LOW);
          analogWrite(ExtraMotor_PWMA, 0);
          analogWrite(ExtraMotor_PWMB, 0);
          
          Serial.println(">>> 收到指令 Y：關閉額外馬達");
        } 
        // --- 車體主驅動邏輯 ---
        else {
          float targetAngle = currentTarget;
          if (bleIndex > 1) {
            targetAngle = atof(&bleBuffer[1]);
          }
          else if (cmd == 'F' || cmd == 'B') {
            targetAngle = finalAngle; // 鎖定當前的車身角度作為直行目標
          }
          setCarTask(cmd, targetAngle);
        }
      }
      bleIndex = 0;
    } 
    else if (c != '\r') {
      if (bleIndex < MAX_BLE_LEN - 1) {
        bleBuffer[bleIndex++] = c;
      }
    }
  }
}