#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_SSD1306.h>
#include <cmath>

Adafruit_SSD1306 display(128, 64, &Wire);
Adafruit_MPU6050 mpu;

void setup() {
  // put your setup code here, to run once
  Serial.begin(115200);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);
  mpu.begin();

}

void loop() {
  // put your main code here, to run repeatedly:
  delay(1000); // this speeds up the simulation
  display.setCursor(0, 0);
  display.clearDisplay();
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  float roll = atan2(a.acceleration.y, a.acceleration.z) / PI * 180;
  float pitchCalc1 = sqrt(a.acceleration.y * a.acceleration.y + a.acceleration.z * a.acceleration.z);
  float pitch = atan2(a.acceleration.x, pitchCalc1) / PI * 180; 
  display.print("Roll: ");
  display.println(roll);
  display.print("Pitch: ");
  display.println(pitch);
  display.display();

}


  // display.print("(");
  // display.print(a.acceleration.x);
  // display.print(", ");
  // display.print(a.acceleration.y); 
  // display.print(", ");
  // display.print(a.acceleration.z); 
  // display.println(")");