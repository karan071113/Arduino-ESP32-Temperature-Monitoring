#include <math.h>
#include <SoftwareSerial.h>

// NTC pin
#define NTC_PIN A1

// ESP32 UART pins
#define ESP_RX 2
#define ESP_TX 3

SoftwareSerial espSerial(ESP_RX, ESP_TX);

// NTC specifications
#define SERIES_RESISTOR 10000.0
#define NOMINAL_RESISTANCE 100000.0
#define BETA_VALUE 3950.0
#define NOMINAL_TEMP 25.0

// Measured ADC at 3.3V
#define SUPPLY_ADC 684.0

void setup() {

  Serial.begin(9600);
  espSerial.begin(9600);

  analogReference(DEFAULT);
}

void loop() {

  float adcSum = 0;

  // Average 20 ADC samples
  for (int i = 0; i < 20; i++) {
    adcSum += analogRead(NTC_PIN);
    delay(10);
  }

  float adc = adcSum / 20.0;

  // Sensor error detection
  if (adc <= 0 || adc >= SUPPLY_ADC) {
    Serial.println("Sensor Error!");
    delay(1000);
    return;
  }

  // Calculate NTC resistance
  float resistance =
      SERIES_RESISTOR * adc / (SUPPLY_ADC - adc);

  // Calculate temperature
  float temperature =
      1.0 / (
        (1.0 / (NOMINAL_TEMP + 273.15)) +
        (log(resistance / NOMINAL_RESISTANCE) / BETA_VALUE)
      ) - 273.15;

  // Display ADC and temperature
  Serial.print("ADC: ");
  Serial.print(adc, 1);

  Serial.print(" | Temperature: ");
  Serial.print(temperature, 2);
  Serial.println(" C");

  // Send temperature to ESP32
  espSerial.println(temperature, 2);

  delay(1000);
}