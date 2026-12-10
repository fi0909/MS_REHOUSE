import paho.mqtt.client as mqtt

BROKER = "192.168.0.100"
PORT = 1883

# List ruangan
rooms = ["kamar1", "kamar2", "kamar3", "dapur","jemuran"]

# Device yang dimiliki tiap ruangan
devices = {
    "lampu": "lampu",
    "kulkas": "kulkas",
    "pompa": "pompa",
    "mesinCuci": "mesinCuci",
    "kompor": "kompor"
}

# Penyimpanan state PIR
presence = {room: 0 for room in rooms}

# Topik global lock
lock_topic = "smarthome/lock"


# ----------------------------------
# CALLBACK CONNECT
# ----------------------------------
def on_connect(client, userdata, flags, rc):
    print("Connected with result code", rc)

    # Subscribe PIR
    for room in rooms:
        client.subscribe(f"smarthome/deteksi/{room}")

    # Subscribe monitoring device
    for room in rooms:
        for dev in devices:
            client.subscribe(f"smarthome/{room}/{dev}")

    print("Subscribed to all topics!")


# ----------------------------------
# CALLBACK MESSAGE
# ----------------------------------
def on_message(client, userdata, msg):
    topic = msg.topic
    payload = msg.payload.decode()

    # Handle PIR
    for room in rooms:
        if topic == f"smarthome/deteksi/{room}":
            presence[room] = int(payload)
            update_global_lock(client)
            return


# ----------------------------------
# UPDATE GLOBAL LOCK
# ----------------------------------
def update_global_lock(client):
    if any(presence.values()):
        client.publish(lock_topic, "1")
        print("⚠ LOCK AKTIF (Ada orang!)")
    else:
        client.publish(lock_topic, "0")
        print("✔ LOCK NON-AKTIF (Rumah kosong)")


# ----------------------------------
# KIRIM PERINTAH OTOMATIS
# ----------------------------------
def send_command(client, room, device, state):
    if room not in rooms:
        print(f"Ruangan '{room}' tidak dikenali!")
        return

    if device not in devices:
        print(f"Device '{device}' tidak dikenali!")
        return

    if state not in ["on", "off"]:
        print("Gunakan 'on' atau 'off'")
        return

    val = "1" if state == "on" else "0"
    topic = f"smarthome/{room}/{devices[device]}/perintah"

    print(f"Mengirim ke [{topic}] → {val}")
    client.publish(topic, val)


# ----------------------------------
# MAIN PROGRAM
# ----------------------------------
client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message

client.connect(BROKER, PORT, 60)
client.loop_start()

print("🔥 MQTT Controller Multi-Device berjalan...\n")
print("Format perintah:")
print("  kamar2 lampu on")
print("  dapur pompa off")
print("  status\n")

# ----------------------------------
# COMMAND LOOP
# ----------------------------------
while True:
    cmd = input("> ")

    if cmd == "status":
        print("Status PIR:", presence)
        continue

    try:
        if any(presence.values()):
            print("⚠ Perintah ditolak! Ada orang di dalam rumah.")
            continue
        else:
            room, device, action = cmd.split()
            send_command(client, room, device, action)
    except:
        print("Format salah! Gunakan:  ruang device on/off")
