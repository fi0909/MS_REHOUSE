import paho.mqtt.client as mqtt
import time
from paho.mqtt.client import CallbackAPIVersion

# ... (Definisi broker, port, topic) ...
broker = "192.168.0.100"
port = 1883
topic = "test/topic"

# 1. Definisikan fungsi callback
def on_publish(client, userdata, mid, reasonCode, properties):
    # Sekarang 5 argumen
    if reasonCode == 0:
        print(f"✅ Pesan dengan ID {mid} berhasil dikirim dan diakui broker.")
    else:
        print(f"❌ Gagal kirim pesan ID {mid}. Kode alasan: {reasonCode}")

client = mqtt.Client(callback_api_version=CallbackAPIVersion.VERSION2)
# 2. Atur callback
client.on_publish = on_publish 
client.connect(broker, port)

# Mulai loop di background agar callback bisa berjalan
client.loop_start() 

i = 0
while True:
    i += 1
    pesan = f"Hello, Pesan ke-{i}"
    # 3. Publish pesan (publish mengembalikan 'mid', simpan jika perlu)
    result, mid = client.publish(topic, pesan, qos=1)
    
    # Optional: Cek nilai result (0 artinya sudah masuk antrean pengiriman)
    if result == mqtt.MQTT_ERR_SUCCESS:
        print(f"Pesan diantrekan (mid={mid}). Menunggu konfirmasi...")
    
    time.sleep(1)