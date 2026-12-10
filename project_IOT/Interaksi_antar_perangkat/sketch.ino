const int Led = 35;
const int Btn = 2;
const buttonState = 0;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(Led, OUTPUT);
  pinMode(Btn, INPUT_PULLUP);
 
}

void loop() {
  buttonState = digitalRead(Btn);
  if(buttonState == HIGH){
    digitalWrite(Led, HIGH);
  }else{
    digitalWrite(Led, LOW);
  }
}
