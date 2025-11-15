// Pin Definitions
const int probePin = A0;       
const int redLED   = 11;
const int greenLED = 12;
const int speaker  = 10;

const int segPins[7] = {2, 3, 4, 5, 6, 7, 8};

// Letter patterns for 7-segment (HIGH = ON for common cathode)
const byte LETTER_L[7] = {LOW, LOW, LOW, HIGH, HIGH, HIGH, LOW};      // L
const byte LETTER_H[7] = {LOW, HIGH, HIGH, LOW, HIGH, HIGH, HIGH};    // H 

// Threshold for LOW/HIGH
const int THRESHOLD = 10;

void setup() {
  Serial.begin(9600);
  
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(speaker, OUTPUT);
  
  for (int i = 0; i < 7; i++) {
    pinMode(segPins[i], OUTPUT);
  }
}

int readProbe() {
  long sum = 0;
  const int samples = 5;
  
  for (int i = 0; i < samples; i++) {
    sum += analogRead(probePin);
    delay(1);
  }
  return sum / samples;
}

void displayLetter(const byte pattern[]) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segPins[i], pattern[i]);
  }
}
void setState(bool isHigh, int value) {
  digitalWrite(redLED,  isHigh ? LOW  : HIGH);
  digitalWrite(greenLED, isHigh ? HIGH : LOW);
  
  displayLetter(isHigh ? LETTER_H : LETTER_L);
  
  if (isHigh) tone(speaker, 1000);  
  else noTone(speaker);

  Serial.print(isHigh ? "HIGH: " : "LOW: ");
  Serial.println(value);
}

void loop() {
  int value = readProbe();
  setState(value > THRESHOLD, value);
  delay(100);
}
