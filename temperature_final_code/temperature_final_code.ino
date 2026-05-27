//Well, damn Jackie! I can't control the weather!

/*
Pros:
- LEDs working well
- potentiometer working well
- buzzer works
- sendwificommands() now a separate function instead of all content in the void loop()
- servo working well
- buzzer working well
- runalways() also a separate function now
- WiFi code clarified
- placed print statements to make code clearer
- Clear comments
- functions re-ordered sensibly

NEW:
- only sends data to ThingSpeak once every 7 iterations

 */
 
#include <SoftwareSerial.h>
#include <Servo.h>
#include <dht11.h>  //including necessary libraries 
#define RX 2
#define TX 3
#define dht_apin 11 //dht temperature sensor connected to pin11

dht11 dhtObject; //create a dht object to use temperature sensor
Servo myservo; //create servo object to control a servo

String AP = "YOUR_WIFI_SSID";           // SSID NAME
String PASS = "YOUR_WIFI_PASSWORD";           // SSID PASSWORD
String API = "YOUR_THINGSPEAK_API_KEY";    // API KEY from ThingSpeak
String HOST = "api.thingspeak.com"; 
String PORT = "80";
int countTimeCommand; 
boolean found = false; 

int redpin = 7;    // pin for the red LED
int bluepin = 5;   // pin for the  blue LED
int greenpin = 6;  // pin for the green LED
int buzzerPin = 10; // pin for the buzzer
int potPin = 0;     // pin for the potentiometer
  
SoftwareSerial esp8266(RX,TX); //enable serial communication between Arduino <--> WiFi module
  
void setup() {

  pinMode(redpin, OUTPUT); 
  pinMode(bluepin, OUTPUT);
  pinMode(greenpin, OUTPUT);  
  pinMode (buzzerPin, OUTPUT); //set all LED pins and buzzer pin to output mode
  myservo.attach(9);  //attachs the servo on pin 9 to servo object
  myservo.write(0);   //set servo to 0 degrees
  digitalWrite (buzzerPin, 0); //set buzzer pin to 0
  
  
  Serial.begin(9600); // exchange messages with the Serial Monitor at 9600 baud rate
  esp8266.begin(115200); // ESP8266 WiFi module baud rate
  Serial.println("Resetting WiFi module...");
  sendCommand("AT+RST",5,"OK"); // reset module
  Serial.println("WiFi module connecting...");
  sendCommand("AT",5,"OK"); //check if the module is connected properly and its functioning
  Serial.println("Setting WiFi module to mode 1...");
  sendCommand("AT+CWMODE=1",5,"OK"); //This sets the station mode
  Serial.println("Connecting to WiFi...");
  sendCommand("AT+CWJAP=\""+ AP +"\",\""+ PASS +"\"",20,"OK"); //This connects the ESP8266 to the specified SSID 
  Serial.println("****************************************************************************");
  Serial.println(" ");
 
}

void loop() 
{
  int i = 0;

  while (i < 7){
    runalways(); //for constant monitoring of temperature and humidity
    i = i+1;
  }
    Serial.println("Sending data through WiFi...");
    Serial.println(" ");
    sendwificommands();  //upload temperature and humidity data to ThingSpeak about once in 15 seconds
  
}

void runalways()
{

  int v = analogRead(potPin);  //get value from potentiometer (1-1023)
  int min_v = map(v, 0, 1023, 10, 40); //scale value down to a range of 10-40 -> this is the minimum val for normal temperature range
  int max_v = min_v + 10; //Maximum val for normal temperature range

  digitalWrite (buzzerPin, 0); //stop buzzer, if on

  //Let user know what they've set the normal temperature range to
  Serial.println(" ");
  Serial.print("Normal temperature range set: ");
  Serial.print(min_v);
  Serial.print( " to ");
  Serial.print(max_v);
  Serial.println("(inclusive of both values) for the following iteration:");
  Serial.println(" ");  
  delay(1000);  

  //get and print temperature and humidity
  int tempC = getTemp();
  String humidity = getHumidityValue();

  Serial.print(" Temperature (in Celsius) =");
  Serial.println(tempC);
  Serial.print(" Humidity (in %) =");
  Serial.println(humidity);
  Serial.println(" ");
  delay(1000);
  
  
  if (tempC < min_v) //if temperature falls below given range
  {
    digitalWrite(bluepin, 255); //show blue light
    digitalWrite(redpin,0);
    digitalWrite(greenpin, 0);
    digitalWrite (buzzerPin, HIGH);  //set buzzer sound to high
    Serial.println("!TOO COLD!");   //print state
    Serial.println(" ");
  }
  
  if (tempC >= min_v && tempC <=max_v) //if temperature is in given range
  {
    digitalWrite(greenpin, 255); //show green light
    digitalWrite(bluepin, 0);
    digitalWrite(redpin, 0);
    Serial.println("Within range :)"); //print state
    Serial.println(" ");
  }

  if (tempC > max_v) //if temperature is above given range
  {
    digitalWrite(greenpin, 0);
    digitalWrite(bluepin, 0);
    digitalWrite(redpin, 255); //show red light
    digitalWrite (buzzerPin, HIGH); //set buzzer sound to high
    Serial.println("!TOO HOT!");  //print state
    Serial.println(" ");
    
    for (int r = 1; r<=3; r++)  //move servo motor
    {
      myservo.write(0);
      delay(500);
      myservo.write(180);
      delay(500);
      myservo.write(0);
      delay(500);
    }
       
  }

 delay(500);
 Serial.println("****************************************************************************"); 

}


String getTemperatureValue() //get temperature in String from DHT11 sensor
{

   dhtObject.read(dht_apin);
   int temp = dhtObject.temperature;
   return String(temp); 
  
}

int getTemp() //get temperature in int from DHT11 sensor
{ 

   dhtObject.read(dht_apin);
   int temp = dhtObject.temperature;
   return temp; 
  
}

String getHumidityValue() //get humidity in String from DHT11 sensor
{ 

   dhtObject.read(dht_apin);
   int humidity = dhtObject.humidity;
   return String(humidity); 
  
}

void sendwificommands() //Transfer temperature and humidity data to ThingSpeak
{
  String getData = "GET /update?api_key="+ API +"&field1="+getTemperatureValue()+"&field2="+getHumidityValue(); //get temperature and humidity data to be sent
  sendCommand("AT+CIPMUX=1",10,"OK"); //This AT Command is used to enable multiple TCP Connections
  sendCommand("AT+CIPSTART=0,\"TCP\",\""+ HOST +"\","+ PORT,15,"OK"); //This AT Command is used to establish TCP connection 
  sendCommand("AT+CIPSEND=0," + String(getData.length()+4),10,">"); //AT+CIPSEND AT command is used to send the data over the TCP connection
  esp8266.println(getData); 
  delay(100);
  sendCommand("AT+CIPCLOSE=0",5,"OK"); //AT+CIPCLOSE AT command closes the TCP connection
  Serial.println("****************************************************************************");
}

void sendCommand(String command, int maxTime, char readReplay[]) 
{
  //Serial.print("at command => ");
  //Serial.print(command);
  //Serial.print(" ");
 
  while(countTimeCommand < (maxTime*1)) //in the given time: or while current time is less than max time given 
  {
    esp8266.println(command);//Here, we are sending this command on WiFi module
    delay(10);
    if(esp8266.find(readReplay)) //reading data from datastream "command" until the last character is found, to verify that the full command has gone through
    {
      found = true; 
      break;
    }
  
    countTimeCommand++; //increase the current time
  }
  
    if(found == true)
    {
      Serial.println("Successfully communicated with WiFi"); //full command present because last character was found
      countTimeCommand = 0; //reset time
    }
  
    if(found == false)
    {
      Serial.println("Some issues in communicating with WiFi"); //full command not read because last character was not found
    countTimeCommand = 0; //reset time
    }
  
    found = false; //reset found
 }
 
