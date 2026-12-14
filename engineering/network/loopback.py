"""Local-only TCP example with bounded frames and timeouts."""
import socket
from concurrent.futures import ThreadPoolExecutor

def receive(sock, size):
    data = bytearray()
    while len(data) < size:
        chunk = sock.recv(size - len(data))
        if not chunk:
            raise EOFError("truncated message")
        data.extend(chunk)
    return bytes(data)

def serve(listener):
    conn, _ = listener.accept()
    with conn:
        conn.settimeout(2)
        if receive(conn, 4) != b"PING":
            raise ValueError("invalid request")
        conn.sendall(b"PONG")

def main():
    with socket.socket() as listener:
        listener.settimeout(2)
        listener.bind(("127.0.0.1", 0))
        listener.listen(1)
        with ThreadPoolExecutor(max_workers=1) as pool:
            result = pool.submit(serve, listener)
            with socket.create_connection(listener.getsockname(), timeout=2) as client:
                client.sendall(b"PING")
                if receive(client, 4) != b"PONG":
                    raise RuntimeError("wrong response")
            result.result(timeout=3)
    print("loopback TCP passed")

if __name__ == "__main__":
    main()
