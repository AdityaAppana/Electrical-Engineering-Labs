/*
 * 6-Bit SAR ADC Controller (Variable Frequency)
 * Reads a comparator, generates a 6-bit digital value, and outputs to a DAC.
 */

// --- Configuration ---
float targetFrequency = 54; // <-- CHANGE THIS VALUE to set your desired Hz

// Calculated delay variables
unsigned long stepDelayMillis = 0;
unsigned long stepDelayMicros = 0;

// --- Pin Definitions ---
const int compPin = 2;  // Input from the Voltage Comparator


// Output pins for the 6-bit DAC (From MSB to LSB)
const int pinBit5 = 8;
const int pinBit4 = 7;
const int pinBit3 = 6;
const int pinBit2 = 5;
const int pinBit1 = 4;
const int pinBit0 = 3;
//abcdefghijklmnopqrstuvwxyz
// Array for easier looping over DAC pins
const int dacPins[6] = {pinBit5, pinBit4, pinBit3, pinBit2, pinBit1, pinBit0};

void setup() {
  // Increased baud rate to prevent Serial printing from slowing down high frequencies
  Serial.begin(115200); 

  // --- Calculate Delays ---
  // 1. How many total milliseconds per conversion? (e.g., 25Hz = 40ms)
  float totalPeriodMs = 1000.0 / targetFrequency;
  
  // 2. Divide by 6 because the SAR algorithm takes 6 steps
  float msPerStep = totalPeriodMs / 6.0;
  
  // 3. Separate the whole milliseconds from the fractional microseconds
  stepDelayMillis = (unsigned long)msPerStep;
  stepDelayMicros = (unsigned long)((msPerStep - stepDelayMillis) * 1000.0);

  // Set comparator pin as input
pinMode(compPin, INPUT_PULLUP);

  // Set all 6 DAC pins as outputs and initialize to LOW (0V)
  for (int i = 0; i < 6; i++) {
    pinMode(dacPins[i], OUTPUT);
    digitalWrite(dacPins[i], LOW);
  }
}

void loop() {
  byte sarValue = 0; // Starts at 000000

  // The SAR Loop: 6 clock cycles, testing from MSB (Bit 5) down to LSB (Bit 0)
  for (int i = 5; i >= 0; i--) {
    
    // 1. Make a guess: Set the current bit to 1
    bitSet(sarValue, i);

    // 2. Output the current guess to the DAC pins
    updateDAC(sarValue);

    // 3. Wait for the DAC and Comparator to settle using our calculated delays
    delay(stepDelayMillis);
    delayMicroseconds(stepDelayMicros);

    // 4. Read the comparator's verdict
    int compState = digitalRead(compPin);

    // If the comparator reads LOW, our guess was too high. Clear it back to 0.
    if (compState == LOW) {
      bitClear(sarValue, i);
    }
  }

  // Ensure DAC reflects the final correct value
  updateDAC(sarValue);

  // Print the decimal value (0 to 63)
  Serial.println(sarValue);
}

/*
 * Helper function to write the 6 bits out to the 6 physical Arduino pins.
 */
void updateDAC(byte val) {
  for (int i = 0; i < 6; i++) {
    int bitPosition = 5 - i; 
    int bitState = bitRead(val, bitPosition); 
    digitalWrite(dacPins[i], bitState);
  }
}