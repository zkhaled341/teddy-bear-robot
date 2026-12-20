// Pins
const int IN1 = 9;        // AIN1/IN1
const int IN2 = 8;        // AIN2/IN2
const int EN  = 5;        // PWMA/ENA (PWM)
const int SWITCH_PIN = 2; // switch to GND, uses INPUT_PULLUP

// Timing (ms)
const unsigned long PRESTART_MS = 300;  // small delay after switch ON (<1s)
const unsigned long FWD_MS      = 400; // forward duration
const unsigned long PAUSE_MS    = 2000; // stop pause
const unsigned long REV_MS      = 50; // reverse duration

// Speed
const int PWM_FWD = 255;  // 0..255
const int PWM_REV = 255;  // 0..255

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(EN,  OUTPUT);
  pinMode(SWITCH_PIN, INPUT_PULLUP); // switch: ON=LOW, OFF=HIGH

  stopMotors();
}

void loop() {
  // Wait for switch to go from OFF(HIGH) -> ON(LOW)
  static int last = HIGH;
  int now = digitalRead(SWITCH_PIN);

  if (last == HIGH && now == LOW) {
    delay(PRESTART_MS);                 // quick start (<1s)
    if (digitalRead(SWITCH_PIN) == LOW) // still ON after debounce
      runSequence();                    // do the forward/pause/reverse once
  }
  last = now;
}

// ---- helpers ----
void runSequence() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(EN, PWM_REV);
  // delay(REV_MS);

  // forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(EN, PWM_FWD);
  delay(FWD_MS);

  stopMotors();
  delay(PAUSE_MS);

  // reverse
  // digitalWrite(IN1, LOW);
  // digitalWrite(IN2, HIGH);
  // analogWrite(EN, PWM_REV);
  // delay(REV_MS);

  stopMotors();

  // re-arm: wait until switch is turned OFF before we allow a new run
  while (digitalRead(SWITCH_PIN) == LOW) { /* idle */ }
  delay(30); // debounce OFF
}

void stopMotors() {
  analogWrite(EN, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW); // (or both HIGH to actively brake)
}