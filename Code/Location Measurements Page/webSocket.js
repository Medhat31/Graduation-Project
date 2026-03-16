// Store both WebSocket connections separately
let socketESP8266 = null;
let socketESP32 = null;

// For ESP8266 WebSocket connection (Fire Place)
function connectWebSocket() {
    const espIp = '192.168.1.30';
    const wsUrl = `ws://${espIp}:81/`;

    // Close existing connection if any
    if (socketESP8266) {
        socketESP8266.close();
    }

    socketESP8266 = new WebSocket(wsUrl);

    socketESP8266.onopen = function () {
        updateConnectionStatus('Connected to ESP8266 (Fire Station)', 'connected', 1);
    };

    socketESP8266.onclose = function () {
        updateConnectionStatus('Disconnected from ESP8266', 'disconnected', 1);
    };

    socketESP8266.onerror = function (error) {
        updateConnectionStatus('ESP8266 Error: ' + error.message, 'error', 1);
    };

    socketESP8266.onmessage = function (event) {
        try {
            const data = JSON.parse(event.data);
            updateFlameStatus(data);
        } catch (e) {
            console.error('ESP8266 Data Parse Error:', e);
        }
    };
}

// For ESP32 WebSocket connection (Robot)
function connectWebSocket2() {
    const espIp = '192.168.1.100';
    const wsUrl = `ws://${espIp}:82/`;

    // Close existing connection if any
    if (socketESP32) {
        socketESP32.close();
    }

    socketESP32 = new WebSocket(wsUrl);

    socketESP32.onopen = function () {
        updateConnectionStatus('Connected to ESP32 (Robot)', 'connected', 2);
    };

    socketESP32.onclose = function () {
        updateConnectionStatus('Disconnected from ESP32', 'disconnected', 2);
    };

    socketESP32.onerror = function (error) {
        updateConnectionStatus('ESP32 Error: ' + error.message, 'error', 2);
    };

    socketESP32.onmessage = function (event) {
        try {
            const robotData = JSON.parse(event.data);
            updateESP32Data(robotData);
        } catch (e) {
            console.error('ESP32 Data Parse Error:', e);
        }
    };
}

// Update connection status (modified to handle both devices)
function updateConnectionStatus(message, status, device) {
    const statusElement = document.getElementById(device === 1 ? 'connectionStatusESP8266' : 'connectionStatusESP32');
    if (statusElement) {
        statusElement.textContent = message;
        statusElement.className = 'connection-status ' + status;
    }
}

// Update flame sensor data from ESP8266
function updateFlameStatus(data) {
    const flameStatusText = document.getElementById('flameStatusText');
    const coordinx = document.getElementById('coordinx');
    const coordiny = document.getElementById('coordiny');
    const stationNumber = document.getElementById('stationNumber');

    if (flameStatusText) {
        flameStatusText.textContent = data.detected ? 'FIRE DETECTED!' : 'NO FIRE DETECTED';
        flameStatusText.style.color = data.detected ? 'red' : 'green';
    }

    if (coordinx) coordinx.textContent = data.coordinx || 'N/A';
    if (coordiny) coordiny.textContent = data.coordiny || 'N/A';
    if (stationNumber) stationNumber.textContent = data.stationNumber || 'N/A';
}

// Update robot data from ESP32
function updateESP32Data(robotData) {
    const currentx = document.getElementById('currentx');
    const currenty = document.getElementById('currenty');

    if (currentx) currentx.textContent = robotData.currentx || 'N/A';
    if (currenty) currenty.textContent = robotData.currenty || 'N/A';

    // Add additional robot data fields as needed
    const targetx = document.getElementById('targetx');
    const targety = document.getElementById('targety');
    if (targetx) targetx.textContent = robotData.targetx || 'N/A';
    if (targety) targety.textContent = robotData.targety || 'N/A';
}

// Auto-connect when page loads
window.onload = function () {
    connectWebSocket();    // Connect to ESP8266 (Fire Station)
    connectWebSocket2();   // Connect to ESP32 (Robot)

    // Optional: Add reconnect attempts if connection fails
    setInterval(() => {
        if (!socketESP8266 || socketESP8266.readyState === WebSocket.CLOSED) {
            connectWebSocket();
        }
        if (!socketESP32 || socketESP32.readyState === WebSocket.CLOSED) {
            connectWebSocket2();
        }
    }, 5000); // Try to reconnect every 5 seconds
};