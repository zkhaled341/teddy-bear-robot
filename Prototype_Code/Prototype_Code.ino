// Minimal: run forward for 2s, stop.
const int IN1 = 9; // AIN1 or IN1
const int IN2 = 8; // AIN2 or IN2
const int EN = 5; // PWMA or ENA (PWM-capable pin)

void setup() {
pinMode(IN1, OUTPUT);
pinMode(IN2, OUTPUT);
pinMode(EN, OUTPUT);

// Forward

}

void loop() {

digitalWrite(IN1, HIGH);
digitalWrite(IN2, LOW);
analogWrite(EN, 255); // full speed

delay(10000); // run 10 seconds

// Stop
analogWrite(EN, 0);
// (Optional brake: set both LOW or both HIGH)
digitalWrite(IN1, LOW);
digitalWrite(IN2, LOW);
// do nothing
}