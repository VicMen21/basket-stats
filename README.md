# Basket Stats

## Concept
Basket Stats is een kleine basketbalring voor op je bureau. Het is bedoeld voor
iedereen die tijdens het studeren of werken graag eens een balletje gooit, en wil
weten hoe goed hij daar eigenlijk in is.

In de ring zit een lichtpoort (een LED en een LDR) die ziet of de bal erdoor gaat.
Een ultrasone sensor meet hoe ver je staat. Je start een worp met de
afstandsbediening en dan heb je een paar seconden om te scoren.

Op het dashboard zie je je score. Ik wilde ook een vraag beantwoorden die iedereen
die sport wel kent: scoor je echt vaker als je net gescoord hebt (de "hot hand"),
of is dat gewoon toeval?

## Tier
Ik kies voor **Tier 2**.

Tier 1:
- [x] Creatief concept
- [x] 2 sensoren: LDR (lichtpoort) en ultrasone sensor
- [x] Output die reageert: passieve buzzer
- [x] Arduino stuurt data over serial
- [x] Node-RED controleert de berichten met een regex, foute berichten worden genegeerd
- [x] Dashboard met een grafiek (licht) en een gauge (afstand)
- [x] Minstens 2 live statistieken
- [x] Drempelalarm: ON FIRE-melding bij 3 keer raak op rij
- [x] Ruwe LDR-waarde naast de waarde in volt, met uitleg
- [x] Arduino-code met functies en commentaar

Tier 2:
- [x] 3 inputs, waaronder de IR-afstandsbediening (niet gezien in de les)
- [x] 3 controls op het dashboard die iets veranderen op de Arduino: gevoeligheid, tijd om te scoren en geluid aan/uit
- [x] Drempel instelbaar vanop het dashboard (gevoeligheid van de lichtpoort)
- [x] Extra statistieken: aantal keer ON FIRE, tijdstip van mijn record en verste raak, plus een resetknop
- [x] 3 pagina's: Live, Statistieken en Instellingen
- [x] Eigen HTML/CSS in een template node: een scorebord zoals in een sporthal

## Live statistieken
Na elke worp berekent Node-RED een paar dingen:

- **Aantal worpen, aantal raak en scorepercentage**: zo zie je hoe goed je gooit.
- **Huidige reeks en record**: hoeveel keer je na elkaar raak gooide, en je record.
- **Hot hand**: hoeveel procent van je worpen raak is als de worp ervoor ook raak was.
  Ik vergelijk dat met je gewone scorepercentage. Is het minstens 10% hoger, dan scoor
  je echt vaker na een raak. Is het ongeveer gelijk, dan zijn je reeksen gewoon toeval.
  Met minder dan 5 worpen na een raak zegt het dashboard nog niets, want dan zijn het
  er te weinig.
- **Aantal keer ON FIRE**: hoe vaak je 3 keer op rij raak gooide.
- **Record behaald om**: wanneer je je langste reeks gooide.
- **Laatste worp vanaf**: van hoe ver je laatste worp kwam.
- **Verste raak**: de verste afstand waarvan je ooit gescoord hebt. Zo zie je of je ook van ver kan scoren.

Op de pagina Live zie je ook de sensoren zelf: de lichtwaarde in een grafiek (je ziet
een dip als er iets door de lichtstraal gaat) en je afstand in een gauge.

Voor de LDR toon ik de ruwe waarde (0 tot 1023) en de spanning in volt. De Arduino
heeft een 10-bit ADC: hij zet 0 tot 5 volt om in een getal van 0 tot 1023, dus 1024
stapjes. Om terug naar volt te gaan reken ik: volt = ruwe waarde × 5 / 1023.
Een waarde van 812 is dus ongeveer 3,97 V.

## Hoe uitvoeren

Arduino:
1. Open `arduino/Basket_stats/Basket_stats.ino` in de Arduino IDE.
2. Installeer de bibliotheek **IRremote** (versie 4.x) via de Library Manager.
3. Kies het board Arduino Uno en de juiste COM-poort (bij mij is dat COM3).
4. Upload de code.

Node-RED:
1. Start Node-RED door `node-red` te typen in de opdrachtprompt, en ga naar http://127.0.0.1:1880
2. Importeer `node-red/flows.json` via het menu, Import.
3. Ik heb deze extra nodes geïnstalleerd: `node-red-node-serialport` en `node-red-dashboard`.
4. Kies in de serial-nodes de juiste COM-poort, met 9600 baud.
5. Sluit de Serial Monitor van de Arduino IDE, anders kan Node-RED de COM-poort niet gebruiken.
6. Het dashboard staat op http://127.0.0.1:1880/ui

## Proces en reflectie

### Plan vs. wat er echt gebeurde

Ik heb eerst een paar ideeën bekeken voor ik koos voor de mini-basket. Het idee met de
hot hand sprak me aan omdat ik dan echt een vraag kon beantwoorden met data.

Ik heb een planning per dag gemaakt en die een paar keer aangepast, bijvoorbeeld toen
ik in het weekend geen tijd had. Eerst de Arduino (lichtpoort, ultrasone sensor, knop,
buzzer, afstandsbediening), dan Node-RED, en op het einde de ring bouwen. Node-RED ging sneller dan ik had verwacht. De ring bouwen en de LED en LDR in de Pringles-bus krijgen was moeilijker.

### Grootste probleem en hoe ik het oploste

Het grootste probleem was dat mijn lichtsensor altijd 0 gaf, ook al leek alles goed
aangesloten. Ik heb toen een kabel rechtstreeks van 5V naar A0 gestoken. Dat gaf 1023,
dus de Arduino werkte wel. Het probleem zat in de bedrading op het breadboard. Ik heb
alles opnieuw opgebouwd met vaste rijen voor 5V, A0 en GND, en daarna werkte het.

Andere problemen:
- De drukknop stond verkeerd gedraaid, waardoor de Arduino dacht dat ik altijd drukte.
- De afstandsbediening en de buzzer gebruikten dezelfde timer. Dat heb ik opgelost door
  de IR-bibliotheek een andere timer te laten gebruiken.

### Wat ik anders zou doen

Ik zou mijn breadboard van in het begin beter plannen, met een vaste rij voor 5V
en GND en duidelijke kleuren voor de kabels. Nu zaten mijn GND-rijen op een bepaald
moment vol en moest ik nog dingen verplaatsen.

En ik zou de ring vroeger bouwen. Aan de fysieke kant, zoals de LED en de LDR in de
Pringles-bus krijgen, liep het meest anders dan ik had gedacht.

### Bronnen en tools

- Het lesmateriaal van Computer Toolkit
- YouTube-filmpjes over Arduino en Node-RED
- Tinkercad voor het bedradingsschema
- Claude (AI) om dingen uitgelegd te krijgen en te debuggen, bijvoorbeeld hoe een
  spanningsdeler werkt, wat een regex doet en waarom mijn lichtsensor 0 gaf.

