// Receiver code
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);  //
const int rxPin = 2;

// Variables to save bits and message
int bits[5];
int i = 4;
String message = "";

// Variables to control the state of the receiver, either idle or receiving
bool receiving = false;
String controlBuffer = "";
bool special = false;

char bitsToChar(int bits[5]) {
    int value = 0;

    Serial.print("Bits received: ");
    for (int i = 4; i >= 0; i--) {
      Serial.print(bits[i]);
      Serial.print(" ");
    }
    Serial.println("");

    // Rebuild the 5-bit number from the array
    for (int i = 4; i >= 0; i--) { // MSB first
        value <<= 1;
        value |= bits[i] & 1;     // make sure we only use 0 or 1
    }

    // Map value to character
    if (value <= 25) {
        return 'A' + value;   // 0..25 -> A..Z
    } else {
        switch (value) {
            case 26: return '-';
            case 27: return ',';
            case 28: return '.';
            case 29: return '/';
            case 30: return '(';
            case 31: return ')';
            default: return '?'; // error fallback
        }
    }
}

void cleanArray() {
  for (int i = 0; i < 5; i++) {
    bits[i] = 0;
  }
}

void verifyMessage() {
  // 1. Verifying if i is -1
  if (i == -1) {
    // If this happens, it means we have 5 bits on the array saved
    // Now, we need to convert the array to a whole character
    char c = bitsToChar(bits);

    // And just for clean code, clean the array
    cleanArray();

    // Reseting index to 4
    i = 4;

    // If we are not in receive mode, we add this to the controlBuffer variable
    if (receiving == false) {
      controlBuffer += c;

      if (controlBuffer.length() > 5) {
        controlBuffer.remove(0, 1);
      }

      if (controlBuffer == "START") {
        receiving = true;
        controlBuffer = "";
        message = "";
        lcd.clear();
        lcd.setCursor(0, 0);
      }

      return;
    }

    // If we are in receive mode, we handle each character as part of the message

    // If char is '/', we treat is as an special character
    if (special == false && c == '/') {
      special = true;
      return;
    }

    if (special == true) {
      special = false;

      if (c == 'S') {
        receiving = false;
        message = "";
        return;
      }
      else {
        message += '/';
        message += c;
        lcd.print('/');
        lcd.print(c);
        return;
      }
    }

    message += c;
    
    // Print the actual info in the message
    Serial.println(message);
    lcd.print(c);
  }
}

void setup() {
  pinMode(rxPin, INPUT);
  Serial.begin(9600);

  // LCD Setup
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
}

void loop() {
  // Reading actual state
  int actualState = digitalRead(rxPin);
  Serial.println(actualState);

  Serial.print("Estado: ");
  Serial.println(receiving);

  Serial.print("Buffer: ");
  Serial.println(controlBuffer);

  Serial.print("Special: ");
  Serial.println(special);

  if (actualState == HIGH) {
    // Wait for 1.5 seconds
    delay(1500);

    // Reading the bit from transmitter
    int bit = digitalRead(rxPin);
    Serial.print("Bit received: ");
    Serial.println(bit);

    // Saving it in the array
    bits[i] = bit;
    i--;

    // Verifying the state of the message
    verifyMessage();

    // Wait 0.6 seconds
    delay(600);
  }
}

