
let socket;
const espIpInput = document.getElementById('flameStatusText');

// For ESP8266 WebSocket connection
function connectWebSocket() {
    const espIp = '172.20.10.7'; 
     

    const wsUrl = `ws://${espIp}:81/`;
     


    if (socket) {
        socket.close();
    }

    socket = new WebSocket(wsUrl);

    socket.onopen = function () {
        updateConnectionStatus('Connected to ESP8266', 'connected');
    };

    socket.onclose = function () {
        updateConnectionStatus('Disconnected from ESP8266', 'disconnected');
    };

    socket.onerror = function (error) {
        updateConnectionStatus('Connection error: ' + error.message, 'error');
    };

    socket.onmessage = function (event) {
        const data = JSON.parse(event.data);
        updateFlameStatus(data);
    };
}

// For ESP32 WebSocket connection
function connectWebSocket2() {
       const espIp = '192.168.1.100';
        const wsUrl = `ws://${espIp}:82/`;


    if (socket) {
        socket.close();
    }

    socket = new WebSocket(wsUrl);

    socket.onopen = function () {
        updateConnectionStatus('Connected to ESP32', 'connected');
    };

    socket.onclose = function () {
        updateConnectionStatus('Disconnected from ESP32', 'disconnected');
    };

    socket.onerror = function (error) {
        updateConnectionStatus('Connection error: ' + error.message, 'error');
    };

    socket.onmessage = function (event) {
        const robotData = JSON.parse(event.robotData);
        updateESP32Date(robotData);
    };
}

function updateConnectionStatus(message, status) {
    const statusElement = document.getElementById('connectionStatus');
    statusElement.textContent = message;
    statusElement.className = 'connection-status ' + status;
}

function updateFlameStatus(data) {
    const flameStatusText = document.getElementById('flameStatusText');
    const coordinx = document.getElementById('coordinx');
     const coordiny = document.getElementById('coordiny');

     const stationNumber = document.getElementById('stationNumber');
        
         
            coordinx.textContent = data.coordinx;
            coordiny.textContent = data.coordiny;
            stationNumber.textContent = data.stationNumber;

    if (!data.detected) {
        flameStatusText.textContent = ' NO FIRE DETECTED';
    } else {
        flameStatusText.textContent = 'FIRE DETECTED!';
    }
}
function updateESP32Date(robotData) {
   
     const currentx = document.getElementById('currentx');
     const currenty = document.getElementById('currenty');
   
        
            currentx.textContent = robotData.currentx;
            currenty.textContent = robotData.currenty;
            
}



window.onload = function() {
    // Auto-connect if needed (or remove these lines for manual connection)
    connectWebSocket();
    connectWebSocket2();
};