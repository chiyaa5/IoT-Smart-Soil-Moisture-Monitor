#include <SoftwareSerial.h>

// Pins
const int sensorPin = A0;
const int redLedPin = 8;
const int greenLedPin = 9;

// SoftwareSerial for ESP8266 ESP-01 (RX = Pin 2, TX = Pin 3)
SoftwareSerial espSerial(2, 3);

// Wi-Fi & ThingSpeak Credentials
String wifiSSID = " ";
String wifiPass = " ";
String apiKey   = "RXP8SNOZOZLDRKYY";

const int dryThreshold = 40; // Below 40% is considered dry

void setup() {
  pinMode(redLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);

  Serial.begin(9600);
  espSerial.begin(9600);

  Serial.println("Initializing ESP8266...");
  sendATCommand("AT", 1000);
  sendATCommand("AT+CWMODE=1", 1000);
  sendATCommand("AT+CWJAP=\"" + wifiSSID + "\",\"" + wifiPass + "\"", 4000);
}

void loop() {
  // 1. Read analog value (0 - 1023) and convert to percentage
  int rawValue = analogRead(sensorPin);
  int moisturePercent = map(rawValue, 0, 1023, 0, 100);

  Serial.print("Soil Moisture: ");
  Serial.print(moisturePercent);
  Serial.println("%");

  // 2. Control Alert LEDs
  if (moisturePercent < dryThreshold) {
    digitalWrite(redLedPin, HIGH);
    digitalWrite(greenLedPin, LOW);
    Serial.println("Status: SOIL DRY - Alert ON");
  } else {
    digitalWrite(redLedPin, LOW);
    digitalWrite(greenLedPin, HIGH);
    Serial.println("Status: SOIL MOIST - OK");
  }

  // 3. Send Data to ThingSpeak via ESP8266 AT Commands
  uploadToThingSpeak(moisturePercent);

  // ThingSpeak free tier requires a 15-second delay between updates
  delay(15000);
}

void uploadToThingSpeak(int moisture) {
  String cmd = "AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80";
  sendATCommand(cmd, 2000);

  String getStr = "GET /update?api_key=" + apiKey + "&field1=" + String(moisture) + "\r\n";
  String sendCmd = "AT+CIPSEND=" + String(getStr.length());

  sendATCommand(sendCmd, 1000);
  sendATCommand(getStr, 2000);
  sendATCommand("AT+CIPCLOSE", 1000);
}

void sendATCommand(String command, int timeout) {
  Serial.print("Sending: ");
  Serial.println(command);
  espSerial.println(command);
  delay(timeout);
}