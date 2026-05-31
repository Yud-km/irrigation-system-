#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DS3231.h>

// Khai báo module LCD và RTC
LiquidCrystal_I2C lcd(0x27, 16, 2); // Địa chỉ I2C của LCD
DS3231 rtc(SDA,SCL); // Khởi tạo RTC

// Khai báo chân cảm biến độ ẩm
#define MOISTURE_SENSOR_1 A1
#define MOISTURE_SENSOR_2 A2

// Khai báo chân relay
#define PUMP_RELAY 2
#define VALVE_1_RELAY 4
#define VALVE_2_RELAY 7

// Khai báo nút bấm
#define BUTTON_PIN 8       // Nút khởi động
#define BUTTON_STOP_PIN 11  // Nút dừng hệ thống

// Ngưỡng độ ẩm
const int moistureThreshold = 50;
// Biến t
Time t;

// Thời gian tưới mỗi khu vực (ms)
const long wateringDuration = 60000; 

// Danh sách thời gian tưới (giờ)
const int wateringHours[] = {7, 11, 13, 22};
const int wateringMin[] = {0, 0, 56, 0};
const int numWateringTimes = sizeof(wateringHours) / sizeof(wateringHours[0]);

// Biến debounce
unsigned long lastButtonPressTime = 0;
unsigned long debounceDelay = 20; // 20ms chống rung

// Biến lưu trạng thái
int lastWateredHour = -1;   // Giờ lần cuối đã tưới
bool isWatering = false;    // Trạng thái đang tưới
bool buttonPressed = false; // Trạng thái nút khởi động
bool systemStopped = false; // Trạng thái hệ thống dừng

void setup() {
  Serial.begin(115200);
  rtc.begin();
  lcd.begin(16,2);
  lcd.backlight();

  // Cấu hình chân relay
  pinMode(PUMP_RELAY, OUTPUT);
  pinMode(VALVE_1_RELAY, OUTPUT);
  pinMode(VALVE_2_RELAY, OUTPUT);
  digitalWrite(PUMP_RELAY, HIGH);
  digitalWrite(VALVE_1_RELAY, HIGH);
  digitalWrite(VALVE_2_RELAY, HIGH);

  // Cấu hình cảm biến độ ẩm
  pinMode(MOISTURE_SENSOR_1, INPUT);
  pinMode(MOISTURE_SENSOR_2, INPUT);

  // Cấu hình nút bấm
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUTTON_STOP_PIN, INPUT_PULLUP);

  lcd.clear();
  lcd.print("System Ready!");
  delay(1000);
}

void loop() {
  // Kiểm tra nút khởi động
  if (checkButton(BUTTON_PIN)) {
    buttonPressed = true;
    systemStopped = false; // Hệ thống hoạt động lại
  }

  // Kiểm tra nút dừng
  if (checkButton(BUTTON_STOP_PIN)) {
    stopSystem();
    return;
  }

  // Nếu hệ thống dừng thì không làm gì thêm
  if (systemStopped) {
    return;
  }

  if (checkWateringTime()) {
    buttonPressed = true; // Đặt trạng thái khởi động để tưới tự động
  }

  // Nếu hệ thống không đang tưới và được kích hoạt
  if (!isWatering && buttonPressed) {
    isWatering = true;
    buttonPressed = false;

    int moisture_1 = analogRead(MOISTURE_SENSOR_1);
    moisture_1 = map(moisture_1, 200, 1300, 0, 100);
    int moisture_2 = analogRead(MOISTURE_SENSOR_2);
    moisture_2 = map(moisture_2, 200, 1300, 0, 100);

    // Tưới từng khu vực
    if (moisture_1 > moistureThreshold && moisture_2 > moistureThreshold) {
      waterBothZones();
    } else if (moisture_1 > moistureThreshold && moisture_2 < moistureThreshold) {
      waterZone(PUMP_RELAY, VALVE_1_RELAY, MOISTURE_SENSOR_1, "Zone 1");
    } else if (moisture_1 < moistureThreshold && moisture_2 > moistureThreshold) {
      waterZone(PUMP_RELAY, VALVE_2_RELAY, MOISTURE_SENSOR_2, "Zone 2");
    } else if (!systemStopped) {
      displayMessage("Zone 1,2 Sufficient!");
    }

    isWatering = false;
  }

  // Cập nhật độ ẩm hiển thị
  displayMoisture();
  delay(500);

  sendStatusToPC();
  delay(500);
}

void stopSystem() {
  systemStopped = true; // Ghi nhận trạng thái dừng
  isWatering = false; // Hủy trạng thái tưới
  digitalWrite(PUMP_RELAY, HIGH); // Tắt bơm
  digitalWrite(VALVE_1_RELAY, HIGH); // Tắt van 1
  digitalWrite(VALVE_2_RELAY, HIGH); // Tắt van 2
  displayMessage("System Stopped!");
}

bool checkButton(int buttonPin) {
  if (digitalRead(buttonPin) == LOW) {
    unsigned long currentTime = millis();
    if (currentTime - lastButtonPressTime > debounceDelay) {
      lastButtonPressTime = currentTime;
      return true;
    }
  }
  return false;
}

void displayMoisture() {
  int moisture1 = 100 - map(analogRead(MOISTURE_SENSOR_1), 200, 1300, 0, 100);
  int moisture2 = 100 - map(analogRead(MOISTURE_SENSOR_2), 200, 1300, 0, 100);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("M1:");
  lcd.print(moisture1);
  lcd.print("% M2:");
  lcd.print(moisture2);
}

void displayMessage(const char *message) {
  lcd.clear();
  lcd.print(message);
  delay(1000);
}

bool checkWateringTime() {
  t = rtc.getTime();
  for (int i = 0; i < numWateringTimes; i++) {
    if (t.hour == wateringHours[i] && t.min == wateringMin[i] && t.hour != lastWateredHour) {
      lastWateredHour = t.hour;
      return true;
    }
  }
  return false;
}

void waterZone(int pumpRelay, int valveRelay, int sensorPin, const char *zoneName) {
  displayMessage(zoneName);

  // Bật bơm và van
  digitalWrite(pumpRelay, LOW);
  digitalWrite(valveRelay, LOW);
  
  unsigned long startTime = millis();
  while ((millis() - startTime) < wateringDuration) {
    sendStatusToPC();
    if (checkButton(BUTTON_STOP_PIN)) {
      stopSystem();
      return;
    }
    delay(1000);
  }

  digitalWrite(valveRelay, HIGH);
  digitalWrite(pumpRelay, HIGH);
  displayMessage("Done!");
 
}
void waterBothZones() {
    displayMessage("Watering 2 Zones");

    // Bật bơm và cả hai van
    digitalWrite(PUMP_RELAY, LOW);
    digitalWrite(VALVE_1_RELAY, LOW);
    digitalWrite(VALVE_2_RELAY, LOW);

    unsigned long startTime = millis();
    unsigned long currentMillis;
    while ((currentMillis = millis()) - startTime < wateringDuration) {
        sendStatusToPC();
        if (checkButton(BUTTON_STOP_PIN)) {
            stopSystem();
            return;
        }
        delay(1000);
    }

    // Tắt van và bơm
    digitalWrite(VALVE_1_RELAY, HIGH);
    digitalWrite(VALVE_2_RELAY, HIGH);
    digitalWrite(PUMP_RELAY, HIGH);

    displayMessage("Both Zones Done!");
}

void sendStatusToPC() {

  int moisture1 = 100 - map(analogRead(MOISTURE_SENSOR_1), 200, 1300, 0, 100);
  int moisture2 = 100 - map(analogRead(MOISTURE_SENSOR_2), 200, 1300, 0, 100);

  Serial.print("TIME: ");
  Serial.println(rtc.getTimeStr());

  Serial.print("M1: ");
  Serial.println(moisture1);
  Serial.print("M2: ");
  Serial.println(moisture2);

  Serial.print("PUMP: ");
  if(digitalRead(PUMP_RELAY) == 1){
    Serial.println("OFF");
  } else {
    Serial.println("ON");
  }

  Serial.print("VALVE1: ");
  if(digitalRead(VALVE_1_RELAY) == 1){
    Serial.println("OFF");
  } else {
    Serial.println("ON");
  }

  Serial.print("VALVE2: ");
  if(digitalRead(VALVE_2_RELAY) == 1){
    Serial.println("OFF");
  } else {
    Serial.println("ON");
  }

  Serial.println("---"); // Kết thúc một lần gửi
}

