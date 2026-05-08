#define BLYNK_TEMPLATE_ID "TMPL6CgmHhsDE"
#define BLYNK_TEMPLATE_NAME "Smart Feeder"
#define BLYNK_AUTH_TOKEN "YOUR_BLINK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <WidgetRTC.h>
#include <EEPROM.h>
#include <TimeLib.h>

// ================= PIN MOTOR =================
#define RPWM 25
#define LPWM 32
#define REN  4
#define LEN  17

// ================= EEPROM =================
#define EEPROM_SIZE 32
#define CALIB_TIME 5

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

BlynkTimer timer;
WidgetRTC rtc;

// ================= VARIABEL =================
float gramPerSecond = 1.0;
float targetGram = 5.0;
bool motorRunning = false;

// jadwal
int feedTimes[5] = { -1, -1, -1, -1, -1 }; // detik
int feedDays[5]  = { 0, 0, 0, 0, 0 };
bool timerTriggered[5] = { false, false, false, false, false };

// ================= MOTOR =================
void motorON() {
  digitalWrite(REN, HIGH);
  digitalWrite(LEN, HIGH);
  digitalWrite(RPWM, HIGH);
  digitalWrite(LPWM, LOW);
  motorRunning = true;
}

void motorOFF() {
  digitalWrite(RPWM, LOW);
  digitalWrite(LPWM, LOW);
  motorRunning = false;
}

// ================= EEPROM =================
void saveCalibration() {
  EEPROM.put(0, gramPerSecond);
  EEPROM.commit();
}

void loadCalibration() {
  EEPROM.get(0, gramPerSecond);
  if (isnan(gramPerSecond) || gramPerSecond <= 0) {
    gramPerSecond = 1.0;
  }
}

// ================= FEED =================
void feedByGram() {
  if (motorRunning) return;
  float compensation = 1.3; // 30% extra (real feeder needs this)

  long duration = (targetGram / gramPerSecond) * 1000L * compensation;
  duration = constrain(duration, 500, 15000);

  motorON();
  timer.setTimeout(duration, motorOFF);
}

// ================= CHECK SCHEDULE =================
void checkSchedule() {
  int nowSec = hour() * 3600 + minute() * 60 + second();
  int today  = weekday() - 1; // 0 = Minggu

  for (int i = 0; i < 5; i++) {
    if (feedTimes[i] < 0) continue;

    // reset trigger setelah lewat 1 menit
    if (nowSec > feedTimes[i] + 60) {
      timerTriggered[i] = false;
    }

    if (timerTriggered[i]) continue;
    if (!(feedDays[i] & (1 << today))) continue;

    if (nowSec >= feedTimes[i] && nowSec <= feedTimes[i] + 5) {
      timerTriggered[i] = true;
      feedByGram();
    }
  }
}

// ================= HANDLE TIMER =================
void handleTimer(BlynkParam param, int index) {
  TimeInputParam t(param);
  if (!t.hasStartTime()) return;

  feedTimes[index] =
    t.getStartHour() * 3600 +
    t.getStartMinute() * 60;

  feedDays[index] = 0;
  for (int d = 1; d <= 7; d++) {
    if (t.isWeekdaySelected(d)) {
      feedDays[index] |= (1 << (d - 1));
    }
  }

  timerTriggered[index] = false;
}

// ================= BLYNK =================
BLYNK_CONNECTED() {
  rtc.begin();
}

// FEED NOW
BLYNK_WRITE(V0) {
  if (param.asInt() == 1) {
    feedByGram();
  }
}

// SLIDER GRAM
BLYNK_WRITE(V1) {
  targetGram = param.asFloat();
}

// TIMER 1–5
BLYNK_WRITE(V2) { handleTimer(param, 0); }
BLYNK_WRITE(V3) { handleTimer(param, 1); }
BLYNK_WRITE(V4) { handleTimer(param, 2); }
BLYNK_WRITE(V5) { handleTimer(param, 3); }
BLYNK_WRITE(V6) { handleTimer(param, 4); }

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);
  pinMode(REN, OUTPUT);
  pinMode(LEN, OUTPUT);

  digitalWrite(REN, HIGH);
  digitalWrite(LEN, HIGH);
  motorOFF();

  EEPROM.begin(EEPROM_SIZE);
  loadCalibration();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(1000L, checkSchedule);
}

// ================= LOOP =================
void loop() {
  Blynk.run();
  timer.run();
}
