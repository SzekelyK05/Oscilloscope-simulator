const int sinBut = 33;
const int triBut = 32;
const int recBut = 25;
const int rampBut = 27;

const int dacPin = 26;
const int numSamples = 256;

uint8_t sineWave[numSamples];
uint8_t triangleWave[numSamples];
uint8_t rectangleWave[numSamples];
uint8_t rampWave[numSamples];

unsigned long lastSampleTime = 0;
const int sampleDelayUs = 200;

int state;
int lastState = -1;

void setup() {
  Serial.begin(115200);

  pinMode(sinBut, INPUT_PULLUP);
  pinMode(triBut, INPUT_PULLUP);
  pinMode(recBut, INPUT_PULLUP);
  pinMode(rampBut, INPUT_PULLUP);

  //sineWave
  for (int i = 0; i < numSamples; i++) {
    sineWave[i] = (uint8_t)(127.5 + 127.5 * sin(2.0 * PI * i / numSamples));
  }

  //triangle wave
  for (int i = 0; i < numSamples; i++) {
    if (i < 128) {
      triangleWave[i] = i * 2;
    } else {
      triangleWave[i] = 255 - ((i - 128) * 2);
    }
  }

  //rectangle wave
  for (int i = 0; i < numSamples; i++) {
    if(i < 128)
      rectangleWave[i] = 255;
    else
      rectangleWave[i] = 0;
  }

  //ramp wave
  for (int i = 0; i < numSamples; i++) {
    rampWave[i] = i;
  }

  state = 0;

}

void loop() {

  if(digitalRead(sinBut) == LOW)
    state = 0;
  else if(digitalRead(triBut) == LOW)
    state = 1;
  else if(digitalRead(recBut) == LOW)
    state = 2;
  else if(digitalRead(rampBut) == LOW)
    state = 3;

  if (state != lastState) {
    if (state == 0) Serial.println("Wave: Sine");
    if (state == 1) Serial.println("Wave: Triangle");
    if (state == 2) Serial.println("Wave: Rectangle");
    if (state == 3) Serial.println("Wave: Ramp");
    lastState = state;
  }

  static int sampleIndex = 0;

  
  if (micros() - lastSampleTime >= sampleDelayUs)
  {
    lastSampleTime = micros();

    switch(state)
    {
      //sine
      case 0:
        dacWrite(dacPin, sineWave[sampleIndex]);
      break;

      //triangle
      case 1:
        dacWrite(dacPin, triangleWave[sampleIndex]);
      break;

      //rectangle
      case 2:
        dacWrite(dacPin, rectangleWave[sampleIndex]);
      break;

      //ramp
      case 3:
        dacWrite(dacPin, rampWave[sampleIndex]);
      break;

      default:
      break;
    }

    sampleIndex = (sampleIndex + 1) % numSamples;

  }
}
