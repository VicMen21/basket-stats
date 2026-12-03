#define IR_USE_AVR_TIMER1 
#include <IRremote.hpp>

// ===== Pinnen =====
const int LDR_PIN = A0;   
const int LED_PIN = 7;   
const int KNOP_PIN = 2;    
const int TRIG_PIN = 9;   
const int ECHO_PIN = 10;
const int BUZZER_PIN = 8;
const int IR_PIN = 12;       
const int IR_START = 69;     

const int WORP_TIJD = 3000; 

// ===== Lichtpoort =====
int normaal;                     
int drempel;                       
unsigned long laatsteMeting = 0;   

// ===== Worp =====
bool worpBezig = false;            
unsigned long worpStart = 0;     
int worpAfstand = 0;              
int vorigeKnop = HIGH;            

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  pinMode(KNOP_PIN, INPUT_PULLUP);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  IrReceiver.begin(IR_PIN);

  digitalWrite(LED_PIN, HIGH);   
  delay(500);
  meetNormaal();
  Serial.println("Klaar! Druk op de knop om te gooien.");
}

void loop() {
 
  int knop = digitalRead(KNOP_PIN);
  if (knop == LOW && vorigeKnop == HIGH && worpBezig == false) {
    startWorp();
  }
  vorigeKnop = knop;

    
  if (IrReceiver.decode() == true) {
    int code = IrReceiver.decodedIRData.command;
    IrReceiver.resume();
    if (code == IR_START && worpBezig == false) {
      startWorp();
    }
  }

  if (worpBezig == true) {
    int huidig = analogRead(LDR_PIN);
    if (huidig < drempel) {
      eindeWorp(1);                         
    } else if (millis() - worpStart > WORP_TIJD) {
      eindeWorp(0);                     
    }
  } else if (millis() - laatsteMeting > 5000) {
    meetNormaal();                        
  }
}

void meetNormaal() {
  normaal = analogRead(LDR_PIN);
  drempel = normaal - 50;
  laatsteMeting = millis();
}


void startWorp() {
  worpAfstand = leesAfstand();
  worpStart = millis();
  worpBezig = true;
  Serial.print("Worp gestart vanaf ");
  Serial.print(worpAfstand);
  Serial.println(" cm");
  tone(BUZZER_PIN, 1000, 80); 
}


void eindeWorp(int raak) {
  Serial.print("SHOT,");
  Serial.print(raak);
  Serial.print(",");
  Serial.println(worpAfstand);
  worpBezig = false;
  laatsteMeting = millis();
    if (raak == 1) {
    tone(BUZZER_PIN, 1500, 200);  
  } else {
    tone(BUZZER_PIN, 300, 400);   
  }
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
