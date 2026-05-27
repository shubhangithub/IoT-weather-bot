/*
Pros:
LEDs working well

Cons:
- no other feature
- WiFi code not clear enough
- Not well-commented
- Sending data to ThingSpeak every iteration, even though it can only accept once in 15 seconds

 */

#include <SoftwareSerial.h>
#include <dht11.h>
#define RX 2
#define TX 3
#define dht_apin 11 // Analog Pin sensor is connected to

dht11 dhtObject; //create a dht object



String AP = "YOUR_WIFI_SSID";           // AP NAME
String PASS = "YOUR_WIFI_PASSWORD";           // AP PASSWORD
String API = "YOUR_THINGSPEAK_API_KEY";    // Write API KEY
String HOST = "api.thingspeak.com";
String PORT = "80";
int countTrueCommand;
int countTimeCommand; 
boolean found = false; 
int valSensor = 1;

int redpin = 7; // select the pin for the red LED
int bluepin = 5; // select the pin for the  blue LED
int greenpin = 6; // select the pin for the green LED
  
SoftwareSerial esp8266(RX,TX); //enable serial communication between Arduino and WiFi module
  
void setup() {

  pinMode(redpin, OUTPUT); 
  pinMode(bluepin, OUTPUT);
  pinMode(greenpin, OUTPUT); //set all LED pins to output mode

  
  Serial.begin(9600); //get ready to exchange messages with the Serial Monitor at a data rate of 9600 bits per second. (baud rate)
  esp8266.begin(115200); //Sets the data rate in bits per second (baud) for serial data transmission.
  sendCommand("AT+RST",5,"OK"); // reset module
  Serial.println("WiFi module connecting...");
  sendCommand("AT",5,"OK"); //check if the module is connected properly and its functioning, the module will reply with an acknowledgment.
  Serial.println("Setting WiFi module to mode 1...");
  sendCommand("AT+CWMODE=1",5,"OK"); //This sets the Wifi mode. It should be always set to Mode 1 if the module is going to be used as a node (Like our mobile’s connection to the access points)
  Serial.println("Connecting to WiFi...");
  sendCommand("AT+CWJAP=\""+ AP +"\",\""+ PASS +"\"",20,"OK"); //This connects the ESP8266 to the specified SSID in the AT command mentioned in the previous code.

}

void loop() {

 String getData = "GET /update?api_key="+ API +"&field1="+getTemperatureValue()+"&field2="+getHumidityValue();
 
 sendCommand("AT+CIPMUX=1",5,"OK"); //This AT Command is used to enable or disable multiple TCP Connections.
 sendCommand("AT+CIPSTART=0,\"TCP\",\""+ HOST +"\","+ PORT,15,"OK"); //This AT Command is used to establish one of the three connections: TCP, UDP or SSL
 sendCommand("AT+CIPSEND=0," + String(getData.length()+4),10,">"); //AT+CIPSEND AT command is used to send the data over the TCP or UDP connection.
 esp8266.println(getData); 
 delay(1500);
 countTrueCommand++;
 sendCommand("AT+CIPCLOSE=0",15,"OK"); //

 
  
  dhtObject.read(dht_apin);
  int tempC = dhtObject.temperature;
  
  if (tempC < 20)
  {
    digitalWrite(bluepin, 255);
    digitalWrite(redpin,0);
    digitalWrite(greenpin, 0);
    
  }
  
  if (tempC > 20 && tempC <35 )
  {
    analogWrite(greenpin, 255);
    digitalWrite(bluepin, 0);
    digitalWrite(redpin, 0);
  }

  if (tempC > 35)
  {
    analogWrite(greenpin, 0);
    digitalWrite(bluepin, 0);
    digitalWrite(redpin, 255);

  }

 delay(500); 


}

String getTemperatureValue(){

   dhtObject.read(dht_apin);
   Serial.print(" Temperature(C)= ");
   int temp = dhtObject.temperature;
   Serial.println(temp); 
   delay(50);
   return String(temp); 
  
}

String getHumidityValue(){

   dhtObject.read(dht_apin);
   Serial.print(" Humidity in %= ");
   int humidity = dhtObject.humidity;
   Serial.println(humidity);
   delay(50);
   return String(humidity); 
  
}

void sendCommand(String command, int maxTime, char readReplay[]) {
  //Serial.print(countTrueCommand);
  //Serial.print(". at command => ");
  //Serial.print(command);
  //Serial.print(" ");
  while(countTimeCommand < (maxTime*1))
  {
    esp8266.println(command);//at+cipsend
    if(esp8266.find(readReplay))//ok
    {
      found = true;
      break;
    }
  
    countTimeCommand++;
  }
  
  if(found == true)
  {
    //Serial.println("Success");
    countTrueCommand++;
    countTimeCommand = 0;
  }
  
  if(found == false)
  {
    //Serial.println("Fail");
    countTrueCommand = 0;
    countTimeCommand = 0;
  }
  
  found = false;
 }
