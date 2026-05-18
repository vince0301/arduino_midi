#include <SoftwareSerial.h>
#include <math.h>
#include <LiquidCrystal.h>


SoftwareSerial midiSerial(8, 9);
int RS = 11, EN = 12, D4 = 2, D5 = 3, D6 = 4, D7 = 5;
LiquidCrystal lcd(RS, EN, D4, D5, D6, D7);
byte statusByte = 0;
byte data1 = 0;
byte data2 = 0;
byte dataCount = 0;
int buzzer = 6;
float szazalek = 0;

void setup() {
  Serial.begin(31250);        // USB monitor
  midiSerial.begin(31250);     // MIDI baudrate
  pinMode(buzzer, OUTPUT);
  Serial.println("MIDI monitor indul...");
  lcd.begin(16,2);
}

void loop() {
  if (midiSerial.available()) {
    byte b = midiSerial.read();

    // Status byte?
    if (b & 0x80) {                                                // & bitkénti és, összehasonlitja egyesével a beérkező biteket a 1000 0000 byte-tal
      statusByte = b;
      dataCount = 0;
    } else {
      if (dataCount == 0) {
        data1 = b;
        dataCount = 1;
      } else {
        data2 = b;
        dataCount = 0;
        handleMidiMessage(statusByte, data1, data2);
      }
    }
  }
}

void handleMidiMessage(byte status, byte d1, byte d2) {
  byte command = status & 0xF0;                                   // & levágja az alsó 4 bitet (0xF0 = 1111 0000) note off (1000 0000 / 0x80) vagy note on (1001 0000 / 0x90) marad csak
  byte channel = (status & 0x0F) + 1;                             // & levágja a felső 4 bitet (0x0F = 0000 1111) csak a channel marad-1 marad (0000 0000-0000 1111 vagyis chanel 1-chanel 16)

  // NOTE ON
  if (command == 0x90 && d2 > 0) {                                // 0x90 = 1001 0000 vagyis note on d2 = velocity nagyobb mint 0
    int freq = 440.0 * pow(2.0, (d1 - 69) / 12.0);                
    tone(buzzer, (int)freq);

    Serial.print("NOTE ON  | CH ");
    lcd.clear();
    lcd.print(freq);
    lcd.print(" Hz");
    Serial.print(channel);
    Serial.print(" | NOTE ");
    Serial.print(d1);
    Serial.print(" | VEL ");
    Serial.print(d2);
    Serial.print(" | FREQ ");
    Serial.println(freq);
  }
  else if (command == 0xB0 && d2 > 0) {
      Serial.print("csúszka: ");
      Serial.print(d2);
      Serial.print("  CC:  ");
      Serial.println(d1);
      szazalek = ((float)d2 / 127 * 100);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print(d1);
      lcd.setCursor(0,1);
      lcd.print(szazalek);
      lcd.print(" %");
  }
  // NOTE OFF (vagy velocity = 0)
  else if (command == 0x80 || (command == 0x90 && d2 == 0)) {     //(command == 0x90 && d2 == 0) szabvány, velocity = 0-nak note off-ot kell jelentenie
    noTone(buzzer);

    Serial.print("NOTE OFF | CH ");
    Serial.print(channel);
    Serial.print(" | NOTE ");
    Serial.println(d1);
  }
}



