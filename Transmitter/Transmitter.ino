const String message = "STARTHELLO/A/S"; // your characters must be in A-Z or special symbols
const int txPin = 2;

// Encode a char into 5-bit array
bool charTo5Bits(char c, uint8_t bits[5]) {
    uint8_t value;

    if (c >= 'A' && c <= 'Z') {
        value = c - 'A';          // 0..25
    } else {
        switch (c) {
            case '-': value = 26; break;
            case ',': value = 27; break;
            case '.': value = 28; break;
            case '/': value = 29; break;
            case '(': value = 30; break;
            case ')': value = 31; break;
            default:
                return false;     // unsupported character
        }
    }

    for (int i = 4; i >= 0; i--) {
        bits[i] = value & 1;
        value >>= 1;
    }

    return true;
}

// Send one bit with start and stop framing
void sendBit(int bit) {
  // Start bit
  digitalWrite(txPin, HIGH);
  delay(1000); // short start bit

  // Data bit
  digitalWrite(txPin, bit ? HIGH : LOW);

  // Print bit to Serial
  // Serial.print(bit);
  // Serial.print(" ");

  delay(1000); // short data bit duration

  // Stop bit
  digitalWrite(txPin, LOW);
  delay(1000); // short stop bit
}

void sendMessage() {
  // Serial.println("Sending message:");
  for (unsigned int i = 0; i < message.length(); i++) {
    char c = message.charAt(i);

    uint8_t bits[5];
    bool response = charTo5Bits(c, bits);

    if (response) {
      // Serial.print("Char ");
      // Serial.print(c);
      // Serial.print(": ");

      // Send each bit
      for (int j = 0; j < 5; j++) { // MSB first
        sendBit(bits[j]);
      }

      // Serial.println(); // new line after each character
    } else {
      // Serial.print("Unsupported char: ");
      // Serial.println(c);
    }
  }

  // Serial.println("---- End of message ----");

  // // Long delay after sending whole message
  // delay(2000); // 2 seconds pause
}

void setup() {
  Serial.begin(9600);
  pinMode(txPin, OUTPUT);
}

void loop() {
  delay(1000);
  sendMessage();
}

