#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// DEFINE PIN
int buttonLamp = 2;
int lampPin = 23;
int pirPin = 12;


// Kredensial Wi-Fi (Ganti dengan SSID dan Password Anda)
const char* ssid = "Wokwi-GUEST"; // SSID default Wokwi
const char* password = "";       // Password default Wokwi (kosong)

// Kredensial MQTT
const char* mqtt_server = "192.168.0.100"; // Contoh broker publik
const char* mqtt_client_id = "Smarthomejogja_kamar1";

// Topik MQTT yang akan Anda gunakan untuk menerima perintah
const char* mqtt_topic_send = "smarthome/kamar1/lampu";
const char* mqtt_topic_receive = "smarthome/kamar1/lampu/perintah";
const char* mqtt_topic_detect = "smarthome/deteksi/kamar1";
const char* mqtt_topic_pir = "smarthome/lock";


WiFiClient espClient;
PubSubClient client(espClient);

//variabel
int global_pirState = 0;
int lampState = 0;
int lampStatus = 0;
int pirState = 0;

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
}

void loop() {
  send_pir_status();
  lamp_func();
  send_lamp_status();
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  // put your main code here, to run repeatedly:
  delay(1000); // this speeds up the simulation
}

