# Smart Tank Monitoring System

IoT system to monitor and control rainwater level in a tank.

## Subsystems

| Subsystem | Platform | Comm |
|-----------|----------|------|
| **TMS** – Tank Monitoring | ESP32 | MQTT → CUS |
| **WCS** – Water Channel   | Arduino UNO | Serial ↔ CUS |
| **CUS** – Control Unit    | PC (Java)   | MQTT + Serial + HTTP |
| **DBS** – Dashboard       | Browser     | HTTP → CUS |

## Quick Start

### CUS
```bash
cd cus
mvn package
java -jar target/smarttank-cus-1.0-SNAPSHOT.jar
```
Edit `SerialComm.java` → `PORT_NAME` for your Arduino port.

### DBS
Open `dbs/index.html` in a browser. CUS must be running on `localhost:8080`.

### TMS
Flash `tms/tms.ino` to ESP32. Set WiFi credentials in `tms/constants.h`.

### WCS
Flash `wcs/wcs.ino` to Arduino UNO.

## Configuration (CUS)
| Parameter | Default | Description |
|-----------|---------|-------------|
| L1 | 50% | Open valve at 50% if exceeded for T1 |
| L2 | 80% | Open valve at 100% immediately |
| T1 | 5 s | Timer before 50% opening |
| T2 | 10 s | Timeout before UNCONNECTED |
| N  | 20  | History points in graph |
