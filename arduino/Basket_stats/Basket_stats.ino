// Basket Stats - mini-basketbalring met Arduino
// Registreert elke worp (raak of mis) en de afstand van waar je gooide.

#define IR_USE_AVR_TIMER1   // IR gebruikt timer 1, zodat hij niet botst met tone() van de buzzer
#include <IRremote.hpp>     // bibliotheek voor de afstandsbediening

// ===== Pinnen =====
const int LDR_PIN = A0;     // lichtsensor van de lichtpoort
const int LED_PIN = 7;      // LED: lichtbron van de lichtpoort
const int KNOP_PIN = 2;     // drukknop om een worp te starten
const int TRIG_PIN = 9;     // ultrasone sensor: geluid sturen
const int ECHO_PIN = 10;    // ultrasone sensor: echo ontvangen
const int BUZZER_PIN = 8;   // passieve buzzer
const int IR_PIN = 12;      // IR-ontvanger

// ===== Vaste instellingen =====
const int IR_START = 69;    // code van de aan/uit-knop op de afstandsbediening
const int AFSTAND_CORRECTIE = 10;   // de sensor staat 6 cm voor de ring


// ===== Instellingen die je vanop het dashboard kan aanpassen =====
int worpTijd = 3000;        // tijd om te scoren in ms (3 seconden)
int verschil = 50;          // hoeveel het licht moet zakken om een bal te tellen
bool geluidAan = true;      // buzzer aan of uit

// ===== Lichtpoort =====
int normaal;                       // lichtwaarde zonder bal
int drempel;                       // onder deze waarde = er gaat een bal door
unsigned long laatsteMeting = 0;   // wanneer "normaal" voor het laatst gemeten is

// ===== Worp =====
bool worpBezig = false;            // loopt er nu een worp?
unsigned long worpStart = 0;       // wanneer de worp begon
int worpAfstand = 0;               // afstand van de speler bij het starten van de worp
int vorigeKnop = HIGH;             // stand van de knop in de vorige loop
unsigned long laatsteData = 0;     // wanneer de sensorwaarden voor het laatst gestuurd zijn

void setup() 
{
  Serial.begin(9600);
  Serial.setTimeout(50);           // max 50 ms wachten bij het lezen van een commando

  // Pinnen instellen als ingang of uitgang
  pinMode(LED_PIN, OUTPUT);
  pinMode(KNOP_PIN, INPUT_PULLUP);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  IrReceiver.begin(IR_PIN);        // afstandsbediening starten

  digitalWrite(LED_PIN, HIGH);     // LED van de lichtpoort aan
  delay(500);                      // even wachten tot het licht stabiel is
  meetNormaal();                   // normaal licht meten

  Serial.println("Klaar! Druk op de knop of de aan/uit-knop van de afstandsbediening.");
}

void loop() 
{
  // Is er een commando van Node-RED binnengekomen?
  if (Serial.available() > 0) 
  {
    String commando = Serial.readStringUntil('\n');   // lees tot het einde van de regel
    commando.trim();                                  // spaties en einde-regel-teken weghalen
    verwerkCommando(commando);
  }

  // Knop: net ingedrukt en geen worp bezig -> worp starten
  int knop = digitalRead(KNOP_PIN);
  if (knop == LOW && vorigeKnop == HIGH && worpBezig == false) 
  {
    startWorp();
  }
  vorigeKnop = knop;

  // Afstandsbediening: aan/uit-knop ingedrukt en geen worp bezig -> worp starten
  if (IrReceiver.decode() == true) 
  {
    int code = IrReceiver.decodedIRData.command;   // welke knop was het?
    IrReceiver.resume();                           // klaar voor het volgende signaal
    if (code == IR_START && worpBezig == false) 
    {
      startWorp();
    }
  }

  // Tijdens een worp: kijken of er een bal door de lichtpoort gaat
  if (worpBezig == true) 
  {
    int huidig = analogRead(LDR_PIN);
    if (huidig < drempel) 
    {
      eindeWorp(1);                                // bal gezien -> raak
    } 
    else if (millis() - worpStart > worpTijd) {
      eindeWorp(0);                                // tijd op -> mis
    }
  } 
  else if (millis() - laatsteMeting > 5000) 
  {
    meetNormaal();                                 // om de 5 seconden normaal licht opnieuw meten
  }

  // Elke 200 ms de sensorwaarden sturen, maar niet tijdens een worp
  if (worpBezig == false && millis() - laatsteData >= 200) 
  {
    stuurData();
  }
}

// Meet het licht zonder bal en stelt de drempel in
void meetNormaal() 
{
  normaal = analogRead(LDR_PIN);
  drempel = normaal - verschil;
  laatsteMeting = millis();
}

// Start een worp: afstand meten, tijd starten en een piepje geven
void startWorp() 
{
  worpAfstand = leesAfstand();
  worpStart = millis();
  worpBezig = true;

  Serial.print("Worp gestart vanaf ");
  Serial.print(worpAfstand);
  Serial.println(" cm");

  if (geluidAan == true) 
  {
    tone(BUZZER_PIN, 1000, 80);    // kort piepje: worp gestart
  }
}

// Einde van de worp: resultaat sturen en geluid geven (1 = raak, 0 = mis)
void eindeWorp(int raak) 
{
  // Bericht naar Node-RED, bv. SHOT,1,143
  Serial.print("SHOT,");
  Serial.print(raak);
  Serial.print(",");
  Serial.println(worpAfstand);

  worpBezig = false;
  laatsteMeting = millis();        // even niet opnieuw meten, de bal kan nog in de straal zitten

  if (geluidAan == true) 
  {
    if (raak == 1) 
    {
      tone(BUZZER_PIN, 1500, 200); // hoge toon: raak
    } 
    else 
    {
      tone(BUZZER_PIN, 300, 400);  // lage toon: mis
    }
  }
}

// Meet de afstand in cm met de ultrasone sensor
int leesAfstand() 
{
  // Kort startsignaal naar de sensor sturen
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);  
  digitalWrite(TRIG_PIN, LOW);

  // Meten hoe lang de echo onderweg was (in microseconden), max 30 ms wachten
  long tijd = pulseIn(ECHO_PIN, HIGH, 30000);

  // Tijd omrekenen naar cm: geluid gaat 0,0343 cm per microseconde, gedeeld door 2 (heen en terug)
  int cm = tijd * 0.0343 / 2;

  // De sensor staat voor de ring, dus het verschil erbij tellen
  // (alleen als er echt iets gemeten is, 0 betekent "geen echo")
  if (cm > 0)
  {
    cm = cm + AFSTAND_CORRECTIE;
  }
  return cm;
}

// Stuurt de huidige lichtwaarde en afstand naar Node-RED, bv. DATA,812,143
void stuurData() 
{
  int licht = analogRead(LDR_PIN);
  int afstand = leesAfstand();

  Serial.print("DATA,");
  Serial.print(licht);
  Serial.print(",");
  Serial.println(afstand);

  laatsteData = millis();
}

// Voert een commando van Node-RED uit
void verwerkCommando(String commando) {
  if (commando.startsWith("DREMPEL:") == true) 
  {
    int waarde = commando.substring(8).toInt();   // het getal na "DREMPEL:"
    if (waarde >= 10 && waarde <= 300) 
    {          // alleen redelijke waarden aanvaarden
      verschil = waarde;
      drempel = normaal - verschil;
      Serial.print("Drempel ingesteld op ");
      Serial.println(verschil);
    }
  } 
  else if (commando.startsWith("WORPTIJD:") == true) {
    int waarde = commando.substring(9).toInt();   // het getal na "WORPTIJD:"
    if (waarde >= 1000 && waarde <= 10000) 
    {      // tussen 1 en 10 seconden
      worpTijd = waarde;
      Serial.print("Worptijd ingesteld op ");
      Serial.println(worpTijd);
    }
  } 
  else if (commando == "GELUID:1") 
  {
    geluidAan = true;
    Serial.println("Geluid aan");
  } 
  else if (commando == "GELUID:0") 
  {
    geluidAan = false;
    Serial.println("Geluid uit");
  }
}
