#include <WiFi.h> 
#include <ESP8266WebServer.h>

ESP8266WebServer server(80);

const char* ssid ="zZ"; 
const char* password = "123456789";
String HTML = "<html><body>\
                <h1>ESP32 Web</h1>\
                <button onclick=\"sendCommand('left');\">Left</button>\
                <button onclick=\"sendCommand('right');\">Right</button>\
                <button onclick=\"sendCommand('up');\">Up</button>\
                <button onclick=\"sendCommand('down');\">Down</button>\
                <button onclick=\"sendCommand('stop');\">Stop</button>\
                <script>\
                function sendCommand(command) {\
                  var xhttp = new XMLHttpRequest();\
                  xhttp.open('GET', '/' + command, true);\
                  xhttp.send();\
                }\
                </script>\
                </body></html>"; 
                

void HandleRoot()
{
  server.send(200, "text/html",HTML);
  Stop(); 
}

void Server_On() 
{
  server.on("/",HandleRoot);
  server.on("/left",Left); 
  server.on("/right",Right); 
  server.on("/up",Forward); 
  server.on("/down",Backward); 
  server.on("/stop",Stop);
  server.onNotFound(handle_NotFound);

}
void Forward()
{
 digitalWrite(2,HIGH);
 delay(1000);
 digitalWrite(2,LOW);

 server.send(200,"text/plain" ,"OK" ); 
}

void Backward()
{
 digitalWrite(2,HIGH);
 delay(4000);
 digitalWrite(2,LOW);
  
 server.send(200,"text/plain" ,"OK" ); 
}

void Left()
{


 server.send(200,"text/plain" ,"OK" ); 
}

void Right()
{
  
 server.send(200,"text/plain" ,"OK" ); 
}

void Stop()
{

 server.send(200,"text/plain" ,"OK" ); 
}

void handle_NotFound()
{
 
 server.send(404,"text/plain" , "Not Found"); 
}

void setup() 
{
  Serial.begin(115200); 
  WiFi.begin((char*)ssid,(char*)password);
  pinMode(2,OUTPUT);
  while(WiFi.status() != WL_CONNECTED)
  {
  Serial.println("still trying to connect");
  delay(1000);
  }
  Serial.println("");
  Serial.println("WiFi connected successfully");
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP());  
  Server_On(); 
  server.begin(); 
  Serial.println("Done .....");
}

void loop()
{
 server.handleClient();
}
