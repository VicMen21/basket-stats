const int LDR_PIN = A0;  
const int LED_PIN = 7;    

int normaal;             
int drempel;              
bool balInStraal = false; 
int aantalBallen = 0;

unsigned long laatsteMeting = 0;  

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);     
  delay(500);                      

  normaal = analogRead(LDR_PIN);   
  drempel = normaal - 50;          

  Serial.print("Normaal: ");
  Serial.println(normaal);
  Serial.print("Drempel: ");
  Serial.println(drempel);
}

void loop() {
  int huidig = analogRead(LDR_PIN);  

  
  if (huidig < drempel && balInStraal == false) {
    balInStraal = true;
    aantalBallen = aantalBallen + 1;
    Serial.print("Bal! Aantal: ");
    Serial.println(aantalBallen);
  }

  
  if (huidig >= drempel) {
    balInStraal = false;
  }

    /
  if (balInStraal == false && millis() - laatsteMeting > 5000) {
    normaal = huidig;
    drempel = normaal - 50;
    laatsteMeting = millis();
  }
}
