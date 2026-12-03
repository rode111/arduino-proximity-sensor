#define TRIG_PIN 9
#define ECHO_PIN 10
#define BUZZER_PIN 6
#define RED_LED 4
#define GREEN_LED 7

long duration;
int distance;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  // Default state
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
}

void loop() {
  // ---- Ultrasonic trigger ----
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // ---- Read distance ----
  duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // ---- Radar logic (15 cm) ----
  if (distance > 0 && distance < 15) {
    // Object in range
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

    int beepDelay = map(distance, 15, 3, 600, 80);
    beepDelay = constrain(beepDelay, 80, 600);

    tone(BUZZER_PIN, 2000);  // Beep ON
    delay(40);
    noTone(BUZZER_PIN);      // Beep OFF
    delay(beepDelay);

  } else {
    // Object out of range
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);

    noTone(BUZZER_PIN);
    delay(100);
  }
}
