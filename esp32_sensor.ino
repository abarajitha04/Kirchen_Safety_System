#include <DHT.h>

// Pin Definitions
#define DHTPIN 14
#define DHTTYPE DHT11

#define MQ135_PIN 26
#define RAIN_PIN 27
#define FLAME_PIN 12

#define RED_LED 5
#define GREEN_LED 0
#define YELLOW_LED 3
#define BUZZER 23

DHT dht(DHTPIN, DHTTYPE);

// Buzzer timing
unsigned long previousMillis = 0;
const long slowInterval = 1000;  // 1s ON/OFF (Low danger)
const long fastInterval = 200;   // 0.2s ON/OFF (Medium danger)
bool buzzerState = LOW;

int dangerLevel = 0; // 0 = Safe, 1 = Low, 2 = Medium, 3 = High

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(MQ135_PIN, INPUT);
  pinMode(RAIN_PIN, INPUT);
  pinMode(FLAME_PIN, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);   // Initially Safe
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int mq135_value = analogRead(MQ135_PIN);
  int rain_value = analogRead(RAIN_PIN);
  int flame_detected = digitalRead(FLAME_PIN);

  Serial.println("----- Sensor Readings -----");
  Serial.print("Temp: "); Serial.print(temperature); Serial.println("°C");
  Serial.print("Humidity: "); Serial.print(humidity); Serial.println("%");
  Serial.print("Air Quality (MQ135): "); Serial.println(mq135_value);
  Serial.print("Rain Level: "); Serial.println(rain_value);
  Serial.print("Flame Detected: "); Serial.println(flame_detected == LOW ? "Yes" : "No");

  // Determine danger level
  dangerLevel = 0; // Assume safe
  if (mq135_value > 3000 || rain_value < 1500 || temperature > 50 || humidity > 90) {
    dangerLevel = 1; // Low danger
  }
  if (mq135_value > 3800 || rain_value < 1000 || temperature > 60) {
    dangerLevel = 2; // Medium danger
  }
  if (flame_detected == LOW) {
    dangerLevel = 3; // High danger
  }

  // Handle LEDs
  if (dangerLevel == 0) {           // Safe
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
  }
  else if (dangerLevel == 1) {      // Low Danger
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  }
  else if (dangerLevel == 2) {      // Medium Danger
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);
  }
  else if (dangerLevel == 3) {      // High Danger
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);
  }

  // Handle buzzer based on danger level
  unsigned long currentMillis = millis();

  if (dangerLevel == 0) {
    digitalWrite(BUZZER, LOW);
    buzzerState = LOW; // Reset buzzerState when safe
  } 
  else if (dangerLevel == 1) {
    if (currentMillis - previousMillis >= slowInterval) {
      previousMillis = currentMillis;
      buzzerState = !buzzerState;
      digitalWrite(BUZZER, buzzerState);
    }
  }
  else if (dangerLevel == 2) {
    if (currentMillis - previousMillis >= fastInterval) {
      previousMillis = currentMillis;
      buzzerState = !buzzerState;
      digitalWrite(BUZZER, buzzerState);
    }
  }
  else if (dangerLevel == 3) {
    digitalWrite(BUZZER, HIGH); // Continuous buzzer
  }

  delay(500); // Sensor read interval
}
