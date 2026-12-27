import socket
import threading
import time


def udpReceiver():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
        s.bind(("127.0.0.1", 5001))
        while True:
            data, addr = s.recvfrom(1024)
            print("UDP received:", data.decode().strip())


threading.Thread(target=udpReceiver, daemon=True).start()

with socket.create_server(("127.0.0.1", 5000)) as server:
    conn, addr = server.accept()
    with conn:
        try:
            while True:
                conn.sendall(b"Ping!\n")
                time.sleep(1)
        except OSError:
            print("TCP client disconnected")
