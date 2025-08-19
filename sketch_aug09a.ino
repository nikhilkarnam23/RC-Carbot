#include <ESP8266WiFi.h>

WiFiClient client;                     //hosting a web server
WiFiServer server(80);

const char* ssid = "Nishan";            //userid and password of the respective network your nodemcu is connecting to
const char* password = "12345670";
const int in1 = 5;
const int in2 = 4;
const int in3 = 0;
const int in4 = 2;
const int e1 = 12;
const int e2 = 13;



String  data =""; 
int dlength;
int spd = 255;

void setup() 
{
  Serial.begin(9600);
  connect_wifi();
  server.begin();
  pinMode(in1,OUTPUT);
  pinMode(in2,OUTPUT);
  pinMode(in3,OUTPUT);
  pinMode(in4,OUTPUT);
  pinMode(e1,OUTPUT);
  pinMode(e2,OUTPUT);
  digitalWrite(in1,LOW);
  digitalWrite(in2,LOW);
  digitalWrite(in3,LOW);
  digitalWrite(in4,LOW);
  analogWrite(e1,255);
  analogWrite(e2,255);

  
}

void loop() 
{
 
  analogWrite(e1,spd);
  analogWrite(e2,spd);
  client = server.available();
  
  if (!client) return; 
  data = getclientdata ();
  dlength = data.length();
  if (data){
    
     if (dlength == 3){
      spd = data.toInt();
      }
     if (data == "U" ){
      digitalWrite(in1,HIGH);
      digitalWrite(in2,LOW);
      digitalWrite(in3,HIGH);
      digitalWrite(in4,LOW);
      
      }
    else if (data == "D" ){
      digitalWrite(in1,LOW);
      digitalWrite(in2,HIGH);
      digitalWrite(in3,LOW);
      digitalWrite(in4,HIGH);
      
      }
   
    else if (data == "L" ){
      digitalWrite(in1,HIGH);
      digitalWrite(in2,LOW);
      digitalWrite(in3,LOW);
      digitalWrite(in4,HIGH);
          
      }
   
    else if (data == "S" ){
      digitalWrite(in1,LOW);
      digitalWrite(in2,LOW);
      digitalWrite(in3,LOW);
      digitalWrite(in4,LOW);
      
      }
   else if (data == "R" ){
      digitalWrite(in1,LOW);
      digitalWrite(in2,HIGH);
      digitalWrite(in3,HIGH);
      digitalWrite(in4,LOW);
      
      }
   
    else if (data == "UL" ){
      digitalWrite(in1,HIGH);
      digitalWrite(in2,LOW);
      digitalWrite(in3, HIGH);
      digitalWrite(in4,LOW);
      analogWrite(e1,spd/6);
      analogWrite(e2,spd);
      
      }
    else if (data == "UR" ){
      digitalWrite(in1,HIGH);
      digitalWrite(in2,LOW);
      digitalWrite(in3, HIGH);
      digitalWrite(in4,LOW);
      analogWrite(e1,spd);
      analogWrite(e2,spd/6);
      
      }
    else if (data == "DR" ){
      digitalWrite(in1,LOW);
      digitalWrite(in2,HIGH);
      digitalWrite(in3, LOW);
      digitalWrite(in4,HIGH);
      analogWrite(e1,spd);
      analogWrite(e2,spd/6);
       
      }
    else if (data == "DL" ){
      digitalWrite(in1,LOW);
      digitalWrite(in2,HIGH);
      digitalWrite(in3, LOW);
      digitalWrite(in4,HIGH);
      analogWrite(e1,spd/6);
      analogWrite(e2,spd);
      
      }
    else if (data == "SL" ){
      digitalWrite(in1,LOW);
      digitalWrite(in2,LOW);
      digitalWrite(in3, LOW);
      digitalWrite(in4,LOW);
      
      }  
    }

  
    
}

void connect_wifi()
{
  WiFi.begin(ssid, password);
  Serial.println("Connecting...");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(200);
    Serial.print(".");
  }
  
  Serial.println("\n\n");
  Serial.println("WiFi connected");
  Serial.print("NodeMCU Local IP: ");         //dynamically assigned IP over which your server is hosted
  Serial.println((WiFi.localIP()));
}

String getclientdata (void)
{ 
  while(!client.available())                  //wait till client is avaliable
  {
    delay(1); 
    Serial.print(".");
  }

  Serial.println();                                                //read the data from client
  String data = client.readStringUntil('\r');

  Serial.println("");
  Serial.print("INCOMING DATA: ");                //recognising the structure of incoming data
  Serial.println(data);
  Serial.print("length: ");
  Serial.println(data.length());
  Serial.println(data);
  Serial.println("END OF DATA");
  data.remove(0,12);     
  Serial.print("Parsed data:");
  Serial.println(data);//parse the input data to obtain only the required attributes

  
  if (data.length() == 10) {
    Serial.println(data.length());
    data.remove(1,9);
  }
  else if (data.length() == 11){
    Serial.println(data.length());
    data.remove(2,10);
    }
  else{
    Serial.println(data.length());
    data.remove(3,12);
    }
  Serial.print("Parsed data:");
  Serial.println(data);
  
  Serial.print("parsed data length: ");
  Serial.println(data.length());
  
  return data;
}
