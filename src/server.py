import socket
import time

with socket.create_server(("127.0.0.1", 5000)) as server:
    print("Listening on 127.0.0.1:5000")
    while True:
        conn, addr = server.accept()
        with conn:
            print("Client connected:", addr)
            try:
                while True:
                    conn.sendall(b"Ping!\n")
                    time.sleep(1)
            except OSError:
                print("Client disconnected")