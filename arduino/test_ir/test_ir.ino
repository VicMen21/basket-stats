#include <IRremote.hpp>   

const int IR_PIN = 12;   

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN);   
  Serial.println("Druk op een knop van de afstandsbediening");
}

void loop() {
  if (IrReceiver.decode()) {                        
    Serial.print("Code: ");
    Serial.println(IrReceiver.decodedIRData.command); 
    IrReceiver.resume();                            
  }
}