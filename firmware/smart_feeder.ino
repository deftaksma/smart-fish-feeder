#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Servo.h>
#include <TimeLib.h>

char auth[] = "TOKEN_BLYNK";
char ssid[] = "NAMA_WIFI";
char pass[] = "PASSWORD_WIFI";

Servo feederServo;

BlynkTimer timer;

void feedFish() {
  feederServo.write(90); // buka
  delay(1000);
  feederServo.write(0);  // tutup
  Blynk.notify("🐟 Pakan ikan diberikan!");
}

void setup() {
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);
  feederServo.attach(14); // GPIO14 / D5
  feederServo.write(0);
  timer.setInterval(3600000L, [](){ // setiap 1 jam cek waktu
    int h = hour();
    int m = minute();
    if ((h == 7 && m == 0) || (h == 17 && m == 0)) {
      feedFish();
    }
  });
}

void loop() {
  Blynk.run();
  timer.run();
}
