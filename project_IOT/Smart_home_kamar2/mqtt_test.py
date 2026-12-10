import paho.mqtt.publish as publish
import time

# --- KONFIGURASI SESUAI SKRIP KAMERA UTAMA ---
MQTT_BROKER = "192.168.5.114"
MQTT_TOPIC_FORCE = "force/cam1"
MQTT_PORT = 1883  # Port standar MQTT
QOS = 1           # Quality of Service

def send_force_command():
    """
    Meminta input perintah (GREEN, RED, atau AUTO) dari pengguna 
    dan mengirimkannya ke topik MQTT_TOPIC_FORCE.
    """
    print("===============================================")
    print(f"MQTT Force Command Tester - Topik: {MQTT_TOPIC_FORCE}")
    print(f"Broker: {MQTT_BROKER}")
    print("===============================================")
    
    # Meminta perintah dari pengguna
    command = input("Masukkan perintah paksa (GREEN / RED / AUTO):\n> ").strip().upper()
    
    # Validasi input sederhana
    if command not in ["GREEN", "RED", "AUTO"]:
        print(f"\n[ERROR] Perintah '{command}' tidak valid. Hanya terima GREEN, RED, atau AUTO.")
        return

    try:
        print(f"\n[INFO] Mencoba mengirim perintah '{command}'...")
        
        # Mengirim pesan menggunakan publish.single
        publish.single(
            topic=MQTT_TOPIC_FORCE,
            payload=command,
            hostname=MQTT_BROKER,
            port=MQTT_PORT,
            qos=QOS
        )
        
        print(f"\n[SUCCESS] Perintah '{command}' berhasil dikirim ke {MQTT_TOPIC_FORCE}.")
        print("Periksa output log di skrip kamera utama (smart_pedestrian_crossing.py).")

    except Exception as e:
        print(f"\n[ERROR] GAGAL MENGIRIM PESAN MQTT.")
        print(f"Detail Kesalahan: {e}")
        print("Pastikan broker MQTT (192.168.5.114) aktif dan dapat diakses.")

if __name__ == "__main__":
    send_force_command()