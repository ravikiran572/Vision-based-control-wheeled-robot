#define IN_1 D3
#define IN_2 D4
#define IN_3 D7
#define IN_4 D8


#include <ESP8266WiFi.h>

String command;             //String to store app command state.
int speedCar = 800;         // 400 - 1023.
int speed_Coeff = 3;

const char* ssid = "NodeMCU Car";
int port =80;
WiFiServer server(port);

void setup() {
 
 pinMode(IN_1, OUTPUT);
 pinMode(IN_2, OUTPUT);
 pinMode(IN_3, OUTPUT);
 pinMode(IN_4, OUTPUT); 
  
  Serial.begin(9600);
  
// Connecting WiFi

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid);

  Serial.print(WiFi.softAPIP());
 
  server.begin();    
}

void goAhead(){ 

      digitalWrite(IN_1, LOW);
      analogWrite(IN_2, speedCar);

      digitalWrite(IN_3, LOW);
      analogWrite(IN_4, speedCar);
     
  }

void goBack(){ 

      analogWrite(IN_1, speedCar);
      digitalWrite(IN_2, LOW);
      

      analogWrite(IN_3, speedCar);
      digitalWrite(IN_4, LOW);
   
  }

void goRight(){ 

      analogWrite(IN_1, speedCar);
      digitalWrite(IN_2, LOW);


      digitalWrite(IN_3, LOW);
      analogWrite(IN_4, speedCar);
   
  }

void goLeft(){

      digitalWrite(IN_1, LOW);
     analogWrite(IN_2, speedCar);
   

      analogWrite(IN_3, speedCar);
      digitalWrite(IN_4, LOW);
    
  }

void goAheadRight(){
      
      digitalWrite(IN_1, LOW);
      analogWrite(IN_2, speedCar/speed_Coeff);
  
 
      digitalWrite(IN_3, LOW);
      analogWrite(IN_4, speedCar);
    
   }

void goAheadLeft(){
      
      digitalWrite(IN_1, LOW);
     analogWrite(IN_2, speedCar);
      

      digitalWrite(IN_3, LOW);
     analogWrite(IN_4, speedCar/speed_Coeff);
      
  }

void goBackRight(){ 

      analogWrite(IN_1, speedCar/speed_Coeff);
      digitalWrite(IN_2, LOW);
   

      analogWrite(IN_3, speedCar);
      digitalWrite(IN_4, LOW);
     
  }

void goBackLeft(){ 

      analogWrite(IN_1, speedCar);
      digitalWrite(IN_2, LOW);
     

      analogWrite(IN_3, speedCar/speed_Coeff);
      digitalWrite(IN_4, LOW);
     
  }

void stopRobot(){  


      digitalWrite(IN_1, LOW);
      digitalWrite(IN_2, LOW);


      digitalWrite(IN_3, LOW);
      digitalWrite(IN_4, LOW);
 
 }

void loop() {
    WiFiClient client  = server.available();
    if(client){
      while(client.connected()){
        if (client.available()>0){
          String command = client.readStringUntil('\n');
      if (command == "F") goAhead();
      else if (command == "B") goBack();
      else if (command == "L") goLeft();
      else if (command == "R") goRight();
      else if (command == "I") goAheadRight();
      else if (command == "G") goAheadLeft();
      else if (command == "J") goBackRight();
      else if (command == "H") goBackLeft();
      else if (command == "0") speedCar = 400;
      else if (command == "1") speedCar = 470;
      else if (command == "2") speedCar = 540;
      else if (command == "3") speedCar = 610;
      else if (command == "4") speedCar = 680;
      else if (command == "5") speedCar = 750;
      else if (command == "6") speedCar = 820;
      else if (command == "7") speedCar = 890;
      else if (command == "8") speedCar = 960;
      else if (command == "9") speedCar = 1023;
      else if (command == "S") stopRobot();
      }
}
    }
}
