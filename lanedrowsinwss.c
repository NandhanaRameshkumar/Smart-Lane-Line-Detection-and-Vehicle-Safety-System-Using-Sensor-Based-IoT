#include "ESP8266WiFi.h"
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const char* ssid = "iot" ;
const char* password = "123456789";

const char* host = "iotwebserver.in";                                                                                                                   
String line,rfid;

const int rirpin=14,lirpin=12,eyepin=13,buzzer=2;
int rir=0,lir=0,eye=0;


void setup() {
  lcd.begin();
lcd.setCursor(0,0);
lcd.print("lane detection ");
lcd.setCursor(0,1);
lcd.print("  SYSTEM");
delay(3000);
lcd.clear();
lcd.setCursor(0,0);
lcd.print("Connecting to ");
lcd.setCursor(0,1);
lcd.print(ssid);
delay(2000);
Serial.begin(9600);
Serial.println();
Serial.println("Connecting to ");
Serial.println(ssid);
WiFi.begin(ssid, password);
while (WiFi.status() != WL_CONNECTED) {
delay(500);
Serial.println("*aWifi Not connected");
lcd.clear();
lcd.setCursor(0,0);
lcd.print("Wifi Not connected");
}
 Serial.println("");
 Serial.println("*aWiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  lcd.clear();
lcd.setCursor(0,0);
lcd.print("Wifi connected");
delay(3000);
pinMode(rirpin, INPUT);
pinMode(lirpin, INPUT);
pinMode(eyepin, INPUT);
pinMode(buzzer, OUTPUT);
}


void loop() {
rir=digitalRead(rirpin);
lir=digitalRead(lirpin);
eye=digitalRead(eyepin);
if(rir == LOW)
{
  lcd.clear();
  lcd.print("Right Side");
  digitalWrite(buzzer,HIGH);
  delay(1000);

  getdata("/upload.php?id=2ymroasj&data1=Right_side");
}
else if(lir == LOW)
{
  lcd.clear();
  lcd.print("Left Side");
   digitalWrite(buzzer,HIGH);
  delay(1000);
  getdata("/upload.php?id=2ymroasj&data1=Left_side");
}
else if(eye == LOW)
{
  lcd.clear();
   digitalWrite(buzzer,HIGH);
  lcd.print("Drowsiness Detected");
  delay(1000);
  getdata("/upload.php?id=2ymroasj&data1=Drowsiness_detected");
}
else 
{
  lcd.clear();
   
  lcd.print("NO DATA");
  delay(500);
  
}
}

void getdata(String url) 
{
lcd.clear();
lcd.print("Sending IOT");
  //WiFiClient client;
  WiFiClient client;
 // Serial.println(host);
 
  const int httpPort = 80;
  if (!client.connect(host, httpPort)) {
   Serial.println("connection failed");
   return;
  }
  else
  {
  //  Serial.println("Connection success");
  }

 
 // Serial.println(url);
   client.print(String("GET ") + url + " HTTP/1.1\r\n" +
 "Host: " + host + "\r\n" +
               "Connection: close\r\n\r\n");
   unsigned long timeout = millis();
   while (client.available() == 0) {
       if (millis() - timeout > 5000) {
        Serial.println(">>> Client Timeout !");
        client.stop();
        return;
       }
       else
       {
        Serial.println("Client Success");
       }
     }
     
     // Read all the lines of the reply from server and print them to Serial
      while(client.available()){
        line = client.readStringUntil('\n');
       Serial.println(line);
      }
      Serial.println(line);
      lcd.clear();
      lcd.print("Updated");      
      delay(1000);
       digitalWrite(buzzer,LOW);

 }
