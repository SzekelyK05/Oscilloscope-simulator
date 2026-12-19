#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int SW = 21;
const int CLK = 5;
const int DT = 4;
const int adcPin = A0;

const int numSamples = 256;
int waveBuffer[numSamples];

const int intervalsUs[] = {50, 100, 200, 400, 800};
const int numZoom = 5;
volatile int zoom = numZoom - 1;
volatile bool frozen = false;

float sampleRate = 0;
float frequency = 0;
int vpp = 0;
int triggerIndex = 0;

void IRAM_ATTR onEncoder() { //zooming
  static unsigned long last = 0;
  unsigned long now = micros();
  if (now - last < 3000) return;
  last = now;
  int z = zoom + (digitalRead(DT) ? -1 : 1);
  if (z >= 0 && z < numZoom) zoom = z;
}

void IRAM_ATTR onButton() { //screen freezing
  static unsigned long last = 0;
  unsigned long now = millis();
  if (now - last < 250) return;
  last = now;
  frozen = !frozen;
}

void capture()
{
  unsigned long interval = intervalsUs[zoom];
  unsigned long start = micros();
  unsigned long next = start;
  unsigned long lastTime = start;

  for(int i = 0; i < numSamples; i++)
  {
    while ((long)(micros() - next) < 0) {}
    lastTime = micros();
    waveBuffer[i] = analogReadMilliVolts(adcPin);
    next += interval;
  }
  
  sampleRate = (numSamples - 1) * 1000000.0 / (lastTime - start);
}

void measure() {
  int lowest = waveBuffer[0], highest = waveBuffer[0];
  for (int i = 1; i < numSamples; i++) {
    lowest = min(lowest, waveBuffer[i]);
    highest = max(highest, waveBuffer[i]);
  }
  vpp = highest - lowest;
  frequency = 0;
  triggerIndex = 0;
  if (vpp < 100) return; // noise

  int middle = (lowest + highest) / 2;
  int low = middle - vpp / 4;
  bool armed = false;
  int crossings = 0, first = 0, last = 0;

  for (int i = 0; i < numSamples; i++) {
    if (waveBuffer[i] < low) armed = true;
    if (armed && waveBuffer[i] >= middle) { // rising crossing
      if (crossings == 0) first = i;
      last = i;
      crossings++;
      armed = false;
    }
  }

  if (crossings > 0 && first <= numSamples - SCREEN_WIDTH)
    triggerIndex = first;
  if (crossings >= 2)
    frequency = (crossings - 1) * sampleRate / (last - first);
}

int toY(int mv) {
  return map(constrain(mv, 0, 3000), 0, 3000, 63, 10);
}

void draw() {
  display.clearDisplay();
  display.setCursor(0, 0);
  if (frequency > 0) display.print(frequency, frequency < 1000 ? 1 : 0);
  else display.print("--");
  display.print("Hz ");
  display.print(vpp / 1000.0, 2);
  display.print("V ");
  display.print(SCREEN_WIDTH * 1000.0 / sampleRate, 1);
  display.print("ms");

  for (int x = 0; x < SCREEN_WIDTH - 1; x++) {
    int i = triggerIndex + x;
    display.drawLine(x, toY(waveBuffer[i]), x + 1, toY(waveBuffer[i + 1]), SSD1306_WHITE);
  }
  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(CLK, INPUT_PULLUP);
  pinMode(DT, INPUT_PULLUP);
  pinMode(SW, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(CLK), onEncoder, FALLING);
  attachInterrupt(digitalPinToInterrupt(SW), onButton, FALLING);


  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.setTextColor(SSD1306_WHITE);
}

void loop() {

  if (frozen) {
    delay(20);
    return;
  }
  capture();
  measure();
  draw();
  Serial.printf("%.0f samples/s\n", sampleRate);
}
