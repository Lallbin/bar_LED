#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN 0
#define NUM_LEDS 4
#define POT_PIN 28
#define ONOFF_PIN 1
#define MODE_PIN 2


unsigned long pt_lamp = 0;
unsigned long pt_cruiser = 0;
int i = 0;
int brightness = 0;
int brightness_test = 0;

int lastButtonState = LOW;
int buttonState = LOW;
int lastSwitchState = LOW;
int switchState = LOW;
int lastKnobState = 0;
int knobState;

const int updateLampDelay = 10;
unsigned long lastLampTime = 0;

int lastMode = 2; // 0: RED   1: GREEN   2: BLUE
int mode = 0; 
unsigned long lastDebounceTime = 0;
const int debounceDelay = 50;




Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();
  strip.setBrightness(50); // 0-255, keep low for testing
  strip.show(); // all off initially
  pinMode(ONOFF_PIN, INPUT_PULLUP);
  pinMode(MODE_PIN, INPUT_PULLUP);
  
  Serial.begin(115200);

}

void loop() {

  switchState = digitalRead(ONOFF_PIN);
  buttonState = digitalRead(MODE_PIN);
  knobState = analogRead(POT_PIN);

  if (switchState == HIGH){
    if (millis() - lastLampTime > updateLampDelay){
      if (mode == 0){   // RED mode
        for (i=0; i<NUM_LEDS; i++){strip.setPixelColor(i, strip.Color(brightness_test, brightness_test, brightness_test));}
      }
    }
  }
  else{brightness = 0;}






  
  if (millis() - pt_lamp > 10) {

    buttonState = digitalRead(ONOFF);
    if (buttonState){brightness_test = int(knob*255 / 1023);}
    else{brightness_test = 0;}

    for (i=0; i<4; i++){
      strip.setPixelColor(i, strip.Color(brightness_test, brightness_test, brightness_test));
    }
    strip.show();
    
    

    pt_lamp = millis();
  }

  knob = analogRead(POT);
  
  if (millis() - pt_cruiser > 100) {
    pt_cruiser = millis();
  }

}
