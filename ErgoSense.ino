#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);


// ---------- Pins ----------
const int FSR_PIN    = A0;
const int LDR_PIN    = A1;
const int YELLOW_LED = 5;
const int MOTOR_PIN  = 6;
const int RED_LED    = 7;
const int BUZZER_PIN = 8;
const int TRIG_PIN   = 9;
const int ECHO_PIN   = 10;
const int MPU_ADDR   = 0x68;


// ---------- Thresholds ----------
const int   FSR_THRESHOLD  = 100;    // above = sitting
const int   LDR_THRESHOLD  = 500;    // below = dark
const float ALERT_DISTANCE = 50.0;   // cm
const float LEAN_LIMIT     = 15.0;   // degrees
const unsigned long CLOSE_TIME   = 5000;    // too close for 5 s
const unsigned long BAD_TIME     = 10000;   // bad posture for 10 s
const unsigned long SIT_LIMIT    = 30000;     // demo: 30 s (final: 1800000 = 30 min)
const unsigned long VACANT_RESET = 5000;    // demo: 5 s (final: 120000 = 2 min)

// ---------- State ----------
bool mpuOK = false;
float baseline = 0;
unsigned long sitTime = 0;
unsigned long lastUpdate = 0;
unsigned long vacantStart = 0;
unsigned long closeStart = 0;
unsigned long badStart = 0;
bool displayOn = true;


// Read tilt angle from MPU6050
float readTilt() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6);

  int16_t rawX = (Wire.read() << 8) | Wire.read();
  int16_t rawY = (Wire.read() << 8) | Wire.read();
  int16_t rawZ = (Wire.read() << 8) | Wire.read();

  float ax = rawX / 16384.0;
  float ay = rawY / 16384.0;
  float az = rawZ / 16384.0;

  return atan2(ax, sqrt(ay * ay + az * az)) * 180.0 / PI;
}

// Read distance from HC-SR04 (-1 = no echo)
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long echoTime = pulseIn(ECHO_PIN, HIGH, 30000);
  if (echoTime == 0) return -1;
  return echoTime * 0.0343 / 2;
}

// True when 'condition' has stayed true for 'needTime' ms
bool heldFor(bool condition, unsigned long &startTime, unsigned long needTime) {
  if (!condition) {
    startTime = 0;
    return false;
  }
  if (startTime == 0) startTime = millis();
  return (millis() - startTime >= needTime);
}

void allOutputsOff() {
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(MOTOR_PIN, LOW);
  noTone(BUZZER_PIN);
}

void setup() {
  Serial.begin(9600);
  delay(1000);
  Wire.begin();

  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  allOutputsOff();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (1);
  }
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  // Check MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  mpuOK = (Wire.endTransmission() == 0);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("ERGOSENSE");

  if (mpuOK) {
    // Calibrate upright posture: 100 readings over 5 s
    display.println("Sit up straight...");
    display.display();
    Serial.println("Sit up straight... calibrating");
    delay(3000);
    float sum = 0;
    for (int i = 0; i < 100; i++) {
      sum += readTilt();
      delay(50);
    }
    baseline = sum / 100;
    Serial.print("Upright angle saved: ");
    Serial.println(baseline);
  } else {
    display.println("MPU not found");
    display.println("Posture check OFF");
    display.display();
    Serial.println("MPU6050 not found - posture check OFF");
    delay(2000);
  }

  lastUpdate = millis();
}

void loop() {
  unsigned long now = millis();
  unsigned long dt = now - lastUpdate;
  lastUpdate = now;

  // ===== 1. FSR: is student sitting? =====
  int fsrValue = analogRead(FSR_PIN);
  bool sitting = (fsrValue > FSR_THRESHOLD);

  if (!sitting) {
    // Power saving: outputs off, OLED off
    allOutputsOff();
    closeStart = 0;
    badStart = 0;
    if (vacantStart == 0) vacantStart = now;
    if (now - vacantStart >= VACANT_RESET) sitTime = 0;   // away long enough → reset

    if (displayOn) {
      display.ssd1306_command(SSD1306_DISPLAYOFF);
      displayOn = false;
    }
    Serial.println("No user - power saving");
    delay(500);
    return;
  }

  vacantStart = 0;
  if (!displayOn) {
    display.ssd1306_command(SSD1306_DISPLAYON);
    displayOn = true;
  }

  // ===== 2. Sitting timer =====
  sitTime += dt;
  bool sitAlert = (sitTime >= SIT_LIMIT);

  // ===== 3. MPU6050: bad posture? =====
  float lean = 0;
  bool postureAlert = false;
  if (mpuOK) {
    lean = abs(readTilt() - baseline);
    postureAlert = heldFor(lean > LEAN_LIMIT, badStart, BAD_TIME);
  }

  // ===== 4. HC-SR04: too close to screen? =====
  float distanceCm = readDistance();
  bool closeAlert = heldFor(distanceCm > 0 && distanceCm < ALERT_DISTANCE,
                            closeStart, CLOSE_TIME);


  // ===== 5. LDR: room too dark? =====
  int lightValue = analogRead(LDR_PIN);
  bool dark = (lightValue < LDR_THRESHOLD);


  // ===== 6. Outputs =====
  digitalWrite(RED_LED, postureAlert ? HIGH : LOW);
  digitalWrite(MOTOR_PIN, postureAlert ? HIGH : LOW);
  digitalWrite(YELLOW_LED, closeAlert ? HIGH : LOW);
  if (sitAlert) tone(BUZZER_PIN, 2000);
  else noTone(BUZZER_PIN);

  // ===== 7. OLED =====
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("ERGOSENSE");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);


  display.setCursor(0, 14);
  display.print("Sit: ");
  display.print(sitTime / 60000);
  display.print("m ");
  display.print((sitTime / 1000) % 60);
  display.println("s");


  display.setCursor(0, 24);
  display.print("Posture: ");
  if (!mpuOK) display.println("N/A");
  else display.println(postureAlert ? "BAD" : "OK");


    display.setCursor(0, 34);
  display.print("Dist:");
  if (distanceCm < 0) display.print("--");
  else display.print(distanceCm, 1);
  display.print("cm");
  if (closeAlert) display.print(" TOO CLOSE");


  display.setCursor(0, 44);
  display.print("Light: ");
  display.print(lightValue);
  display.print(dark ? " DARK" : " BRIGHT");

  if (sitAlert) {
    display.setCursor(0, 55);
    display.print("TAKE A BREAK!");
  }
  display.display();

// ===== 8. Serial JSON for Node-RED =====
  Serial.print("{\"fsr\":");      Serial.print(fsrValue);
  Serial.print(",\"sitting\":");   Serial.print(sitting ? 1 : 0);
  Serial.print(",\"sitSec\":");    Serial.print(sitTime / 1000);
  Serial.print(",\"lean\":");      Serial.print(lean, 1);
  Serial.print(",\"dist\":");      Serial.print(distanceCm, 1);
  Serial.print(",\"ldr\":");       Serial.print(lightValue);
  Serial.print(",\"posture\":");   Serial.print(postureAlert ? 1 : 0);
  Serial.print(",\"close\":");     Serial.print(closeAlert ? 1 : 0);
  Serial.print(",\"sitAlert\":");  Serial.print(sitAlert ? 1 : 0);
  Serial.print(",\"dark\":");      Serial.print(dark ? 1 : 0);
  Serial.println("}");

  delay(200);
}
