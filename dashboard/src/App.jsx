import React, { useState, useEffect, useRef } from 'react';
import './App.css';

function App() {
  const [connected, setConnected] = useState(false);
  
  // States matching Arduino logic
  const [virtualMotion, setVirtualMotion] = useState(false);
  const [arduinoMotion, setArduinoMotion] = useState(false);
  const [lightVal, setLightVal] = useState(255);
  const [fanVal, setFanVal] = useState(255);
  const [logs, setLogs] = useState([]);

  const socketRef = useRef(null);

  // Connect to FastAPI Backend (Supports Local, Remote Tunneling, and Vercel Env)
  useEffect(() => {
    const params = new URLSearchParams(window.location.search);
    
    // Priority: 1. URL Parameter (?backend=), 2. Environment Variable, 3. Localhost
    const remoteBackend = params.get('backend') || import.meta.env.VITE_BACKEND_URL;
    
    const isHttps = window.location.protocol === 'https:';
    const protocol = isHttps ? 'wss' : 'ws';
    
    let wsUrl;
    if (remoteBackend) {
      // REMOTE PRODUCTION MODE (Vercel/Pinggy)
      // Strip protocol if included in the env variable
      const cleanHost = remoteBackend.replace(/^https?:\/\//, '').replace(/^wss?:\/\//, '');
      wsUrl = `${protocol}://${cleanHost}/ws`;
    } else {
      // LOCAL NETWORK MODE
      const host = window.location.hostname;
      wsUrl = `ws://${host}:8000/ws`;
    }

    console.log(`📡 Connecting to: ${wsUrl}`);
    const socket = new WebSocket(wsUrl);

    socket.onopen = () => {
      setConnected(true);
      setLogs(prev => ["Connected to Gated Gateway", ...prev]);
    };

    socket.onmessage = (event) => {
      const line = event.data.trim();
      if (line) {
        setLogs(prev => [line, ...prev].slice(0, 10));
      }
      if (line.startsWith("MOTION:")) {
        setArduinoMotion(line.substring(7) === "1");
      }
    };

    socket.onclose = () => {
      setConnected(false);
      setLogs(prev => ["Connection closed", ...prev]);
    };

    socketRef.current = socket;

    return () => {
      socket.close();
    };
  }, []);

  const sendCommand = (cmd) => {
    if (socketRef.current && socketRef.current.readyState === WebSocket.OPEN) {
      socketRef.current.send(cmd);
    }
  };

  const toggleVirtualMotion = () => {
    const newState = !virtualMotion;
    setVirtualMotion(newState);
    sendCommand(`S${newState ? "1" : "0"}`);
  };

  const handeLightChange = (e) => {
    const val = e.target.value;
    setLightVal(val);
    sendCommand(`L${val}`);
  };

  const handleFanChange = (e) => {
    const val = e.target.value;
    setFanVal(val);
    sendCommand(`F${val}`);
  };

  return (
    <div className="app-container">
      <header className="header">
        <h1 className="title">Smart Home OS</h1>
        <p className="subtitle">Global Remote: {connected ? "🟢 ONLINE" : "🔴 OFFLINE"}</p>
      </header>

      {!connected ? (
        <div className="connection-panel">
          <div className="glass-card">
            <p className="status-text status-idle">Link Established...</p>
            <p style={{fontSize: '0.8rem', color: '#8a9fc2', marginTop: '10px'}}>
              Syncing with Gateway Hub
            </p>
          </div>
        </div>
      ) : (
        <div className="dashboard-grid">
          
          <div className="glass-card">
            <h2 className="card-title">Virtual PIR Sensor</h2>
            <div className={`radar-container ${virtualMotion ? 'active' : ''}`}>
              <button className="radar-trigger" onClick={toggleVirtualMotion}></button>
              <div className="radar-pulse"></div>
              <div className="radar-core"></div>
            </div>
            <p className={`status-text ${virtualMotion ? 'status-active' : 'status-idle'}`}>
              {virtualMotion ? "PERSON IN ROOM" : "ROOM EMPTY"}
            </p>
            <p style={{fontSize: '0.8rem', color: '#8a9fc2', marginTop: '10px'}}>
              (Arduino says: {arduinoMotion ? "MOTION:1" : "MOTION:0"})
            </p>
          </div>

          <div className="glass-card">
            <h2 className="card-title">Automation Settings</h2>
            
            <div className="control-group">
              <div className="control-label">
                <span>Armed Intensity</span>
                <span>{Math.round((lightVal / 255) * 100)}%</span>
              </div>
              <input type="range" min="0" max="255" value={lightVal} onChange={handeLightChange} className="glass-slider" />
            </div>

            <div className="control-group">
              <div className="control-label">
                <span>Armed Fan Speed</span>
                <span>{Math.round((fanVal / 255) * 100)}%</span>
              </div>
              <input type="range" min="0" max="255" value={fanVal} onChange={handleFanChange} className="glass-slider" />
            </div>

            <p style={{fontSize: '0.8rem', color: '#8a9fc2', textAlign: 'center'}}>
              Gated Logic: Devices only turn on when sensor is HIGH.
            </p>
          </div>

          <div className="glass-card" style={{gridColumn: '1 / -1'}}>
            <h2 className="card-title">Remote Logs</h2>
            <div style={{width: '100%', height: '100px', background: 'rgba(0,0,0,0.3)', borderRadius: '10px', padding: '10px', overflowY: 'auto', fontFamily: 'monospace', fontSize: '0.8rem', color: '#00ff88'}}>
              {logs.map((log, i) => (
                <div key={i}>&gt; {log}</div>
              ))}
            </div>
          </div>

        </div>
      )}
    </div>
  );
}

export default App;
