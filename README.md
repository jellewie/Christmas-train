# Chrismas train
This is the source code for a chrismas train i modified to run on WS2812B LEDs.

It's written in Arduino so should be easy to get into. If you run into issues you can create a github ticket and I can see if I can fix it /include the required information.

1. optain an WS2812B led strip
2. Remove the old leds, and weave the leds thought the unit. in 'Arduini.ino/loop' you can see the format i used.
"Move(0 , 36, GRE, 4, 7, &counter1);       //Rails" == Starting from LED 0, use 36 LEDs for the animation rails
they LEDs cam be cut and soldered with some extension wires to jump to another section.
3. program your board with the code I provided (I've used an arduino mega, but others should work too). 

- Wire pin 25 (PAO_LED) to the datapin of the first WS2812B
- Wire the 8 dip switches up to pins 36, 34, 32, 30, 22, 28, 24, 26 (PDI_Dip). This binary represent the brightness
- Each LED can draw up to 0.3W, with 276 LEDS thats about 83W at full brightness. I recommend setting it low.

https://www.youtube.com/watch?v=Y0dzIvPiyiU 


