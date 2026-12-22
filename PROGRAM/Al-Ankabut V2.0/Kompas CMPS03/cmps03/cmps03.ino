#include <Wire.h>

#define ADDRESS 0x60 //defines address of compass

void setup(){
Wire.begin(); //conects I2C
Serial.begin(9600);
}

void loop(){
  byte highByte;
  byte lowByte;
   Wire.beginTransmission(ADDRESS);
   Wire.write(2);
   Wire.endTransmission();
   Wire.requestFrom(ADDRESS, 2);
   while(Wire.available() < 2);
   highByte = Wire.read();
   lowByte = Wire.read();
   unsigned int bearing = ((highByte<<8)+lowByte)/10; 
   if (bearing>36 && bearing<78){Serial.println("left");}
   else if(bearing>79 && bearing <123){Serial.println("up");}
   else if(bearing>126 && bearing < 307){Serial.println("right");}
   else if((bearing>1 && bearing<24) || (bearing>335 && bearing<360)){Serial.println("down");}
   else Serial.println("error");
}
