#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// DEFINE PIN
int buttonLamp = 2;
int lampPin = 23;
int pirPin = 12;
int buttonmesinCuci = 13;
int relaymesinCuci = 14;
int buttonpompa = 26;
int relaypompa = 27;

// Kredensial Wi-Fi (Ganti dengan SSID dan Password Anda)
const char* ssid = "Wokwi-GUEST"; // SSID default Wokwi
const char* password = "";       // Password default Wokwi (kosong)

// Kredensial MQTT
const char* mqtt_server = "192.168.0.100"; // Contoh broker publik
const char* mqtt_client_id = "Smarthomejogja_jemuran";

// Topik MQTT yang akan Anda gunakan untuk menerima perintah
// publish topic
const char* mqtt_topic_send = "smarthome/jemuran/lampu";
const char* mqtt_topic_detect = "smarthome/deteksi/jemuran";
const char* mqtt_topic_mesinCuci = "smarthome/jemuran/mesinCuci";
const char* mqtt_topic_pompa = "smarthome/jemuran/pompa";

// subscribe topic
const char* mqtt_topic_pir = "smarthome/lock";
const char* mqtt_topic_receive = "smarthome/jemuran/lampu/perintah";
const char* mqtt_topic_mesinCuci_receive = "smarthome/jemuran/mesinCuci/perintah";
const char* mqtt_topic_pompa_receive = "smarthome/jemuran/pompa/perintah";


WiFiClient espClient;
PubSubClient client(espClient);

//variabel
int global_pirState = 0;
int lampState = 0;
int lampStatus = 0;
int pirState = 0;
int mesinCuciState = 0;
int mesinCuciStatus = 0;
int pompaState = 0;
int pompaStatus = 0;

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
  // Topik Perintah mesinCuci
  if (String(topic) == mqtt_topic_mesinCuci_receive) {
    if (presenceLock) {
      Serial.println("⚠️ Perintah DITOLAK karena ada orang.");
      return; // Abaikan perintah
    }
    if (msg == "1") {
      mesinCuciStatus = 1;
      digitalWrite(relaymesinCuci, HIGH);
      Serial.println("mesinCuci NYALA via MQTT");
    } else if (msg == "0") {
      mesinCuciStatus = 0;
      digitalWrite(relaymesinCuci, LOW);
      Serial.println("mesinCuci MATI via MQTT");
    }
  }
  // Topik Perintah pompa
  if (String(topic) == mqtt_topic_pompa_receive) {
    if (presenceLock) {
      Serial.println("⚠️ Perintah DITOLAK karena ada orang.");
      return; // Abaikan perintah
    }
    if (msg == "1") {
      pompaStatus = 1;
      digitalWrite(relaypompa, HIGH);
      Serial.println("pompa NYALA via MQTT");
    } else if (msg == "0") {
      pompaStatus = 0;
      digitalWrite(relaypompa, LOW);
      Serial.println("pompa MATI via MQTT");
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
void mesinCuci_func(){
  mesinCuciState = digitalRead(buttonmesinCuci);

  if(mesinCuciState == HIGH && mesinCuciStatus == 0){
    mesinCuciStatus = 1;
    Serial.println("mesinCuci Telah Menyala");
    digitalWrite(relaymesinCuci, HIGH);
  }else if(mesinCuciState == HIGH && mesinCuciStatus == 1){
    mesinCuciStatus = 0;
    Serial.println("mesinCuci Telah Mati");
    digitalWrite(relaymesinCuci, LOW);
  }
}
void pompa_func(){
  pompaState = digitalRead(buttonpompa);

  if(pompaState == HIGH && pompaStatus == 0){
    pompaStatus = 1;
    Serial.println("pompa Telah Menyala");
    digitalWrite(relaypompa, HIGH);
  }else if(pompaState == HIGH && pompaStatus == 1){
    pompaStatus = 0;
    Serial.println("pompa Telah Mati");
    digitalWrite(relaypompa, LOW);
  }
}

void popma_send_status() {
  if (pompaStatus == 1) {
    client.publish(mqtt_topic_pompa, "pompa/nyala");
  } else {
    client.publish(mqtt_topic_pompa, "pompa/mati");
  }
}
void mesinCuci_send_status() {
  if (mesinCuciStatus == 1) {
    client.publish(mqtt_topic_mesinCuci, "mesinCuci/nyala");
  } else {
    client.publish(mqtt_topic_mesinCuci, "mesinCuci/mati");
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
      client.subscribe(mqtt_topic_mesinCuci_receive);
      client.subscribe(mqtt_topic_pompa_receive);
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
  pinMode(relaymesinCuci, OUTPUT);
  pinMode(buttonmesinCuci, INPUT_PULLDOWN);
  pinMode(relaypompa, OUTPUT);
  pinMode(buttonpompa, INPUT_PULLDOWN);
  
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
  digitalWrite(relaymesinCuci, LOW);
  digitalWrite(relaypompa, LOW);  
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  send_pir_status();
  lamp_func();
  send_lamp_status();
  mesinCuci_func();
  mesinCuci_send_status();
  pompa_func();
  popma_send_status();
  // put your main code here, to run repeatedly:
  delay(1000); // this speeds up the simulation
}

