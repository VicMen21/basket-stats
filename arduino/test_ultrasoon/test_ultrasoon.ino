const int TRIG_PIN = 9;   
const int ECHO_PIN = 10;  

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  int afstand = leesAfstand();

  Serial.print("Afstand: ");
  Serial.print(afstand);
  Serial.println(" cm");

  delay(200);
}


int leesAfstand() {
  
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  
  long tijd = pulseIn(ECHO_PIN, HIGH, 30000);

  
  int cm = tijd * 0.0343 / 2;
  return cm;
}