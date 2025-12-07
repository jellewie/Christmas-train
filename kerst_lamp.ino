/*
  Program written by JelleWho
  Board: https://dl.espressif.com/dl/package_esp32_index.json
  DOIT ESP32 DEVKIT V1
*/
#include <FastLED.h>
const int TotalLEDs = 276;                         //The total amounts of LEDs in the strip
const byte PAO_LED = 25;                            //Where the <LED strip> is connected to
const byte PDI_Dip[] = {36, 34, 32, 30, 22, 28, 24, 26};
CRGB LEDs[TotalLEDs];
#include "LED.h"

CRGB RED  = CRGB(200, 15 , 0  );
CRGB GRE  = CRGB(80,  200,   0);
CRGB BLU  = CRGB(0,   0,   255);
CRGB YEL  = CRGB(255, 110, 0  );

void setup() {
  for (byte i = 0; i < (sizeof(PDI_Dip) / sizeof(PDI_Dip[0])); i++)
    pinMode(PDI_Dip[i], INPUT_PULLUP);
  pinMode(PAO_LED, OUTPUT);
  FastLED.addLeds<WS2812B, PAO_LED, GRB>(LEDs, TotalLEDs);  //Set the LED type and such
  for (int i = 1; i >= 0; i = i - 1) {              //Blink on boot
    fill_solid(&(LEDs[0]), TotalLEDs, CRGB(i, i, i));
    FastLED.show();                                                   //Update
    delay(100);
  }
  AdjustBrightness();
  Fill(120, 105, RED);                            //Main train frame
}
void loop() {
  bool DoUpdate = false;
  EVERY_N_MILLISECONDS(250) {
    AdjustBrightness();
  }
  EVERY_N_MILLISECONDS(100) {
    static int counter1;
    Move(0 , 36, GRE, 4, 7, &counter1);       //Rails
    static int counter7;
    Move(112, 8, YEL, 3, 1, &counter7, true); //Small wheel 2 (left)
    static int counter6 = 4;
    Move(104, 8, YEL, 3, 1, &counter6, true); //Small wheel 1 (right-ish)
    static int counter5 = 3;
    Move(87, 17, YEL, 4, 2, &counter5, true); //Big wheel 1 (left-ish)
    static int counter4 = 2;
    Move(70, 17, YEL, 4, 2, &counter4, true); //Big wheel 2
    static int counter3 = 1;
    Move(53, 17, YEL, 4, 2, &counter3, true); //Big wheel 3
    static int counter2 = 0;
    Move(36, 17, YEL, 4, 2, &counter2, true); //Big wheel 4 (right)
    DoUpdate = true;
  }
  EVERY_N_MILLISECONDS(250) {
    static int counter9 = 3;
    Move(240, 11, CRGB(100, 100, 100), 1, 9, &counter9, true);          //Smoke High
    int counter9b = counter9 - 4;
    Move(240, 11, CRGB(200, 150, 100), 1, 3, &counter9b, true, false);
    int counter9c = counter9 - 1;
    Move(240, 11, CRGB(80 , 80 , 160), 1, 3, &counter9c, true, false);

    static int counter8;
    Move(225, 15, CRGB(100, 100, 100), 2, 6, &counter8);                //Smoke low
    int counter8b = counter8 + 1;
    Move(225, 15, CRGB(180, 140, 100), 2, 2, &counter8b, false, false);
    int counter8c = counter8 + 3;
    Move(225, 15, CRGB(100, 100, 140), 2, 2, &counter8c, false, false);
    DoUpdate = true;
  }
  EVERY_N_MILLISECONDS(500) {
    static int counter10;
    Move(251, 8, CRGB(255, 150, 10 ), 2, 3, &counter10, true);          //Package 1
    static int counter11 = 1;
    Move(259, 9, CRGB(0  , 0  , 255), 2, 3, &counter11, false);         //Package 2
    static int counter12 = 2;
    Move(268, 8, CRGB(255, 0  , 0  ), 2, 3, &counter12, true);          //Package 3
  }
  EVERY_N_MILLISECONDS(250) {
    static int counter10b;
    Move(251, 8, CRGB(255, 0  , 255), 1, 2, &counter10b, false, false); //Package 1
    static int counter11b = 3;
    Move(259, 9, CRGB(0  , 255, 0  ), 1, 2, &counter11b, true, false);  //Package 2
    static int counter12b = 4;
    Move(268, 8, CRGB(0  , 255, 0  ), 1, 2, &counter12b, false, false); //Package 3
  }
  //Measure leds code (each 10th leds is red, each 5th is blue
  //  for (int i = 100; i + 10 <= TotalLEDs; i = i + 10) {
  //    Serial.println(i);
  //    Fill(i - 5, 1, CRGB(0, 255, 0));
  //    Fill(i, 1, CRGB(255, 0, 0));
  //  }
  if (DoUpdate)
    FastLED.show();
}
void AdjustBrightness() {
  byte brightness = 0b00000000;
  for (byte i = 0; i < (sizeof(PDI_Dip) / sizeof(PDI_Dip[0])); i++) {
    if (digitalRead(PDI_Dip[i]) == LOW)
      bitWrite(brightness, i, 1);
  }
  if (brightness == 0) brightness = 1;
  FastLED.setBrightness(brightness);
}
