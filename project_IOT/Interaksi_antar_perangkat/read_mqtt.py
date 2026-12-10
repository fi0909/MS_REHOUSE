import paho.mqtt.client as mqtt
import time
from paho.mqtt.client import CallbackAPIVersion

# --- KONFIGURASI ---
broker = "192.168.0.100"
port = 1883
topic = "test/topic"
# -------------------


# 1. Definisikan Callback on_connect (API V2 membutuhkan 5 argumen)
def on_connect(client, userdata, flags, rc, properties=None):
    """Callback yang dipanggil saat koneksi ke broker berubah status."""
    if rc == 0:
        print("✅ Terhubung ke Broker MQTT dengan sukses.")
        # Penting: Subscribe dilakukan setelah koneksi berhasil
        client.subscribe(topic)
        print(f"Subscribed ke topik: {topic}")
    else:
        print(f"❌ Gagal Terhubung. Kode error: {rc}")

# 2. Definisikan Callback on_message (API V2 membutuhkan 5 argumen)
def on_message(client, userdata, message):
    """Callback yang dipanggil saat pesan diterima."""
    try:
        payload_str = message.payload.decode('utf-8')
        print(f"[{message.topic}] >> {payload_str}")
        
        # Tambahan: Menunjukkan informasi teknis pesan
        # print(f"Topic: {message.topic} | QoS: {message.qos} | Pesan: {payload_str}")
    except Exception as e:
        print(f"Error memproses pesan: {e}")


# 3. Inisialisasi Klien dengan API Versi 2
client = mqtt.Client(callback_api_version=CallbackAPIVersion.VERSION2)

# 4. Atur Callback
client.on_connect = on_connect
client.on_message = on_message

# 5. Lakukan Koneksi
print(f"Mencoba koneksi ke {broker}:{port}...")
try:
    client.connect(broker, port, keepalive=60)
except Exception as e:
    print(f"Koneksi gagal sebelum loop: {e}")
    exit()

# 6. Mulai Loop dan Jaga Program Tetap Berjalan
# client.loop_start() menjalankan loop di background (recommended)
client.loop_start() 

print("Subscriber berjalan. Tekan Ctrl+C untuk menghentikan.")

try:
    # Program utama diam di sini, menunggu pesan
    while True:
        time.sleep(1)
except KeyboardInterrupt:
    print("\nSubscriber dihentikan.")
    client.loop_stop()
    client.disconnect()