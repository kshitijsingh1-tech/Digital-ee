import serial
import serial.tools.list_ports
import asyncio
from fastapi import FastAPI, WebSocket, WebSocketDisconnect
from fastapi.middleware.cors import CORSMiddleware
from typing import List

app = FastAPI(title="Smart Home Gateway")

# Enable CORS so the remote dashboard can talk to the API
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_methods=["*"],
    allow_headers=["*"],
)

# Configuration
BAUD_RATE = 9600

# Global Serial Instance
ser = None

def find_arduino_port():
    ports = list(serial.tools.list_ports.comports())
    # Try to find common Arduino names or just pick the first available
    for p in ports:
        if "Arduino" in p.description or "CH340" in p.description or "USB Serial" in p.description:
            return p.device
    return ports[0].device if ports else None

SERIAL_PORT = find_arduino_port()

try:
    if SERIAL_PORT:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1)
        print(f"✅ Connected to Arduino on {SERIAL_PORT}")
    else:
        print("❌ No Arduino or COM ports found!")
except Exception as e:
    print(f"❌ Error connecting to Serial on {SERIAL_PORT}: {e}")
    print("👉 HINT: Close any other programs (Arduino IDE, old browser tabs) using this port!")

class ConnectionManager:
    def __init__(self):
        self.active_connections: List[WebSocket] = []

    async def connect(self, websocket: WebSocket):
        await websocket.accept()
        self.active_connections.append(websocket)

    def disconnect(self, websocket: WebSocket):
        self.active_connections.remove(websocket)

    async def broadcast(self, message: str):
        for connection in self.active_connections:
            try:
                await connection.send_text(message)
            except:
                pass

manager = ConnectionManager()

@app.on_event("startup")
async def startup_event():
    asyncio.create_task(serial_reader_task())

async def serial_reader_task():
    global ser
    while True:
        if ser and ser.is_open:
            try:
                if ser.in_waiting:
                    line = ser.readline().decode('utf-8').strip()
                    if line:
                        await manager.broadcast(line)
            except Exception as e:
                pass
        await asyncio.sleep(0.01)

@app.websocket("/ws")
async def websocket_endpoint(websocket: WebSocket):
    await manager.connect(websocket)
    try:
        while True:
            data = await websocket.receive_text()
            if ser and ser.is_open:
                ser.write((data + "\n").encode())
    except WebSocketDisconnect:
        manager.disconnect(websocket)
    except Exception as e:
        manager.disconnect(websocket)

if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="0.0.0.0", port=8000)
