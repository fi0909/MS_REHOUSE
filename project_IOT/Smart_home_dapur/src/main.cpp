#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// DEFINE PIN
int buttonLamp = 2;
int lampPin = 23;
int pirPin = 12;
int buttonKulkas = 13;
int relayKulkas = 14;
int buttonkompor = 26;
int relaykompor = 27;

// Kredensial Wi-Fi (Ganti dengan SSID dan Password Anda)
const char* ssid = "Wokwi-GUEST"; // SSID default Wokwi
const char* password = "";       // Password default Wokwi (kosong)

// Kredensial MQTT
const char* mqtt_server = "192.168.0.100"; // Contoh broker publik
const char* mqtt_client_id = "Smarthomejogja_dapur";

// Topik MQTT yang akan Anda gunakan untuk menerima perintah
// publish topic
const char* mqtt_topic_send = "smarthome/dapur/lampu";
const char* mqtt_topic_detect = "smarthome/deteksi/dapur";
const char* mqtt_topic_kulkas = "smarthome/dapur/kulkas";
const char* mqtt_topic_kompor = "smarthome/dapur/kompor";

// subscribe topic
const char* mqtt_topic_pir = "smarthome/lock";
const char* mqtt_topic_receive = "smarthome/dapur/lampu/perintah";
const char* mqtt_topic_kulkas_receive = "smarthome/dapur/kulkas/perintah";
const char* mqtt_topic_kompor_receive = "smarthome/dapur/kompor/perintah";


WiFiClient espClient;
PubSubClient client(espClient);

//variabel
int global_pirState = 0;
int lampState = 0;
int lampStatus = 0;
int pirState = 0;
int kulkasState = 0;
int kulkasStatus = 0;
int komporState = 0;
int komporStatus = 0;

int presenceLocal = 0;
bool presenceLock = false;

unsigned long lastPirSend = 0;

//load function
void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  Serial.print("Pesan baru di topik: ");
  Serial.println(topic);

  if (String(topic) == mqtt_topic_pir) {
    presenceLock = (msg == "1");
    Serial.print("Global Lock Status: ");
    Serial.println(presenceLock ? "AKTIF" : "NON-AKTIF");
    return;
  }

  // Topik Perintah Lampu
  if (String(topic) == mqtt_topic_receive) {
    if (presenceLock) {
      Serial.println("⚠️ Perintah DITOLAK karena ada orang.");
      return; // Abaikan perintah
    }
    if (msg == "1") {
      lampStatus = 1;
      digitalWrite(lampPin, HIGH);
      Serial.println("Lampu NYALA via MQTT");
    } else if (msg == "0") {
      lampStatus = 0;
      digitalWrite(lampPin, LOW);
      Serial.println("Lampu MATI via MQTT");
    }
  }
  // Topik Perintah Kulkas
  if (String(topic) == mqtt_topic_kulkas_receive) {
    if (presenceLock) {
      Serial.println("⚠️ Perintah DITOLAK karena ada orang.");
      return; // Abaikan perintah
    }
    if (msg == "1") {
      kulkasStatus = 1;
      digitalWrite(relayKulkas, HIGH);
      Serial.println("Kulkas NYALA via MQTT");
    } else if (msg == "0") {
      kulkasStatus = 0;
      digitalWrite(relayKulkas, LOW);
      Serial.println("Kulkas MATI via MQTT");
    }
  }
  // Topik Perintah kompor
  if (String(topic) == mqtt_topic_kompor_receive) {
    if (presenceLock) {
      Serial.println("⚠️ Perintah DITOLAK karena ada orang.");
      return; // Abaikan perintah
    }
    if (msg == "1") {
      komporStatus = 1;
      digitalWrite(relaykompor, HIGH);
      Serial.println("kompor NYALA via MQTT");
    } else if (msg == "0") {
      komporStatus = 0;
      digitalWrite(relaykompor, LOW);
      Serial.println("kompor MATI via MQTT");
    }
  }
}
void lamp_func(){
  lampState = digitalRead(buttonLamp);

  if(lampState == HIGH && lampStatus == 0){
    lampStatus = 1;
    Serial.println("lampu Telah Menyala");
    digitalWrite(lampPin, HIGH);
  }else if(lampState == HIGH && lampStatus == 1){
    lampStatus = 0;
    Serial.println("lampu Telah Mati");
    digitalWrite(lampPin, LOW);
  }
}
void kulkas_func(){
  kulkasState = digitalRead(buttonKulkas);

  if(kulkasState == HIGH && kulkasStatus == 0){
    kulkasStatus = 1;
    Serial.println("kulkas Telah Menyala");
    digitalWrite(relayKulkas, HIGH);
  }else if(kulkasState == HIGH && kulkasStatus == 1){
    kulkasStatus = 0;
    Serial.println("kulkas Telah Mati");
    digitalWrite(relayKulkas, LOW);
  }
}
void kompor_func(){
  komporState = digitalRead(buttonkompor);

  if(komporState == HIGH && komporStatus == 0){
    komporStatus = 1;
    Serial.println("kompor Telah Menyala");
    digitalWrite(relaykompor, HIGH);
  }else if(komporState == HIGH && komporStatus == 1){
    komporStatus = 0;
    Serial.println("kompor Telah Mati");
    digitalWrite(relaykompor, LOW);
  }
}

void popma_send_status() {
  if (komporStatus == 1) {
    client.publish(mqtt_topic_kompor, "kompor/nyala");
  } else {
    client.publish(mqtt_topic_kompor, "kompor/mati");
  }
}
void kulkas_send_status() {
  if (kulkasStatus == 1) {
    client.publish(mqtt_topic_kulkas, "kulkas/nyala");
  } else {
    client.publish(mqtt_topic_kulkas, "kulkas/mati");
  }
}
void send_lamp_status() {
  if (lampStatus == 1) {
    client.publish(mqtt_topic_send, "lampu/nyala");
  } else {
    client.publish(mqtt_topic_send, "lampu/mati");
  }
}
void send_pir_status() {
  pirState = digitalRead(pirPin);
  Serial.print("PIR Value: ");
  Serial.println(pirState);
  if (pirState != presenceLocal) {
    presenceLocal = pirState;
    client.publish(mqtt_topic_detect, presenceLocal ? "1" : "0");
    Serial.print("Status PIR terkirim: ");
    Serial.println(presenceLocal);
  }
}
void reconnect() {
  while (!client.connected()) {
    Serial.print("Mencoba koneksi MQTT...");
    if (client.connect(mqtt_client_id)) {
      Serial.println("terhubung!");
      // Subscribe ke topik untuk menerima perintah
      client.subscribe(mqtt_topic_receive);
      client.subscribe(mqtt_topic_pir); 
      client.subscribe(mqtt_topic_kulkas_receive);
      client.subscribe(mqtt_topic_kompor_receive);
    } else {
      Serial.print("gagal, rc=");
      Serial.print(client.state());
      Serial.println(" Coba lagi dalam 5 detik");
      delay(5000);
    }
  }
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  // OUTPUT
  pinMode(lampPin, OUTPUT);
  pinMode(pirPin, INPUT);
  pinMode(buttonLamp,INPUT_PULLDOWN);
  pinMode(relayKulkas, OUTPUT);
  pinMode(buttonKulkas, INPUT_PULLDOWN);
  pinMode(relaykompor, OUTPUT);
  pinMode(buttonkompor, INPUT_PULLDOWN);
  
  // setup WIFI
  WiFi.begin(ssid, password, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi terhubung!");

  // setup MQTT
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  //inisiasi awal output
  digitalWrite(lampPin, LOW);
  digitalWrite(relayKulkas, LOW);
  digitalWrite(relaykompor, LOW);  
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  send_pir_status();
  lamp_func();
  send_lamp_status();
  kulkas_func();
  kulkas_send_status();
  kompor_func();
  popma_send_status();
  // put your main code here, to run repeatedly:
  delay(1000); // this speeds up the simulation
}

