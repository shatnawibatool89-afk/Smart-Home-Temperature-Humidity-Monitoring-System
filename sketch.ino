
#include <DHT.h>
#include <SD.h>
#include <SPI.h>
#include <RTClib.h>

#define DHTPIN 7
#define DHTTYPE DHT22
#define CS_PIN 53
#define BUTTON_PIN 6
#define BUZZER_PIN 8

#define TEMP_LIMIT 27.0
#define HUM_LOW 40.0
#define HUM_HIGH 60.0

DHT dht(DHTPIN, DHTTYPE);
RTC_DS1307 rtc;

File dataFile;

bool alarmActive = false;

void setup() {
  Serial.begin(9600);

  dht.begin();

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  if (!rtc.begin()) {
    Serial.println("RTC ERROR");
    while (1);
  }

  if (!SD.begin(CS_PIN)) {
    Serial.println("SD Card ERROR");
    while (1);
  }

  dataFile = SD.open("data.csv", FILE_WRITE);

  if (dataFile) {
    if (dataFile.size() == 0) {
      dataFile.println("Date,Time,Temperature,Humidity");
    }
    dataFile.close();
  }

  Serial.println("System Started Successfully");
}

void loop() {

  if (digitalRead(BUTTON_PIN) == LOW) {
    showLast3Readings();
    delay(1000);
    return;
  }

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  DateTime now = rtc.now();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read DHT!");
    delay(2000);
    return;
  }

  Serial.print(now.day());
  Serial.print("/");
  Serial.print(now.month());
  Serial.print("/");
  Serial.print(now.year());

  Serial.print(" ");

  Serial.print(now.hour());
  Serial.print(":");
  Serial.print(now.minute());
  Serial.print(":");
  Serial.print(now.second());

  Serial.print(" | Temp: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.println(humidity);

  dataFile = SD.open("data.csv", FILE_WRITE);

  if (dataFile) {
    dataFile.print(now.day());
    dataFile.print("/");
    dataFile.print(now.month());
    dataFile.print("/");
    dataFile.print(now.year());
    dataFile.print(",");

    dataFile.print(now.hour());
    dataFile.print(":");
    dataFile.print(now.minute());
    dataFile.print(":");
    dataFile.print(now.second());
    dataFile.print(",");

    dataFile.print(temperature);
    dataFile.print(",");
    dataFile.println(humidity);

    dataFile.close();
  }

  String alarmReason = "";

  if (temperature > TEMP_LIMIT) {
    alarmReason += "High Temperature";
  }

  if (humidity < HUM_LOW) {
    if (alarmReason != "") alarmReason += " and ";
    alarmReason += "Low Humidity";
  }

  if (humidity > HUM_HIGH) {
    if (alarmReason != "") alarmReason += " and ";
    alarmReason += "High Humidity";
  }

  if (alarmReason != "") {
    digitalWrite(BUZZER_PIN, HIGH);

    if (!alarmActive) {
      logAlarm(alarmReason, temperature, humidity, now);
      alarmActive = true;
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    alarmActive = false;
  }

  delay(2000);
}

void showLast3Readings() {

  File f = SD.open("data.csv");

  if (!f) {
    Serial.println("ERROR opening data file");
    return;
  }

  String lines[3];
  int count = 0;

  while (f.available()) {

    String line = f.readStringUntil('\n');
    line.trim();

    if (line.length() > 0 && !line.startsWith("Date,")) {
      lines[count % 3] = line;
      count++;
    }
  }

  f.close();

  Serial.println("--- Last 3 Readings ---");

  int total = min(count, 3);
  int start = (count >= 3) ? count % 3 : 0;

  for (int i = 0; i < total; i++) {
    Serial.println(lines[(start + i) % 3]);
  }

  Serial.println("-----------------------");
}

void logAlarm(String reason, float t, float h, DateTime now) {

  File alarmFile = SD.open("alarms.csv", FILE_WRITE);

  if (alarmFile) {

    if (alarmFile.size() == 0) {
      alarmFile.println("Date,Time,Reason,Temperature,Humidity");
    }

    alarmFile.print(now.day());
    alarmFile.print("/");
    alarmFile.print(now.month());
    alarmFile.print("/");
    alarmFile.print(now.year());
    alarmFile.print(",");

    alarmFile.print(now.hour());
    alarmFile.print(":");
    alarmFile.print(now.minute());
    alarmFile.print(":");
    alarmFile.print(now.second());
    alarmFile.print(",");

    alarmFile.print(reason);
    alarmFile.print(",");
    alarmFile.print(t);
    alarmFile.print(",");
    alarmFile.println(h);

     alarmFile.close();
    
  }
}
