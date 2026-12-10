#include <Arduino.h>

const int Led = 21;
const int Btn = 13;
const int pirPin = 12;
const int relayPinPompa = 16;
const int relayPinKulkas = 17;
const int btnPompa = 14;
const int btnKulkas = 15;
int btnPompaState = 0;
int btnKulkasState = 0;
int buttonState = 0;
int lastLampu = 0;
int lastPompa = 0;
int lastKulkas = 0;
int pirState = 0;
void lampuLoop();
void pompaLoop();
void kulkasLoop();
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(Led, OUTPUT);
  pinMode(relayPinKulkas, OUTPUT);
  pinMode(relayPinPompa, OUTPUT);
  pinMode(pirPin, INPUT);
  pinMode(Btn, INPUT_PULLDOWN);
  pinMode(btnPompa, INPUT_PULLDOWN);
  pinMode(btnKulkas, INPUT_PULLDOWN);

}

void loop() {
  pirState = digitalRead(pirPin);
  Serial.print("PIR Value: ");
  Serial.println(pirState);
  if(pirState==0){
  }
  lampuLoop();
  pompaLoop();
  kulkasLoop();
}

void lampuLoop(){
  buttonState = digitalRead(Btn);
  if(buttonState == HIGH && lastLampu == 0){
    lastLampu = 1;
    Serial.println("lampu berhasil nyala");
    digitalWrite(Led, HIGH);
    delay(500);
  }
  else if(buttonState == HIGH && lastLampu == 1){
    lastLampu = 0;
    Serial.println("lampu berhasil mati");
    digitalWrite(Led, LOW);
    delay(500);
  }
}
void pompaLoop(){
  btnPompaState = digitalRead(btnPompa);
  if(btnPompaState == HIGH && lastPompa == 0){
    lastPompa = 1;
    Serial.println("Pompa berhasil nyala");
    digitalWrite(relayPinPompa, HIGH);
    delay(500);
  }
  else if(btnPompaState == HIGH && lastPompa == 1){
    lastPompa = 0;
    Serial.println("Pompa berhasil mati");
    digitalWrite(relayPinPompa, LOW);
    delay(500);
  }
}
void kulkasLoop(){
  btnKulkasState = digitalRead(btnKulkas);
  if(btnKulkasState == HIGH && lastKulkas == 0){
    lastKulkas = 1;
    Serial.println("Kulkas berhasil nyala");
    digitalWrite(relayPinKulkas, HIGH);
    delay(500);
  }
  else if(btnKulkasState == HIGH && lastKulkas == 1){
    lastKulkas = 0;
    Serial.println("Kulkas berhasil mati");
    digitalWrite(relayPinKulkas, LOW);
    delay(500);
  }
}
