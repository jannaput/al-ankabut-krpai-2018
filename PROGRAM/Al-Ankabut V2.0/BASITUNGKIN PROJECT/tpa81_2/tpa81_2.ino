#include <Wire.h>   // memasukan library I2C
#include "TPA81.h"  // memasukan library TPA81.h


TPA81 tpa;

void setup() {
Serial.begin(9600);
Wire.begin();
}

void loop (){
Serial.print(tpa.getAmbient());
Serial.print(" ");
for (int i=1; i<=8; i++){  
Serial.print(tpa.getPoint(i));
Serial.print("   ");
}
Serial.println(" ");}
