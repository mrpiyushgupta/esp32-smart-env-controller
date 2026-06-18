#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define LED1 2
#define LED2 5
#define BUZZER 4

#define BTN1 12
#define BTN2 14
#define BTN3 27

#define LDR_PIN 34

int mode = 0; // 0=Auto, 1=Manual, 2=Smart Info

void beep(int t) {
  digitalWrite(BUZZER, HIGH);
  delay(t);
  digitalWrite(BUZZER, LOW);
}

void showDisplay(String line1, String line2, String line3) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ESP32 SMART SYSTEM");
  display.println("------------------");
  display.println(line1);
  display.println(line2);
  display.println(line3);
  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (true);
  }

  showDisplay("System Starting...", "", "");
  delay(1500);
}

void loop() {
  float temp = dht.readTemperature();
  int lightValue = analogRead(LDR_PIN);

  // Change mode using BTN1
  if (digitalRead(BTN1) == LOW) {
    mode = (mode + 1) % 3;
    beep(100);
    delay(300);
  }

  // AUTO MODE 🤖
  if (mode == 0) {
    String status = "AUTO MODE";

    if (temp > 30) {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, LOW);
      beep(50);
    } else if (lightValue < 2000) {
      digitalWrite(LED2, HIGH);
      digitalWrite(LED1, LOW);
    } else {
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
    }

    showDisplay(
      "Mode: AUTO",
      "Temp: " + String(temp) + "C",
      "Light: " + String(lightValue)
    );
  }

  // MANUAL MODE 🎛️
  if (mode == 1) {
    if (digitalRead(BTN2) == LOW) {
      digitalWrite(LED1, !digitalRead(LED1));
      beep(100);
      delay(300);
    }
    if (digitalRead(BTN3) == LOW) {
      digitalWrite(LED2, !digitalRead(LED2));
      beep(100);
      delay(300);
    }

    showDisplay(
      "Mode: MANUAL",
      "LED1: " + String(digitalRead(LED1) ? "ON" : "OFF"),
      "LED2: " + String(digitalRead(LED2) ? "ON" : "OFF")
    );
  }

  // SMART INFO MODE 🧠
  if (mode == 2) {
    String decision = "SAFE";

    if (temp > 35) decision = "HIGH TEMP!";
    else if (lightValue < 1500) decision = "LOW LIGHT";

    showDisplay(
      "Mode: SMART",
      "Temp: " + String(temp) + "C",
      "Decision: " + decision
    );
  }

  delay(500);
}
