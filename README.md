# Oscilloscope-simulator
Generating waveform and reading it using two esp32s.


## Bill of Materials
The project needs 2 esp32s (I used a wroom 32 as waveform generator and a xiao c3 as the oscilloscope), 0.96 inch oled display, 4 push buttons, HW-040 rotary encoder, breadboard and jumper wires.
No soldering needed.

## Description
One microcontroller outputs an analog signal(therefore it has to have DAC), while the other one reads it and displays it as a waveform on the oled display.
The signal is NOT true AC (and should not be). It is a DC signal oscillating between 0V and 3.3V.
To the generator microcontroller are connected 4 buttons. Using these, the waveform type can be selected.
Waveform types(in order): sine, triangle, rectangle, ramp.

The oscilloscope displays the frequency, voltage, and how much time the screen shows (in ms). 
The latter can be manipulated whith the zoom function using the rotary encoder. (just like on a real oscilloscope)
Screen can be frozen using the encoder's button.

## Code features

### Waveform generator
Initialisation and saving in memory all 4 waveforms in the setup function so they can be outputted instantly.
Generating a 19.5 Hz frequency.

### Oscilloscope
Sampling: Captures 256 samples per frame and measures the sample rate.
Measurements: Calculating frequency and canceling noise.
Controls: Zooming and freezing in time using interrupts and debouncing.

## Possible future updates
Displaying the measured waveform on a webserver.
Using DMA and ESP-IDF for more efficient implementation.

## Wiring

Both esp32's have to share a common GND to have the same referance point when calculating voltage.
Having the same VIN/VBUS(5V) rails is also possible, this eliminates the need of 2 usb cables.

Analog signal:     Waveform generator GPIO 26 -> Oscilloscope GPIO 2(A0)

### Waveform generator
Buttons (one pin): sinBut -> GPIO 33
                    triBut -> GPIO 32
                    recBut -> GPIO 25
                    rampBut -> GPIO 27
                    (other pin) -> GND


### Oscilloscope
Oled display:       SCL -> GPIO 7
                    SDA -> GPIO 6
                    GND -> GND
                    VCC -> 3V3

Rotary encoder:     GND -> GND
                    + -> 3V3
                    SW -> GPIO 21
                    DT -> GPIO 4
                    CLK -> GPIO 5


## Dependencies
Adafruit_GFX, Adafruit_SSD1306, Wire (Only for the oscilloscope)

## Installation

### Prerequisites
1. Download and install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the ESP32 board package in the Arduino IDE (follow [Espressif's official guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) if you haven't done this before).

### Setup Steps
1. **Clone the repository:**
   ```bash
   git clone (https://github.com/SzekelyK05/Oscilloscope-simulator.git)

(Or download the repository as a ZIP file and extract it).
2. Open the sketch: Open the src/main.ino file in the Arduino IDE.
3. Install dependencies: Go to Tools > Manage Libraries... in the Arduino IDE, search for and install the following:

        Adafruit GFX Library
        Adafruit SSD1306

Configure your board:

Go to Tools > Board and select ESP32 Dev Module (or your specific ESP32 variant).

Go to Tools > Port and select the USB port your ESP32 is connected to.

Flash the firmware: Click the Upload button to compile and push the code to your board.

Repeat for the other microcontroller.
