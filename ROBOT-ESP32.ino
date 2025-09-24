#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

#define MOTOR_L1_PWM_PIN 23
#define MOTOR_L1_DIR_PIN 22

#define MOTOR_L2_PWM_PIN 19
#define MOTOR_L2_DIR_PIN 18

#define MOTOR_R1_PWM_PIN 17
#define MOTOR_R1_DIR_PIN 16

#define MOTOR_R2_PWM_PIN 4
#define MOTOR_R2_DIR_PIN 2

#define pwmFrequency 5000
#define pwmResolution 8 

#define channel_0 0
#define channel_1 1
#define channel_2 2
#define channel_3 4

#define Duty_Cycle 127

const char* ssid = "WE_3A36D0";
const char* password = "09046290";
String HTML = "<html><body>\
                <h1>ESP32 Web</h1>\
                <button onclick=\"sendCommand('Left');\">Left</button>\
                <button onclick=\"sendCommand('Right');\">Right</button>\
                <button onclick=\"sendCommand('Up');\">Up</button>\
                <button onclick=\"sendCommand('Down');\">Down</button>\
                <button onclick=\"sendCommand('Stop');\">Stop</button>\
                <script>\
                 const sendCommand = (command) => {\
                  var xhttp = new XMLHttpRequest();\
                  xhttp.onreadystatechange = function() {\
                    if (this.readyState == 4 && this.status == 200) {\
                      console.log('Command sent successfully: ' + command);\
                    }\
                  };\
                  xhttp.open('GET', '/' + command, true);\
                  xhttp.send();\
                };\
                </script>\
                </body></html>";


void Server_On();
void handle_NotFound();
void HandleRoot();
void Stop();
void Forward();
void Backward();
void Left();
void Right();

void setup()
{
  Serial.begin(115200);
  
  pinMode(MOTOR_L1_DIR_PIN,OUTPUT); 
  pinMode(MOTOR_L2_DIR_PIN,OUTPUT);
  pinMode(MOTOR_R1_DIR_PIN,OUTPUT); 
  pinMode(MOTOR_R2_DIR_PIN,OUTPUT);
  
  pinMode(MOTOR_L1_PWM_PIN,OUTPUT);
  pinMode(MOTOR_L2_PWM_PIN,OUTPUT);
  pinMode(MOTOR_R1_PWM_PIN,OUTPUT);
  pinMode(MOTOR_R2_PWM_PIN,OUTPUT);

  ledcSetup(channel_0,pwmFrequency,pwmResolution); 
  ledcAttachPin(MOTOR_L1_PWM_PIN,channel_0);
  
  ledcSetup(channel_1,pwmFrequency,pwmResolution); 
  ledcAttachPin(MOTOR_L2_PWM_PIN,channel_1);
  
  ledcSetup(channel_2,pwmFrequency,pwmResolution); 
  ledcAttachPin(MOTOR_R1_PWM_PIN,channel_2);

  ledcSetup(channel_3,pwmFrequency,pwmResolution); 
  ledcAttachPin(MOTOR_R2_PWM_PIN,channel_3);
 
  WiFi.begin((char*)ssid, (char*)password);
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("Connecting Wifi ...........");
    delay(1000);
  }
  Serial.println("");
  Serial.println("WiFi connected successfully");
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP());
  server.begin();
  Server_On();
  Serial.println("Done .....");
}

void loop()
{
  server.handleClient();
}
void Server_On()
{
  server.on("/",HTTP_GET, HandleRoot);
  server.on("/Left",HTTP_GET,Left);
  server.on("/Right",HTTP_GET,Right);
  server.on("/Up",HTTP_GET, Forward);
  server.on("/Down",HTTP_GET,Backward);
  server.on("/Stop",HTTP_GET, Stop);
  server.onNotFound(handle_NotFound);

}
void handle_NotFound()
{
  Stop();
  server.send(404, "text/plain" , "Not Found");
}
void HandleRoot()
{
  server.send(200, "text/html", HTML);
}
void Forward()
{
  digitalWrite(MOTOR_L1_DIR_PIN,LOW);
  ledcWrite(channel_0,Duty_Cycle);
  digitalWrite(MOTOR_L2_DIR_PIN,LOW);
  ledcWrite(channel_1,Duty_Cycle);
  digitalWrite(MOTOR_R1_DIR_PIN,LOW);
  ledcWrite(channel_2,Duty_Cycle);
  digitalWrite(MOTOR_R2_DIR_PIN,LOW);
  ledcWrite(channel_3,Duty_Cycle);
  delay(500);
  server.send(200, "text/plain" , "Robot-Forwarding" );
  Serial.println("Robot-Forwarding");

}

void Backward()
{
  digitalWrite(MOTOR_L1_DIR_PIN,HIGH);
  ledcWrite(channel_0 ,Duty_Cycle);
  digitalWrite(MOTOR_L2_DIR_PIN,HIGH);
  ledcWrite(channel_1,Duty_Cycle);
  digitalWrite(MOTOR_R1_DIR_PIN,HIGH);
  ledcWrite(channel_2,Duty_Cycle);
  digitalWrite(MOTOR_R2_DIR_PIN,HIGH);
  ledcWrite(channel_3,Duty_Cycle);
  delay(500);
  server.send(200, "text/plain" , "Robot-Backwarding" );
  Serial.println("Robot-Backwarding");

}

void Left()
{
  digitalWrite(MOTOR_L1_DIR_PIN,LOW);
  ledcWrite(channel_0, Duty_Cycle);
  digitalWrite(MOTOR_L2_DIR_PIN,LOW);
  ledcWrite(channel_1, Duty_Cycle);
  digitalWrite(MOTOR_R1_DIR_PIN,HIGH);
  ledcWrite(channel_2, Duty_Cycle);
  digitalWrite(MOTOR_R2_DIR_PIN,HIGH);
  ledcWrite(channel_3, Duty_Cycle);
  delay(500);
  server.send(200, "text/plain" , "Robot-Lefting" );
  Serial.println("Robot-Lefting");

}

void Right()
{
  digitalWrite(MOTOR_L1_DIR_PIN,HIGH);
  ledcWrite(channel_0,Duty_Cycle );
  digitalWrite(MOTOR_L2_DIR_PIN,HIGH);
  ledcWrite(channel_1,Duty_Cycle );
  digitalWrite(MOTOR_R1_DIR_PIN,LOW);
  ledcWrite(channel_2,Duty_Cycle );
  digitalWrite(MOTOR_R2_DIR_PIN,LOW);
  ledcWrite(channel_3,Duty_Cycle );
  delay(500);
  server.send(200, "text/plain" , "Robot-Right" );
  Serial.println("Robot-Right");

}

void Stop()
{
   digitalWrite(MOTOR_L1_DIR_PIN,HIGH);
   ledcWrite(channel_0, 0);
   digitalWrite(MOTOR_L2_DIR_PIN,HIGH);
   ledcWrite(channel_1, 0);
   digitalWrite(MOTOR_R1_DIR_PIN,HIGH);
   ledcWrite(channel_2, 0);
   digitalWrite(MOTOR_R2_DIR_PIN,HIGH);
   ledcWrite(channel_3, 0);
   server.send(200, "text/plain" , "STOP" );
   Serial.println("STOP");
}
