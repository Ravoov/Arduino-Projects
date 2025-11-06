// Morse code mapping
const int dotDuration = 200; // milliseconds
const int dashDuration = dotDuration * 3;
const int symbolSpace = dotDuration;
const int letterSpace = dotDuration * 3;
const int wordSpace = dotDuration * 7;

const int ledPin = LED_BUILTIN;

String message = "HELLO WORLD";

const char* morseCode[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",     // A-I
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",   // J-R
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."           // S-Z
};

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  transmitMessage(message);
  delay(10000); // Wait 10 seconds before repeating
}

void transmitMessage(String msg) {
  msg.toUpperCase();
  for (int i = 0; i < msg.length(); i++) {
    char c = msg.charAt(i);
    if (c >= 'A' && c <= 'Z') {
      String code = morseCode[c - 'A'];
      for (int j = 0; j < code.length(); j++) {
        if (code.charAt(j) == '.') {
          blink(dotDuration);
        } else if (code.charAt(j) == '-') {
          blink(dashDuration);
        }
        delay(symbolSpace);
      }
      delay(letterSpace - symbolSpace); // Adjust for last symbol space
    } else if (c == ' ') {
      delay(wordSpace);
    }
  }
}

void blink(int duration) {
  digitalWrite(ledPin, HIGH);
  delay(duration);
  digitalWrite(ledPin, LOW);
  delay(dotDuration); // Space between dots and dashes
}
