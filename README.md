# tc2pud

A TCP-to-UDP relay that forwards bytes from a TCP connection to a UDP endpoint.
It connects to a TCP server, reads incoming data and forwards each chunk as a UDP datagram.

```
TCP server 127.0.0.1:5000 --> relay --> UDP receiver 127.0.0.1:5001
```

## Quick Start

### 1. Clone the repository

```bash
git clone https://github.com/flourem/tc2pud
cd tc2pud
```

### 2. Start the dummy server

```bash
python3 server.py
```

### 3. Build & Run

In another terminal:

```bash
cmake -G Ninja -B build
cmake --build build
./build/program
```

> **Note:** Addresses and ports are hardcoded. Change them in the source as needed.

## License

This project is licensed under the terms of the MIT License. See the [LICENSE](https://opensource.org/license/mit) file
for details.