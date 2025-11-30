#include <U8g2lib.h>
#include <DHT.h>

// Define pins
#define MQ2_PIN 36
#define MQ9_PIN 39
#define MQ135_PIN 34
#define DHT_PIN 4
#define BUZZER_PIN 27  // Active Buzzer
#define RELAY_PIN 12

// Define DHT type
#define DHT_TYPE DHT11

// Initialize U8g2 OLED
U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// Initialize DHT sensor
DHT dht(DHT_PIN, DHT_TYPE);

// Your Room Normal Values
int MQ2_NORMAL = 250;
int MQ9_NORMAL = 250;  
int MQ135_NORMAL = 1300;

// MAX Limits 
int MQ2_MAX = 450;
int MQ9_MAX = 300;
int MQ135_MAX = 2500;

// Temperature thresholds
float TEMP_MIN = 25.0;
float TEMP_MAX = 30.0;

// Slide animation variables
int currentSlide = 0;
unsigned long lastSlideTime = 0;
const long slideIntervals[] = {10000, 10000, 10000, 10000, 60000};
bool alertState = false;
bool buzzerOn = false;
unsigned long lastBuzzerChange = 0;

// Sensor values storage
int mq2Value, mq9Value, mq135Value;
float temperature, humidity;

void setup() {
  Serial.begin(115200);
  
  // Initialize components
  pinMode(MQ2_PIN, INPUT);
  pinMode(MQ9_PIN, INPUT);
  pinMode(MQ135_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  
  // ✅ ACTIVE BUZZER: Start with BUZZER OFF (HIGH)
  digitalWrite(BUZZER_PIN, HIGH);
  digitalWrite(RELAY_PIN, LOW);

  // DHT sensor initialization
  dht.begin();
  delay(2000);

  // OLED initialization
  display.begin();
  display.clearBuffer();
  
  // Show startup animation
  showStartupAnimation();
  
  Serial.println("Air Quality System Started");
}

void showStartupAnimation() {
  display.setFont(u8g2_font_10x20_tr);
  for(int i=0; i<3; i++) {
    display.clearBuffer();
    display.setCursor(15, 25);
    display.print("AIR QUALITY");
    display.setCursor(40, 45);
    display.print("MONITOR");
    for(int j=0; j<=i; j++) {
      display.print(".");
    }
    display.sendBuffer();
    delay(500);
  }
}

void drawHeader(String title) {
  display.setFont(u8g2_font_7x14_tr);
  display.setCursor(5, 12);
  display.print(title);
  display.drawHLine(0, 15, 128);
}

void drawSlide1() {
  drawHeader("SMOKE & LPG DETECTOR");
  
  // Large value display
  display.setFont(u8g2_font_logisoso24_tn);
  display.setCursor(20, 42);
  display.print(mq2Value);
  
  // Progress bar
  bool isAlert = (mq2Value > MQ2_MAX);
  
  // Draw background
  display.drawFrame(0, 45, 128, 6);
  
  // Calculate progress
  int progress = map(mq2Value, 0, MQ2_MAX, 0, 126);
  if(progress > 126) progress = 126;
  
  // Draw progress
  display.drawBox(1, 46, progress, 4);
  
  // Status
  display.setFont(u8g2_font_6x10_tr);
  display.setCursor(0, 58);
  if(isAlert) {
    display.print("🚨 ALERT! MAX:");
  } else {
    display.print("✅ NORMAL MAX:");
  }
  display.print(MQ2_MAX);
}

void drawSlide2() {
  drawHeader("CO DETECTOR - MQ9");
  
  // Large value display
  display.setFont(u8g2_font_logisoso24_tn);
  display.setCursor(20, 42);
  display.print(mq9Value);
  
  // Progress bar
  bool isAlert = (mq9Value > MQ9_MAX);
  
  // Draw background
  display.drawFrame(0, 45, 128, 6);
  
  // Calculate progress
  int progress = map(mq9Value, 0, MQ9_MAX, 0, 126);
  if(progress > 126) progress = 126;
  
  // Draw progress
  display.drawBox(1, 46, progress, 4);
  
  // Status
  display.setFont(u8g2_font_6x10_tr);
  display.setCursor(0, 58);
  if(isAlert) {
    display.print("🚨 ALERT! MAX:");
  } else {
    display.print("✅ NORMAL MAX:");
  }
  display.print(MQ9_MAX);
}

void drawSlide3() {
  drawHeader("AIR QUALITY - MQ135");
  
  // Large value display
  display.setFont(u8g2_font_logisoso24_tn);
  display.setCursor(20, 42);
  display.print(mq135Value);
  
  // Progress bar
  bool isAlert = (mq135Value > MQ135_MAX);
  
  // Draw background
  display.drawFrame(0, 45, 128, 6);
  
  // Calculate progress
  int progress = map(mq135Value, 0, MQ135_MAX, 0, 126);
  if(progress > 126) progress = 126;
  
  // Draw progress
  display.drawBox(1, 46, progress, 4);
  
  // Status
  display.setFont(u8g2_font_6x10_tr);
  display.setCursor(0, 58);
  if(isAlert) {
    display.print("🚨 ALERT! MAX:");
  } else {
    display.print("✅ NORMAL MAX:");
  }
  display.print(MQ135_MAX);
}

void drawSlide4() {
  drawHeader("ENVIRONMENT - DHT11");
  
  if (isnan(temperature) || isnan(humidity)) {
    display.setFont(u8g2_font_7x14_tr);
    display.setCursor(15, 35);
    display.print("SENSOR ERROR");
    display.setFont(u8g2_font_6x10_tr);
    display.setCursor(20, 50);
    display.print("Check DHT11 Wiring");
    return;
  }
  
  // Temperature section
  display.setFont(u8g2_font_7x14_tr);
  display.setCursor(5, 32);
  display.print("Temp:");
  display.setFont(u8g2_font_logisoso18_tn);
  display.setCursor(50, 32);
  display.print(temperature, 1);
  display.print("C");
  
  // Humidity section
  display.setFont(u8g2_font_7x14_tr);
  display.setCursor(5, 50);
  display.print("Humidity:");
  display.setFont(u8g2_font_logisoso18_tn);
  display.setCursor(65, 50);
  display.print(humidity, 0);
  display.print("%");
  
  // Temperature status
  display.setFont(u8g2_font_6x10_tr);
  display.setCursor(0, 62);
  if(temperature >= TEMP_MIN && temperature <= TEMP_MAX) {
    display.print("✅ COMFORT ZONE 25-30C");
  } else if(temperature < TEMP_MIN) {
    display.print("❄️ COLD - BELOW 25C");
  } else {
    display.print("🔥 HOT - ABOVE 30C");
  }
}

void drawSlide5() {
  drawHeader("SYSTEM OVERVIEW");
  
  display.setFont(u8g2_font_6x10_tr);
  
  // Row 1: MQ2 Sensor - SM: Value/Max
  display.setCursor(0, 25);
  display.print("SM:");
  display.setCursor(20, 25);
  display.print(mq2Value);
  display.setCursor(45, 25);
  display.print("/");
  display.print(MQ2_MAX);
  
  // Row 1: Temperature - Tem: Value
  display.setCursor(75, 25);
  display.print("Tem:");
  display.setCursor(100, 25);
  display.print(temperature, 1);
  display.print("C");
  
  // Row 2: MQ9 Sensor - CG: Value/Max
  display.setCursor(0, 35);
  display.print("CG:");
  display.setCursor(20, 35);
  display.print(mq9Value);
  display.setCursor(45, 35);
  display.print("/");
  display.print(MQ9_MAX);
  
  // Row 2: Humidity - Hum: Value
  display.setCursor(75, 35);
  display.print("Hum:");
  display.setCursor(100, 35);
  display.print(humidity, 0);
  display.print("%");
  
  // Row 3: MQ135 Sensor - AQ: Value/Max
  display.setCursor(0, 45);
  display.print("AQ:");
  display.setCursor(20, 45);
  display.print(mq135Value);
  display.setCursor(45, 45);
  display.print("/");
  display.print(MQ135_MAX);
  
  // System Status
  display.setCursor(0, 58);
  display.print("Status:");
  
  if(alertState) {
    display.setCursor(40, 58);
    display.print("ALERT!");
    display.setCursor(80, 58);
    if(buzzerOn) {
      display.print("🔊💨");
    } else {
      display.print("🔇💨");
    }
  } else {
    display.setCursor(40, 58);
    display.print("NORMAL");
    display.setCursor(80, 58);
    display.print("✅");
  }
}

void readAllSensors() {
  mq2Value = analogRead(MQ2_PIN);
  mq9Value = analogRead(MQ9_PIN);
  mq135Value = analogRead(MQ135_PIN);
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  
  // Check if any sensor exceeds MAX limit
  alertState = (mq2Value > MQ2_MAX || 
                mq9Value > MQ9_MAX || 
                mq135Value > MQ135_MAX);
  
  // Control relay (fan) based on alert state
  if(alertState) {
    digitalWrite(RELAY_PIN, HIGH); // Turn on fan
  } else {
    digitalWrite(RELAY_PIN, LOW);  // Turn off fan
  }
  
  // ✅ ACTIVE BUZZER CONTROL - Beep pattern
  if(alertState) {
    // Beep pattern: 0.5s ON, 0.5s OFF
    if(millis() - lastBuzzerChange > 500) {
      buzzerOn = !buzzerOn;
      digitalWrite(BUZZER_PIN, buzzerOn ? LOW : HIGH); // LOW = ON, HIGH = OFF
      lastBuzzerChange = millis();
    }
  } else {
    // ✅ Normal state - BUZZER COMPLETELY OFF
    digitalWrite(BUZZER_PIN, HIGH);
    buzzerOn = false;
  }
  
  // Debug print
  Serial.print("MQ2:"); Serial.print(mq2Value);
  Serial.print(" MQ9:"); Serial.print(mq9Value);
  Serial.print(" M135:"); Serial.print(mq135Value);
  Serial.print(" Temp:"); Serial.print(temperature,1);
  Serial.print("C Hum:"); Serial.print(humidity,0);
  Serial.print("% Alert:"); Serial.print(alertState);
  Serial.print(" Buzzer:"); Serial.println(buzzerOn ? "ON" : "OFF");
}

void loop() {
  readAllSensors();
  
  // Slide animation logic
  if(millis() - lastSlideTime >= slideIntervals[currentSlide]) {
    currentSlide = (currentSlide + 1) % 5;
    lastSlideTime = millis();
  }
  
  // Clear display and draw current slide
  display.clearBuffer();
  
  switch(currentSlide) {
    case 0:
      drawSlide1(); // MQ2 - Smoke & LPG (10s)
      break;
    case 1:
      drawSlide2(); // MQ9 - CO Detector (10s)
      break;
    case 2:
      drawSlide3(); // MQ135 - Air Quality (10s)
      break;
    case 3:
      drawSlide4(); // DHT11 - Temp & Humidity (10s)
      break;
    case 4:
      drawSlide5(); // System Overview (60s)
      break;
  }
  
  display.sendBuffer();
  
  delay(100);
}