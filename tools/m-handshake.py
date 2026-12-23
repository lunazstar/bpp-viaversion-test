#!/usr/bin/env python3
import socket, sys, time

host  = sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1"
port = int(sys.argv[2]) if len(sys.argv) > 2 else 25565

body = bytes([0x00, 107, len(host)]) + host.encode() + port.to_bytes(2, "big") + bytes([2])   
packet = bytes([len(body)]) + body  # VarInt length (fits in 1 byte here)

s = socket.create_connection((host, port))
s.send(packet)
time.sleep(2)
s.close()
print("sent", packet.hex(" "))
