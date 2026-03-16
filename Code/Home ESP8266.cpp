#include <ESP8266WiFi.h>
#include <WebSocketsServer.h>
#include <WiFiUdp.h>
#include <ESP8266HTTPClient.h>

WebSocketsServer webSocket = WebSocketsServer(81);

const int flameSensorPin = 14;
int flameValue = 0;
bool flameDetected = false;

int stationNumber = 0;
int stationNumber1 =0;
// Define the maximum number of networks to store
const int MAX_NETWORKS = 20;

// Array to store RSSI values;
int rssiArray[MAX_NETWORKS];

// Wi-Fi credentials

// Station 1
const char* ssid1 = "station-1";
const char* password1 = "012345678";

// Station 2
const char* ssid2 = "station-2";
const char* password2 = "012345678";

// Robot's IP address and port
IPAddress robotIP(192, 168, 1, 100); // Replace with the robot's IP
const int robotPort = 8888;

WiFiUDP udp;

// Coordinates declaration
int x=0;
int y=0;
int coordinx=0;
int coordiny=0;


void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  switch(type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Disconnected!\n", num);
      break;
    case WStype_CONNECTED:
      {
        IPAddress ip = webSocket.remoteIP(num);
        Serial.printf("[%u] Connected from %d.%d.%d.%d\n", num, ip[0], ip[1], ip[2], ip[3]);
      }
      break;
    case WStype_TEXT:
      Serial.printf("[%u] Received TEXT: %s\n", num, payload);
      break;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(flameSensorPin, INPUT);

  // Initialize UDP
  udp.begin(8888);

    Serial.println("\nScanning for Wi-Fi networks...");
  
  // Perform a Wi-Fi scan
  int n = WiFi.scanNetworks();
  
  if (n == 0) {
    Serial.println("No networks found.");
  } else {
    Serial.println("Networks found:");
    for (int i = 0; i < n; i++) {
      // Print SSID and RSSI of each network
      // Serial.printf("%d: %s, RSSI: %d dBm\n", i + 1, WiFi.SSID(i).c_str(), WiFi.RSSI(i));
       rssiArray[i] = WiFi.RSSI(i);
      delay(10); // Small delay for stability
    }
       Serial.println("\nRSSI Array:");
         // Find the maximum RSSI value
    int maxRSSI = rssiArray[0]; // Assume the first value is the maximum
    String desiredSSID=WiFi.SSID(0);
    for (int i = 0; i < n; i++) {
      // Serial.printf("Network %d: %d dBm\n", i + 1, rssiArray[i]);
      Serial.printf("%d: %s, RSSI: %d dBm\n", i + 1, WiFi.SSID(i).c_str(), rssiArray[i]);
       if (rssiArray[i] > maxRSSI) {
        maxRSSI = rssiArray[i];
       desiredSSID=WiFi.SSID(i);
      }
    }

    if(desiredSSID == ssid1){
          // Connect to Wi-Fi
  WiFi.begin(ssid1, password1);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected to station 1");
  stationNumber = 1;
       x = 2;
       y = -2;
    }else if(desiredSSID == ssid2){
          // Connect to Wi-Fi
  WiFi.begin(ssid2, password2);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected to station 2");
  stationNumber = 2;
       x = 3;
       y = 2;
    }else{
      Serial.println("ERROR");
    }
    // Print the maximum RSSI value
    Serial.printf("\nMaximum RSSI: %d dBm\n SSID: %s \n", maxRSSI, desiredSSID.c_str());
  }


  Serial.println("\nWiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
}

void loop() {
  webSocket.loop();
  
 flameValue = analogRead(flameSensorPin);
  if(flameValue > 800){
    sendCoordinates(x, y);
    flameDetected = true;
    coordinx=x;
    coordiny=y;
    stationNumber1=stationNumber;
     delay(500); // Send data every 0.5 second
  }
  
  String json = "{\"value\":" + String(flameValue) + 
                ",\"detected\":" + String((flameValue > 800) ? "true" : "false") + 
                 ",\"coordinx\":" +  String(coordinx) + 
                 ",\"coordiny\":" +  String(coordiny) +
                 ",\"stationNumber\":" +  String(stationNumber1) + "}";
  

  webSocket.broadcastTXT(json);
  
 

}

// Sending Coordinates to the Robot 

void sendCoordinates(int x, int y) {
  // Create a message with X and Y coordinates
  String message = String(x) + "," + String(y);

  // Send the message via UDP
  udp.beginPacket(robotIP, robotPort);
  udp.write((const uint8_t*)message.c_str(), message.length());
  udp.endPacket();

  // Serial.println("Sent: " + message);
}