#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int adcPin = A1;
const int numSamples = 128;
int waveBuffer[numSamples];

unsigned long lastSampleTime = 0;
const int sampleIntervalUs = 800;

const int triggerTimeoutMs = 100;

void setup() {
  Serial.begin(115200);
  
  analogReadResolution(12);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  Wire.setClock(400000); 
  
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {

  unsigned long waitStart = millis();

  while (analogRead(adcPin) > 1900 && (millis() - waitStart < triggerTimeoutMs)) {}

  while (analogRead(adcPin) < 2200 && (millis() - waitStart < triggerTimeoutMs)) {}

  //capture
  lastSampleTime = micros(); 
  for (int i = 0; i < numSamples; i++) {
    while (micros() - lastSampleTime < sampleIntervalUs) {}
    lastSampleTime = micros();
    waveBuffer[i] = analogRead(adcPin);
  }

  //display serial monitor
  for (int i = 0; i < numSamples; i++) {
        float voltage = (waveBuffer[i] / 4095.0) * 3.3;
        
        Serial.print("Min:0.0, ");
        Serial.print("Max:3.3, ");
        
        Serial.print("Input_Signal(V):");
        Serial.println(voltage);
      }
  

  //display oled
  display.clearDisplay();

  for (int i = 0; i < numSamples - 1; i++) {
    int y1 = map(waveBuffer[i], 0, 4095, 63, 0);
    int y2 = map(waveBuffer[i+1], 0, 4095, 63, 0);
    
    display.drawLine(i, y1, i + 1, y2, SSD1306_WHITE);
  }

  display.display();
}