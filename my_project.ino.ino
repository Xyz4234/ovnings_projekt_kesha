/*
 * Name: övningsprojekt
 * Author: Kervenbashy Charyev
 * Date: 2025-10-8
 * Description: This project uses a DS3231 RTC to measure time and temperature and displays the time on a 1306 OLED.
 * Temperature controls a 9g servo and a piezo buzzer, and triggers a relay for a DC motor with a propeller 
 * to cool down RTC and LED when a threshold is reached.
 * * Components:
 * - DS3231 RTC: time & temperature
 * - 1306 OLED: displays time, temperature, and warnings
 * - 9g Servo: mapped to temperature (pin 9)
 * - Piezo Buzzer: sounds when temperature >=25C (pin 10)
 * - DC Motor with Relay: turns on when temperature >=25C (relay pin 11)
 * - LED: visual warning (pin 8)
 * - Resistor 330 Ohm for buzzer
 * - LED RING: to show temp visually
 */

// Include Libraries
#include <RTClib.h>
#include <Wire.h>
#include "U8glib.h"
#include "Servo.h"
#include <Adafruit_NeoPixel.h>

// Init global variables
bool warningActive = false; // för VARNING TEXTEN
#define NUMPIXELS 12 

// Construct objects
RTC_DS3231 rtc;
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK); // OLED
Servo myservo;

int buzzer = 10;
int relayPin = 11; // Relä för DC motor
int Ledpin = 8;
const int LEdRing = 6;
Adafruit_NeoPixel pixels(NUMPIXELS, LEdRing, NEO_GRB + NEO_KHZ800); 

void updateLedRing(float temperature);

void setup() {
  Serial.begin(9600);
  Wire.begin();
  rtc.begin();

  pinMode(buzzer, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(Ledpin, OUTPUT);
  
  pixels.begin(); 
  pixels.show(); 

  // Sätt aktuell tid i RTC (kommentera bort efter första uppladdning)
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  myservo.attach(9);
}

void loop() {
  String currentTime = getTime();
  float temp = getTemp();
  
  Serial.println(temp);
  Serial.println(currentTime);
  
  updateLedRing(temp);

  if (temp >= 26) {
    warningActive = true;
    digitalWrite(relayPin, HIGH);
    digitalWrite(Ledpin, HIGH);
    delay(100);
    digitalWrite(Ledpin, LOW);
    delay(100);
  } else {
    warningActive = false;
    digitalWrite(relayPin, LOW);
    digitalWrite(Ledpin, LOW);
  }

  if (warningActive) {
    displayWarning();
  } else {
    oledWrite(currentTime, temp);
  }

  servoWrite(temp);
  buzzerTemp(temp);
  delay(200);
}

String getTime() {
  DateTime now = rtc.now();
  return String(now.year()) + "-" + String(now.month()) + "-" + String(now.day()) + " " + 
          String(now.hour()) + ":" + String(now.minute()) + ":" + String(now.second());
}

float getTemp() {
  return rtc.getTemperature();
}

void oledWrite(String text, float temperature) {
  DateTime now = rtc.now();
  int second = now.second();
  int minute = now.minute();
  int hour = now.hour();

  int xCenter = 70;
  int yCenter = 30;
  int radius = 20;

  u8g.firstPage();
  do {
    u8g.drawCircle(xCenter, yCenter, radius);

    float angle = radians(second * 6 - 90);
    int xEnd = xCenter + radius * cos(angle);
    int yEnd = yCenter + radius * sin(angle);

    float angleMin = radians(minute * 6 - 90);
    int xEndMin = xCenter + (radius - 5) * cos(angleMin);
    int yEndMin = yCenter + (radius - 5) * sin(angleMin);
    u8g.drawLine(xCenter, yCenter, xEndMin, yEndMin);

    float angleHour = radians((hour % 12 + minute / 60.0) * 30 - 90);
    int xEndHour = xCenter + (radius - 10) * cos(angleHour);
    int yEndHour = yCenter + (radius - 10) * sin(angleHour);
    u8g.drawLine(xCenter, yCenter, xEndHour, yEndHour);

    u8g.drawLine(xCenter, yCenter, xEnd, yEnd);

    u8g.setFont(u8g_font_6x10);
    u8g.drawStr(0, 60, text.c_str());

    String tempString = "Temp: " + String(temperature, 1) + " C";
    u8g.drawStr(0, 10, tempString.c_str());

  } while (u8g.nextPage());
}

void servoWrite(float value) {
  myservo.write(map(value, 24, 28, 0, 179));
  delay(200);
}

void buzzerTemp(float value) {
  int frequency = map(value, 24, 28, 200, 2000);
  if (value >= 26) {
    tone(buzzer, frequency);
    delay(200);
    noTone(buzzer);
  }
}

void displayWarning() {
  u8g.firstPage();
  do {
    u8g.setFont(u8g_font_osb18);
    u8g.drawStr(0, 20, "VARNING!");
  } while (u8g.nextPage());
}

void updateLedRing(float temperature) {
  float clampedTemp = constrain(temperature, 23.0, 27.0); 
  long hue = (long)map(clampedTemp * 10, 230, 270, 45000, 0); 
  uint32_t color = pixels.ColorHSV(hue, 255, 200); 

  for(int i=0; i<NUMPIXELS; i++) {
    pixels.setPixelColor(i, color); 
  }
  
  if (temperature > 26.5) { 
      uint32_t highTempColor = pixels.Color(255, 0, 0); 
      uint32_t offColor = pixels.Color(0, 0, 0);       
      
      for(int i=0; i<NUMPIXELS; i++) {
        if (i % 2 == 0 && (millis() / 500) % 2 == 0) { 
          pixels.setPixelColor(i, highTempColor);
        } else if (i % 2 != 0 && (millis() / 500) % 2 != 0) {
           pixels.setPixelColor(i, highTempColor);
        } else {
           pixels.setPixelColor(i, offColor);
        }
      }
  }
  
  pixels.show(); 
}
