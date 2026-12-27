/*
 * Constant 6-Bit Output: 111111 (Decimal 63)
 * Outputs a constant HIGH signal to pins 8, 7, 6, 5, 4, 3.
 */

// Define the output pins
const int dacPins[6] = {8, 7, 6, 5, 4, 3}; // Index 0 = MSB, Index 5 = LSB

void setup() {
  // Configure all 6 pins as OUTPUTs
  for (int i = 0; i < 6; i++) {
    pinMode(dacPins[i], OUTPUT);
  }
}

void loop() {
  // Turn all 6 pins HIGH to represent binary 111111
  for (int i = 0; i < 6; i++) {
    digitalWrite(dacPins[i], LOW);
  }
  
  // A small delay so the loop doesn't run at maximum speed unnecessarily 
  delay(100); 
}