void Fill(int From, int Amount, CRGB Color) {
  fill_solid(&(LEDs[From]), Amount, Color);
}
void Flash(int From, int Amount, CRGB Color, CRGB Color2 = CRGB(0, 0, 0));
void Flash(int From, int Amount, CRGB Color, CRGB Color2) {
  if (LEDs[From] != Color)
    fill_solid(&(LEDs[From]), Amount, Color);
  else
    fill_solid(&(LEDs[From]), Amount, Color2);
}
void Move(int From, int Amount, CRGB Color, byte Sets, int Length, int *Counter, bool Reverse = false, bool Reset = true);
void Move(int From, int Amount, CRGB Color, byte Sets, int Length, int *Counter, bool Reverse, bool Reset) {
  //From = The first LED to do the animation on
  //Amount = The amount of LEDS to do the animation on
  //Color = the RGB value to use
  //Sets = The amount of sets going around
  //Length = How long each set would be
  //Counter = a pointer to a counter where we keep track of how far we are
  //Reverse = Reverse the animation direction
  //Reset = reset the LED color with every call (do not use if using overlapping moves)
  //Example:
  //  static int counter;
  //  Move(5, 10, CRGB(0, 1, 0), 2, 2, &counter);

  int Count = *Counter;
  if (Reverse)
    Count = Amount - Count - 1;
  if (Reset)
    fill_solid(&(LEDs[From]), Amount, CRGB(0, 0, 0));
  int poss[Sets];                                           //Array for saving the positions of the sections
  for (int i = 0; i < Sets; i++) {                          //Beginning of the loop which will send each position and length
    poss[i] = Count + Amount * i / Sets;                    //This will calculate each position by adding the offset times the position number to the first position
    int posX;                                               //This is the variable which will be used for sending position start
    if (poss[i] >= Amount) {                                //To see if the position is to bigger than the total amount
      posX = From + poss[i] - Amount;                       //Subtract the total amount of LEDs from the position number
    } else {                                                //Otherwise it will just use the position data without modifying it
      posX = From + poss[i];                                //Just use the position number
    }
    if (posX <= From + Amount - Length) {                   //If the whole section ends before the total amount is reached it will just us the normal way of setting the LEDs
      fill_solid(&(LEDs[posX]), Length, Color);             //With the standard fill solid command from FastLED, LEDs[posX] PosX stands for beginning position, Amount will stand for the size of the sections and the last one is the color
    } else {
      int calc1 = (From + Amount) - posX;                   //Calculates the amount of LEDs which need to be set from the beginning
      fill_solid(&(LEDs[posX]), calc1, Color);              //Fills the LEDs at the end of the strip
      fill_solid(&(LEDs[From]), (Length - calc1), Color);   //Fills the LEDs at the beginning of the strip
    }
  }
  *Counter += 1;
  if (*Counter >= Amount) {
    *Counter = *Counter - Amount;
  }
}
