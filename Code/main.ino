#include <Wire.h> 
#include <OneWire.h> 
#include <DallasTemperature.h> 
#include <Adafruit_GFX.h> 
#include <Adafruit_SSD1306.h> 
// -------- PIN DEFINITIONS -------- 
#define ONE_WIRE_BUS 4 
#define RELAY_PIN 26 
#define BUZZER_PIN 25 
// -------- OLED SETUP -------- 
#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); 
// -------- SENSOR SETUP -------- 
OneWire oneWire(ONE_WIRE_BUS); 
DallasTemperature sensors(&oneWire); 
// -------- VARIABLES -------- 
float temp1, temp2, finalTemp; 
float predictedTemp = 0; 
float prevTemp = 0; 
float TEMP_LIMIT = 50.0; // Set your limit 
float FAULT_THRESHOLD = 5.0; 
void setup() { 
Serial.begin(115200); 
sensors.begin(); 
pinMode(RELAY_PIN, OUTPUT); 
pinMode(BUZZER_PIN, OUTPUT); 
// ACTIVE LOW relay → LOW = ON 
digitalWrite(RELAY_PIN, LOW); 
digitalWrite(BUZZER_PIN, LOW); 
// OLED init 
if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
Serial.println("OLED failed"); 
while (true); 
} 
display.clearDisplay(); 
display.setTextSize(1);display.setTextColor(WHITE); 
} 
// -------- EDGE AI FUNCTION -------- 
void predictTemp(float currentTemp) { 
float trend = currentTemp - prevTemp; 
predictedTemp = currentTemp + (trend * 2); // simple prediction 
prevTemp = currentTemp; 
} 
void 
loop() 
{ 
sensors.requestTemperatures(); 
temp1 = sensors.getTempCByIndex(0); 
temp2 = sensors.getTempCByIndex(1); 
bool sensorFault = false; 
// -------- SENSOR ERROR CHECK -------- 
if (temp1 == -127 || temp2 == -127) { 
sensorFault = true; 
} 
// -------- REDUNDANCY CHECK -------- 
if (abs(temp1 - temp2) > FAULT_THRESHOLD) 
{
  sensorFault = true; 
} 
// -------- FINAL TEMP DECISION -------- 
if (sensorFault) { 
finalTemp = max(temp1, temp2); // safety approach 
} else { 
finalTemp = (temp1 + temp2) / 2; 
} 
// -------- EDGE AI PREDICTION -------- 
predictTemp(finalTemp); 
// -------- CONTROL LOGIC -------- 
if (predictedTemp > TEMP_LIMIT || sensorFault) { 
digitalWrite(RELAY_PIN, HIGH); // Motor OFF 
tone (BUZZER_PIN, 1000); 
} else { 
// Buzzer ON 
digitalWrite(RELAY_PIN, LOW); // Motor ON 
noTone(BUZZER_PIN); // Buzzer OFF
} 
// -------- OLED DISPLAY -------- 
display.clearDisplay(); 
display.setCursor(0, 0); 
display.print("T1: "); 
display.print(temp1); 
display.setCursor(0, 10); 
display.print("T2: "); 
display.print(temp2); 
display.setCursor(0, 20); 
display.print("Final: "); 
display.print(finalTemp); 
display.setCursor(0, 30); 
display.print("Pred: "); 
display.print(predictedTemp); 
display.setCursor(0, 40); 
display.print(sensorFault ? "FAULT!" : "OK"); 
display.setCursor(0, 50); 
display.print(predictedTemp > TEMP_LIMIT ? "MOTOR OFF" : "MOTOR ON");
display.display(); 
// -------- SERIAL DEBUG -------- 
Serial.print("T1: "); Serial.print(temp1); 
Serial.print(" | T2: "); Serial.print(temp2); 
Serial.print(" | Final: "); Serial.print(finalTemp); 
Serial.print(" | Pred: "); Serial.println(predictedTemp); 
delay(1000); 
}
