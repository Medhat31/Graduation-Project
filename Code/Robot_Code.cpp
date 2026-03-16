#include <Arduino.h>
// Receiving Coordinates Libraries
#include <WiFi.h>
#include <WiFiUdp.h>
#include <WebSocketsServer.h>
WebSocketsServer webSocket = WebSocketsServer(82);

#define LPWM 2
#define RPWM 5
#define IN3 16
#define IN4 17
#define IN1 0
#define IN2 4
#define Right_IR 34
#define Left_IR 35
#define PUMP 14
#define FLAME 21
#define BUZZER 18
#define STATUS 22


// Function Prototypes
void executeTurn();
void moveForward();
void turnRight();
void turnLeft();
void stopMotors();
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length);

// Parameters
int rotatingTime = 1200;
int forwardSpeed = 60;
int rotatingSpeed = 140;  
int leftSpeed = forwardSpeed; 
int rightSpeed = forwardSpeed; 

// Intersection control Parameters
int counterX = 0;
int counterY = 0;
int x = 0;
int y = 0;
bool isFollowingX = true;
bool intersectionFlag = false;

// Wifi Variables (Initial)
char* ssid = "station-2";
const char* password = "012345678";

// UDP port
const int udpPort = 8888;
WiFiUDP udp;

boolean fire = false;

void setup() {
  // Serial Monitor Initialization For Debugging
  Serial.begin(115200);

// Output Pins Initialization (For Actuators)
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(PUMP, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Input Pins Initialization (For Sensors)
  pinMode(Right_IR, INPUT);
  pinMode(Left_IR, INPUT);
  pinMode(FLAME, INPUT);
  pinMode(WIRE, INPUT);

  // Choosing ssid (based on status)
  if(digitalRead(STATUS) == 1){
    ssid = "station-1";
  }else{
    ssid = "station-2";
  }

    // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Initialize UDP
  udp.begin(udpPort);

  // Initialize Websocket
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);

// Stopping the motor in the beginning
  stopMotors();
  // Delay to put the robot in the ground
  delay(3000);
  Serial.println("Starting...");
}

void loop() {

  // Websocket code to send code current location (Coordinates) to the website
  webSocket.loop();
  String json = "{\"currentx\":" +  String(counterX) + 
                 ",\"currenty\":" +  String(counterY) +
                 "}";

  webSocket.broadcastTXT(json);

   // Check for incoming UDP packets Coming from fire place (ESP8266)
  int packetSize = udp.parsePacket();
  if (packetSize) {
    // Read the packet
    char packetBuffer[255];
    int len = udp.read(packetBuffer, 255);
    if (len > 0) {
      packetBuffer[len] = '\0'; // Null-terminate the string
    }

    // Parse X and Y coordinates
    String message = String(packetBuffer);
    int commaIndex = message.indexOf(',');
     x = message.substring(0, commaIndex).toInt();
     y = message.substring(commaIndex + 1).toInt();
  }

  if(x != 0 && y != 0){
  int left_ir = digitalRead(Left_IR);
  int right_ir = digitalRead(Right_IR);
  int flame = digitalRead(FLAME);

  if(flame == 1){
    fire = true;
  }

  // Intersection detection logic
  if (left_ir == 1 && right_ir == 1 && !intersectionFlag) {
    intersectionFlag = true;
    if (isFollowingX) {
      counterX++;
    } else {
      counterY++;
    }

     // Check if turn is needed
    if (isFollowingX && counterX >= x) {
      executeTurn();
      isFollowingX = false;
    } else if (!isFollowingX && counterY >= abs(y)) {
       stopMotors();
      //  Send Robot Final Destination
      webSocket.loop();
  // The main code for receiving coordinates from the disastered place
    String json = "{\"currentx\":" +  String(counterX) + 
                 ",\"currenty\":" +  String(counterY) +
                 "}";
      webSocket.broadcastTXT(json);
       if(flame == 0){
       fire = true;
       }

      while(fire == true){
        put_off_fire();
      }
        
        Serial.println("Mission Complete!");
        while(1); // Stop program execution
       }
    }
   else if ((left_ir == 0 && right_ir == 0) || (left_ir == 1 && right_ir == 0) || (left_ir == 0 && right_ir == 1)) {
    // Robot left the intersection completely
    intersectionFlag = false;
     digitalWrite(PUMP, LOW); // Ensure pump is off when not at destination
    moveForward();
    }
  }
  
}
void executeTurn() {
  Serial.println("Executing right turn...");
  // Changing Speed for rotation as the robot is heavy
  leftSpeed = rotatingSpeed;
  rightSpeed = rotatingSpeed;
  stopMotors();
  delay(200);
  if(y > 0){
  turnRight();
  }else if(y < 0){
  turnLeft();
  }
  delay(rotatingTime);
  leftSpeed = forwardSpeed;
  rightSpeed = forwardSpeed;
  stopMotors();
  delay(500);
}
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(RPWM, rightSpeed);
  analogWrite(LPWM, leftSpeed);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(RPWM, rightSpeed);
  analogWrite(LPWM, leftSpeed);
}

void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(RPWM, rightSpeed);
  analogWrite(LPWM, leftSpeed);
}

void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(RPWM, rightSpeed);
  analogWrite(LPWM, leftSpeed);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(RPWM, 0);
  analogWrite(LPWM, 0);
}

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

void put_off_fire() {
    digitalWrite(PUMP, HIGH); 
    digitalWrite(BUZZER, HIGH); 
    delay(1000);
  if(digitalRead(FLAME) == 0){
  fire=false;
  digitalWrite(PUMP,LOW);
  digitalWrite(BUZZER, LOW); 
  }else{
    fire = true;
  }
}
