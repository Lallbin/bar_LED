#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN 0
#define NUM_LEDS 4
#define POT_PIN 28
#define ONOFF_PIN 1
#define MODE_PIN 2

struct RGB {
  int r;
  int g;
  int b;
};

unsigned long pt_lamp = 0;
unsigned long pt_cruiser = 0;
int i = 0;

int lastButtonState = LOW;
int buttonState;
int lastSwitchState = LOW;
int switchState;
int lastKnobState = 0;
int knobState;

int red = 0;
int green = 0;
int blue = 0;
int hue = 0;
float saturation = 1.0;
int brightness = 100;
RGB color;

const int updateLampDelay = 10;
unsigned long lastLampTime = 0;

int num_modes = 3;
int lastMode = 2;
int mode = 0;
const int buttonDelay = 50;
unsigned long lastButtonTime = 0;

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

RGB hslToRgb(float H, float S, float L) {
  float C = (1 - fabs(2 * L - 1)) * S;      // Chroma
  float X = C * (1 - fabs(fmod(H / 60.0, 2) - 1));
  float m = L - C/2;

  float R1, G1, B1;

  if (H < 60)      { R1 = C; G1 = X; B1 = 0; }
  else if (H < 120){ R1 = X; G1 = C; B1 = 0; }
  else if (H < 180){ R1 = 0; G1 = C; B1 = X; }
  else if (H < 240){ R1 = 0; G1 = X; B1 = C; }
  else if (H < 300){ R1 = X; G1 = 0; B1 = C; }
  else             { R1 = C; G1 = 0; B1 = X; }

  RGB c;

  c.r = (R1 + m) * 255;
  c.g = (G1 + m) * 255;
  c.b = (B1 + m) * 255;

  return c;
}

void setup() {
  strip.begin();
  strip.setBrightness(50); // 0-255, keep low for testing
  strip.show(); // all off initially
  pinMode(ONOFF_PIN, INPUT_PULLUP);
  pinMode(MODE_PIN, INPUT_PULLUP);
  
  Serial.begin(115200);

}

void loop() {
  lastButtonState = buttonState;

  switchState = digitalRead(ONOFF_PIN);
  buttonState = digitalRead(MODE_PIN);
  knobState = analogRead(POT_PIN);

  if (switchState == HIGH){

    if (millis() - lastLampTime > updateLampDelay){
      // HUE mode
      if (mode == 0){
        hue = int(knobState*360 / 1023);
        saturation = 1.0;
        brightness = 100;
      }
      // SATURATION mode
      else if (mode == 1){
        saturation = float(knobState) / 1023;
      }
      // LIGHTNESS mode
      else if (mode == 2){
        brightness = pow(float(knobState) / 1023, 2.2) * 255;
      }

      lastLampTime = millis();
    }
    if ((buttonState == HIGH) && (lastButtonState == LOW)){
      mode += 1;
      if (mode >= num_modes){mode = 0;}
    }
  }
  else{brightness = 0;}


  // Set LED colors
  color = hslToRgb(hue, saturation, 0.5);
  red = color.r;
  green = color.g;
  blue = color.b;
  strip.setBrightness(brightness);
  for (i = 0; i < NUM_LEDS; i++){strip.setPixelColor(i, strip.Color(red, green, blue));}
  strip.show();

}
