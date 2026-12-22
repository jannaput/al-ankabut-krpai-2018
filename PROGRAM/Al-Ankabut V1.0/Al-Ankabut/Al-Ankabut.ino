#define X  0
#define Y  1
#define Z  2

#define KANAN 125
#define KIRI  126

#define PLUS   100
#define MIN    101
#define IDL    102

#define kaki1  0
#define kaki2  1
#define kaki3  2
#define kaki4  3

#define k11  1  
#define k12  2  
#define k13  3  
#define k21  4  
#define k22  5  
#define k23  6  
#define k31  7   
#define k32  8   
#define k33  9   
#define k41  10  
#define k42  11  
#define k43  12  
#define leher 20 
 
#define FLAME  150
#define ULT    151
#define GARIS_SOUND  152

#include <SoftwareSerial.h>
#include <LiquidCrystal.h>
#include <SharpIR.h>
#include "DynamixelSerial.h"
#include "DynamixelSerial1.h"
#include "DynamixelSerial2.h"
//#include "ik.h"

const float AXPOS_PER_DEG = 512.0f/180.0f;

const int HEAD_NORMAL = 380;
const int HEAD_RIGHT  = 90;
const int HEAD_LEFT   = 685;

const int FR = 0;
const int RI = 1;
const int BA = 2;
const int LE = 3;

const char REQUEST_COM           ='r';
const char REQUEST_ULTRASONIK    ='o';
const char REQUEST_SRFDEPAN      ='7';
const char REQUEST_SRFSERONG_KANAN     ='8';
const char REQUEST_SRFSERONG_KIRI     ='6';
const char REQUEST_SRFSAMPING_KANAN    ='9';
const char REQUEST_SRFSAMPING_KIRI    ='3';
const char REQUEST_UV            ='-';
const char REQUEST_GARIS         ='+';
const char REQUEST_FLAME         ='#';
const char REQUEST_PASS          ='}';

const char DEKAT = '4';
const char JAUH  = '5';

const char MAJU  = 'm';
const char BELOK_KANAN  = 'a';
const char BELOK_KANAN2 = 'y';
const char BELOK_KIRI   = 'd';
const char BELOK_KIRI2 = 'j';
const char ADA_BONEKA  = 'w';
const char SERONG_KIRI = 'e';
const char SERONG_KANAN = 'q';
const char BALIK_KIRI = 'f';
const char BALIK_KANAN = 'c';
const char IDLES = 'i';
const char TASANGKUIK = 't';
const char PADAMAN_API = 'p';
const char CHECK_API = '!';
const char TRACK_API = '$';
const char TIDAK_ADA_GARIS = '*';
const char GARIS = 'v';
const char JURING = ')';

//command dalam fungsi
const char BELOK_TARUIH = 'b';
const char MENTOK_DEPAN = 'u';
const char STOP_BELOK = 'x';
const char SENDED = '=';

DynamixelClassSerial din1;
DynamixelSerial1Class din2;
DynamixelSerial2Class din3;

LiquidCrystal lcd(13, 12, 11, 10, 9, 8);

const byte alertPin = 5;

int sp = 800;
int statStep = PLUS;
char command = 0;
char commandReq = 0;
char lastCommand = 0;

boolean adaApi=false;
boolean dluarRuangan = true;

int head = FR; 
int headPos = 0;

long disT;
long st;

float jln[4][4][3] = {{{51.3417f, 31.5228f, 57.805f}, {51.3417f, 50.2886f, 48.4306f}, {-36.871f, 35.3216f, 47.5485f}, {-36.871f, 30.4064f, 50.4031f}, }, 
{{36.871f, 30.4064f, 50.4031f}, {60.2569f, 30.5721f, 67.9181f}, {-14.0367f, 28.562f, 46.3958f}, {-51.3417f, 31.5228f, 57.805f}, }, 
{{51.3417f, 50.2886f, 48.4306f}, {51.3417f, 31.5228f, 57.805f}, {-36.871f, 30.4064f, 50.4031f}, {-36.871f, 35.3216f, 47.5485f}, }, 
{{60.2569f, 30.5721f, 67.9181f}, {36.871f, 30.4064f, 50.4031f}, {-51.3417f, 31.5228f, 57.805f}, {-14.0367f, 28.562f, 46.3958f}, }, 
};

float mndr[4][4][3] = { {{45.0013f, 40.8082f, 48.4306f}, {45.0013f, 31.1823f, 53.7274f}, {-45.0013f, 31.1823f, 53.7274f}, {-45.0013f, 35.9005f, 51.008f}, }, 
                          {{26.5658f, 29.4157f, 47.928f}, {56.3116f, 31.328f, 62.5546f}, {-26.5658f, 29.4157f, 47.928f}, {-56.3116f, 31.328f, 62.5546f}, }, 
                          {{45.0013f, 31.1823f, 53.7274f}, {45.0013f, 40.8082f, 48.4306f}, {-45.0013f, 35.9005f, 51.008f}, {-45.0013f, 31.1823f, 53.7274f}, }, 
                          {{56.3116f, 31.328f, 62.5546f}, {26.5658f, 29.4157f, 47.928f}, {-56.3116f, 31.328f, 62.5546f}, {-26.5658f, 29.4157f, 47.928f}, }, 
                        };
float bKiri[4][4][3] = {{{45.0013f, 31.1823f, 53.7274f}, {45.0013f, 45.9122f, 46.0067f}, {-45.0013f, 38.3301f, 49.7009f}, {-45.0013f, 31.1823f, 53.7274f}, }, 
                  {{24.4447f, 31.4249f, 55.7909f}, {24.4447f, 31.4249f, 55.7909f}, {-24.4447f, 31.4249f, 55.7909f}, {-24.4447f, 31.4249f, 55.7909f}, }, 
                  {{45.0013f, 45.9122f, 46.0067f}, {45.0013f, 31.1823f, 53.7274f}, {-45.0013f, 31.1823f, 53.7274f}, {-45.0013f, 38.3301f, 49.7009f}, }, 
                  {{65.558f, 31.4249f, 55.7909f}, {65.558f, 31.4249f, 55.7909f}, {-65.558f, 31.4249f, 55.7909f}, {-65.558f, 31.4249f, 55.7909f}, }, 
                  };
float bKanan[4][4][3] = {{{51.3417f, 36.0142f, 55.2229f}, {51.3417f, 31.5228f, 57.805f}, {-36.871f, 30.4064f, 50.4031f}, {-36.871f, 37.8713f, 46.1691f}, }, 
                  {{32.4721f, 31.5289f, 58.4665f}, {32.4721f, 31.5289f, 58.4665f}, {-15.2556f, 31.2177f, 53.9593f}, {-15.2556f, 31.2177f, 53.9593f}, }, 
                  {{51.3417f, 31.5228f, 57.805f}, {51.3417f, 36.0142f, 55.2229f}, {-36.871f, 37.8713f, 46.1691f}, {-36.871f, 30.4064f, 50.4031f}, }, 
                  {{68.9645f, 31.4449f, 61.0674f}, {68.9645f, 31.4449f, 61.0674f}, {-60.9472f, 30.6232f, 51.1284f}, {-60.9472f, 30.6232f, 51.1284f}, }, 
                  };

void setup(){
  Serial3.begin(9600);
  din1.begin(1000000, 2);   //leher
  din2.begin(1000000, 3);   //kaki 12
  din3.begin(1000000, 4);   //kaki 34
  lcd.begin(16, 2);

  pinMode(alertPin, INPUT);

  changeHead();
  idle();
  delay(500);

  //for(int x=0; x<11; x++){  belok(sp, KIRI);  } //balik kiri

  disT=millis;
  
  char g;
  while(!Serial3.available()){}
  while(Serial3.available()){ g=Serial3.read(); }
}

void loop(){
  din1.moveSpeed(leher, HEAD_NORMAL, sp-200);  //normal

  long wt=millis();
  Serial3.print(REQUEST_COM);
  while(!Serial3.available()){}
  while(Serial3.available()){ command=Serial3.read(); }//lcd.clear(); lcd.setCursor(0, 0); lcd.print(command);}

  if(command==MAJU){  jalan(sp); }
  else if(command==BELOK_KIRI){
    if(statStep==MIN) jalan(sp);
    int c=0;
    Serial3.print(REQUEST_SRFDEPAN);
    while(!Serial3.available()){}
    while(Serial3.available()){ command=Serial3.read(); }
    while(command==DEKAT){
      Serial3.print(REQUEST_SRFDEPAN);
      while(!Serial3.available()){}
      while(Serial3.available()){ command=Serial3.read(); }
      belok(sp, KIRI);
      c++;
      if(c>8) break;
    }
  }
  else if(command==BELOK_KIRI2){
      if(lastCommand==BELOK_KIRI2){ 
        if(statStep==MIN) jalan(sp);
        belok(sp, KIRI); 
        belok(sp, KIRI); 
      }
      belok(sp, KIRI);
      belok(sp, KIRI);
      jalan(sp);
      jalan(sp);
      jalan(sp);
      jalan(sp);
      if(statStep==MIN)  { jalan(sp);  }
      belok(sp, KIRI);
      belok(sp, KIRI);
      
      int c=0;
      char srfserong;
      char srfdepan;
      Serial3.print(REQUEST_SRFSERONG_KIRI);
      while(!Serial3.available()){}
      while(Serial3.available()){ srfserong=Serial3.read(); }
      Serial3.print(REQUEST_SRFDEPAN);
      while(!Serial3.available()){}
      while(Serial3.available()){ srfdepan=Serial3.read(); }
      while(srfserong==JAUH && srfdepan==JAUH){
        Serial3.print(REQUEST_SRFSERONG_KIRI);
        while(!Serial3.available()){}
        while(Serial3.available()){ srfserong=Serial3.read(); }
        Serial3.print(REQUEST_SRFDEPAN);
        while(!Serial3.available()){}
        while(Serial3.available()){ srfdepan=Serial3.read(); }
        jalan(sp);
        jalan(sp);
        jalan(sp);
        if(statStep==MIN)  { jalan(sp);  }
        belok(sp, KIRI);
        belok(sp, KIRI);
        c++;
        if(c>4) break;
      }
  }
  else if(command==BELOK_KANAN){
      if(lastCommand==BELOK_KANAN){ 
        if(statStep==PLUS)  jalan(sp);  
        belok(sp, KANAN); 
      }
      jalan(sp);
      jalan(sp);
      jalan(sp);
      jalan(sp);
      if(statStep==PLUS)  { jalan(sp);  }
      belok(sp, KANAN);
      belok(sp, KANAN);
      
      int c=0;
      char srfserong;
      char srfdepan;
      Serial3.print(REQUEST_SRFSERONG_KANAN);
      while(!Serial3.available()){}
      while(Serial3.available()){ srfserong=Serial3.read(); }
      Serial3.print(REQUEST_SRFDEPAN);
      while(!Serial3.available()){}
      while(Serial3.available()){ srfdepan=Serial3.read(); }
      while(srfserong==JAUH && srfdepan==JAUH){
        Serial3.print(REQUEST_SRFSERONG_KANAN);
        while(!Serial3.available()){}
        while(Serial3.available()){ srfserong=Serial3.read(); }
        Serial3.print(REQUEST_SRFDEPAN);
        while(!Serial3.available()){}
        while(Serial3.available()){ srfdepan=Serial3.read(); }
        jalan(sp);
        jalan(sp);
        jalan(sp);
        if(statStep==PLUS)  { jalan(sp);  }
        belok(sp, KANAN);
        belok(sp, KANAN);
        c++;
        if(c>4) break;
      }
  }
  else if(command==BELOK_KANAN2){
    if(statStep==PLUS)  jalan(sp);
    int c=0;
    Serial3.print(REQUEST_SRFDEPAN);
    while(!Serial3.available()){}
    while(Serial3.available()){ command=Serial3.read(); }
    while(command==DEKAT){
      Serial3.print(REQUEST_SRFDEPAN);
      while(!Serial3.available()){}
      while(Serial3.available()){ command=Serial3.read(); }
      belok(sp, KANAN);
      c++;
      if(c>8) break;
    }
  }
  else if(command==ADA_BONEKA){   adaBoneka();  }
  else if(command==SERONG_KIRI){  
        if(statStep==MIN)  { jalan(sp);  }
        belok(sp, KIRI);  
  }
  else if(command==SERONG_KANAN){ 
        if(statStep==PLUS)  { jalan(sp);  }
        belok(sp, KANAN); 
  }
  else if(command==IDLES){        idle();  }
  else if(command==TASANGKUIK){   tasangkuik();}
  else if(command==PADAMAN_API){  ambuih();   }
  else if(command==CHECK_API){
    checkApi();
    char in;
    Serial3.print('k');
    while(!Serial3.available()){}
    while(Serial3.available()){ in=Serial3.available(); }
  }
  else if(command==TRACK_API){
    trackApi();
  }
  
  lastCommand=command;
}

void jalan(int spd){
  if(statStep==PLUS){
    din2.moveSpeed(k13, 256+(jln[0][0][2]*AXPOS_PER_DEG), spd); din2.moveSpeed(k11, 512-(jln[0][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(jln[0][0][1]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k23, 768-(jln[0][1][2]*AXPOS_PER_DEG), spd); din2.moveSpeed(k21, 512+(jln[0][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(jln[0][1][1]*AXPOS_PER_DEG), spd); 
    din3.moveSpeed(k33, 256+(jln[0][2][2]*AXPOS_PER_DEG), spd); din3.moveSpeed(k31, 512-(jln[0][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(jln[0][2][1]*AXPOS_PER_DEG), spd); 
    din3.moveSpeed(k43, 768-(jln[0][3][2]*AXPOS_PER_DEG), spd); din3.moveSpeed(k41, 512+(jln[0][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(jln[0][3][1]*AXPOS_PER_DEG), spd); 
    delay(10);
    din2.moveSpeed(k13, 256+(jln[1][0][2]*AXPOS_PER_DEG), spd); din2.moveSpeed(k11, 512-(jln[1][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(jln[1][0][1]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k23, 768-(jln[1][1][2]*AXPOS_PER_DEG), spd); din2.moveSpeed(k21, 512+(jln[1][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(jln[1][1][1]*AXPOS_PER_DEG), spd); 
    din3.moveSpeed(k33, 256+(jln[1][2][2]*AXPOS_PER_DEG), spd); din3.moveSpeed(k31, 512-(jln[1][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(jln[1][2][1]*AXPOS_PER_DEG), spd); 
    din3.moveSpeed(k43, 768-(jln[1][3][2]*AXPOS_PER_DEG), spd); din3.moveSpeed(k41, 512+(jln[1][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(jln[1][3][1]*AXPOS_PER_DEG), spd); 
    delay(100);
    
    statStep = MIN;
  }
  else{
    din2.moveSpeed(k13, 256+(jln[2][0][2]*AXPOS_PER_DEG), spd); din2.moveSpeed(k11, 512-(jln[2][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(jln[2][0][1]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k23, 768-(jln[2][1][2]*AXPOS_PER_DEG), spd); din2.moveSpeed(k21, 512+(jln[2][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(jln[2][1][1]*AXPOS_PER_DEG), spd); 
    din3.moveSpeed(k33, 256+(jln[2][2][2]*AXPOS_PER_DEG), spd); din3.moveSpeed(k31, 512-(jln[2][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(jln[2][2][1]*AXPOS_PER_DEG), spd); 
    din3.moveSpeed(k43, 768-(jln[2][3][2]*AXPOS_PER_DEG), spd); din3.moveSpeed(k41, 512+(jln[2][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(jln[2][3][1]*AXPOS_PER_DEG), spd); 
    delay(10);
    din2.moveSpeed(k13, 256+(jln[3][0][2]*AXPOS_PER_DEG), spd); din2.moveSpeed(k11, 512-(jln[3][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(jln[3][0][1]*AXPOS_PER_DEG), spd); 
    din2.moveSpeed(k23, 768-(jln[3][1][2]*AXPOS_PER_DEG), spd); din2.moveSpeed(k21, 512+(jln[3][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(jln[3][1][1]*AXPOS_PER_DEG), spd); 
    din3.moveSpeed(k33, 256+(jln[3][2][2]*AXPOS_PER_DEG), spd); din3.moveSpeed(k31, 512-(jln[3][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(jln[3][2][1]*AXPOS_PER_DEG), spd); 
    din3.moveSpeed(k43, 768-(jln[3][3][2]*AXPOS_PER_DEG), spd); din3.moveSpeed(k41, 512+(jln[3][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(jln[3][3][1]*AXPOS_PER_DEG), spd); 
    delay(100);
    
    statStep = PLUS;
 }
}

void belok(int spd, int dir){
  //belok kiri
  if(dir==KIRI){
    for(int x=0; x<4; x++){
      din2.moveSpeed(k11, 512-(bKiri[x][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(bKiri[x][0][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k13, 256+(bKiri[x][0][2]*AXPOS_PER_DEG), spd);
      din2.moveSpeed(k21, 512+(bKiri[x][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(bKiri[x][1][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k23, 768-(bKiri[x][1][2]*AXPOS_PER_DEG), spd);
      din3.moveSpeed(k31, 512-(bKiri[x][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(bKiri[x][2][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k33, 256+(bKiri[x][2][2]*AXPOS_PER_DEG), spd);
      din3.moveSpeed(k41, 512+(bKiri[x][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(bKiri[x][3][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k43, 768-(bKiri[x][3][2]*AXPOS_PER_DEG), spd); 
      delay(50);
    }
  }
  else{
    for(int x=0; x<4; x++){
      din2.moveSpeed(k11, 512-(bKanan[x][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(bKanan[x][0][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k13, 256+(bKanan[x][0][2]*AXPOS_PER_DEG), spd);
      din2.moveSpeed(k21, 512+(bKanan[x][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(bKanan[x][1][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k23, 768-(bKanan[x][1][2]*AXPOS_PER_DEG), spd);
      din3.moveSpeed(k31, 512-(bKanan[x][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(bKanan[x][2][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k33, 256+(bKanan[x][2][2]*AXPOS_PER_DEG), spd);
      din3.moveSpeed(k41, 512+(bKanan[x][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(bKanan[x][3][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k43, 768-(bKanan[x][3][2]*AXPOS_PER_DEG), spd); 
      delay(50);
    }
  }
}

void mundur(int spd){
  if(statStep==PLUS){
    din2.moveSpeed(k11, 512-(mndr[0][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(mndr[0][0][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k13, 256+(mndr[0][0][2]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k21, 512+(mndr[0][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(mndr[0][1][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k23, 768-(mndr[0][1][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k31, 512-(mndr[0][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(mndr[0][2][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k33, 256+(mndr[0][2][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k41, 512+(mndr[0][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(mndr[0][3][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k43, 768-(mndr[0][3][2]*AXPOS_PER_DEG), spd); 
    delay(100);
    din2.moveSpeed(k11, 512-(mndr[1][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(mndr[1][0][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k13, 256+(mndr[1][0][2]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k21, 512+(mndr[1][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(mndr[1][1][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k23, 768-(mndr[1][1][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k31, 512-(mndr[1][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(mndr[1][2][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k33, 256+(mndr[1][2][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k41, 512+(mndr[1][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(mndr[1][3][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k43, 768-(mndr[1][3][2]*AXPOS_PER_DEG), spd); 
    delay(100);
    
    statStep = MIN;
  }
  else{
    din2.moveSpeed(k11, 512-(mndr[2][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(mndr[2][0][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k13, 256+(mndr[2][0][2]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k21, 512+(mndr[2][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(mndr[2][1][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k23, 768-(mndr[2][1][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k31, 512-(mndr[2][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(mndr[2][2][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k33, 256+(mndr[2][2][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k41, 512+(mndr[2][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(mndr[2][3][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k43, 768-(mndr[2][3][2]*AXPOS_PER_DEG), spd); 
    delay(100);
    din2.moveSpeed(k11, 512-(mndr[3][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(mndr[3][0][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k13, 256+(mndr[3][0][2]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k21, 512+(mndr[3][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(mndr[3][1][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k23, 768-(mndr[3][1][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k31, 512-(mndr[3][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(mndr[3][2][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k33, 256+(mndr[3][2][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k41, 512+(mndr[3][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(mndr[3][3][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k43, 768-(mndr[3][3][2]*AXPOS_PER_DEG), spd); 
    delay(100);
    
    statStep = PLUS;
 }
}

void idle(){
  int spd=100;
  if(statStep==MIN){
    din2.moveSpeed(k11, 512-(jln[1][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(jln[1][0][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k13, 256+(jln[1][0][2]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k21, 512+(jln[1][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(jln[1][1][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k23, 768-(jln[1][1][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k31, 512-(jln[1][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(jln[1][2][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k33, 256+(jln[1][2][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k41, 512+(jln[1][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(jln[1][3][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k43, 768-(jln[1][3][2]*AXPOS_PER_DEG), spd); 
    delay(100);
  }
  else{
    din2.moveSpeed(k11, 512-(jln[3][0][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k12, 512-(jln[3][0][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k13, 256+(jln[3][0][2]*AXPOS_PER_DEG), spd);
    din2.moveSpeed(k21, 512+(jln[3][1][0]*AXPOS_PER_DEG), spd); din2.moveSpeed(k22, 512+(jln[3][1][1]*AXPOS_PER_DEG), spd); din2.moveSpeed(k23, 768-(jln[3][1][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k31, 512-(jln[3][2][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k32, 512-(jln[3][2][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k33, 256+(jln[3][2][2]*AXPOS_PER_DEG), spd);
    din3.moveSpeed(k41, 512+(jln[3][3][0]*AXPOS_PER_DEG), spd); din3.moveSpeed(k42, 512+(jln[3][3][1]*AXPOS_PER_DEG), spd); din3.moveSpeed(k43, 768-(jln[3][3][2]*AXPOS_PER_DEG), spd); 
    delay(100);
  }
}

void jalanSerong(int spd, int dir){
}

void adaBoneka(){
  mundur(sp);
  mundur(sp);
  mundur(sp);
  mundur(sp);
  for(int x=0; x<11; x++){ belok(sp, KIRI); }
}

void adaBoneka2(){
}

void tasangkuik(){
}

void tasangkuik2(){
}

void ambuih(){
}

void setLeherPos(const float &deg, const int &spd){
  //leherDeg = deg;
//  din3.moveSpeed(leher, 768+(leherDeg*AXPOS_PER_DEG), spd);
}

void updatePos(const int &spd, int d){ 
//    din2.moveSpeed(k11, 768-(joinDeg[kaki1][0]*AXPOS_PER_DEG), spd);
//    din2.moveSpeed(k12, 768-(joinDeg[kaki1][1]*AXPOS_PER_DEG), spd);
//    din2.moveSpeed(k13, 256+(joinDeg[kaki1][2]*AXPOS_PER_DEG), spd);
//   
//    din2.moveSpeed(k21, 768-(joinDeg[kaki2][0]*AXPOS_PER_DEG), spd);
//    din2.moveSpeed(k22, 256+(joinDeg[kaki2][1]*AXPOS_PER_DEG), spd);
//    din2.moveSpeed(k23, 768-(joinDeg[kaki2][2]*AXPOS_PER_DEG), spd);
//    
//    din3.moveSpeed(k31, 256+(joinDeg[kaki3][0]*AXPOS_PER_DEG), spd);
//    din3.moveSpeed(k32, 768-(joinDeg[kaki3][1]*AXPOS_PER_DEG), spd);
//    din3.moveSpeed(k33, 256+(joinDeg[kaki3][2]*AXPOS_PER_DEG), spd);
//    
//    din3.moveSpeed(k41, 768-(joinDeg[kaki4][0]*AXPOS_PER_DEG), spd);
//    din3.moveSpeed(k42, 256+(joinDeg[kaki4][1]*AXPOS_PER_DEG), spd);
//    din3.moveSpeed(k43, 768-(joinDeg[kaki4][2]*AXPOS_PER_DEG), spd);

    delay(d);
}

void updatePos(const int &spd){
//  int vmax = 0;
//  int vmin = 1100;
//
//  for(int c=0; c<4; c++){
//    for(int t=0; t<3; t++){
//      if(joinDegVal[c][t]>vmax) vmax=joinDegVal[c][t];
//      if(joinDegVal[c][t]<vmin) vmin=joinDegVal[c][t];
//    }
//  }
//
//  int stepC = 2;
//  for(int c=0; c<stepC; c++){
//    din2.moveSpeed(k11, lastJoinDegVal[kaki1][0]+((joinDegVal[kaki1][0]-lastJoinDegVal[kaki1][0])*c*(100/stepC)/100), spd);
//    din2.moveSpeed(k12, lastJoinDegVal[kaki1][1]+((joinDegVal[kaki1][1]-lastJoinDegVal[kaki1][1])*c*(100/stepC)/100), spd);
//    din2.moveSpeed(k13, lastJoinDegVal[kaki1][2]+((joinDegVal[kaki1][2]-lastJoinDegVal[kaki1][2])*c*(100/stepC)/100), spd);
//    
//    din2.moveSpeed(k21, lastJoinDegVal[kaki2][0]+((joinDegVal[kaki2][0]-lastJoinDegVal[kaki2][0])*c*(100/stepC)/100), spd);
//    din2.moveSpeed(k22, lastJoinDegVal[kaki2][1]+((joinDegVal[kaki2][1]-lastJoinDegVal[kaki2][1])*c*(100/stepC)/100), spd);
//    din2.moveSpeed(k23, lastJoinDegVal[kaki2][2]+((joinDegVal[kaki2][2]-lastJoinDegVal[kaki2][2])*c*(100/stepC)/100), spd);
//    
//    din3.moveSpeed(k31, lastJoinDegVal[kaki3][0]+((joinDegVal[kaki3][0]-lastJoinDegVal[kaki3][0])*c*(100/stepC)/100), spd);
//    din3.moveSpeed(k32, lastJoinDegVal[kaki3][1]+((joinDegVal[kaki3][1]-lastJoinDegVal[kaki3][1])*c*(100/stepC)/100), spd);
//    din3.moveSpeed(k33, lastJoinDegVal[kaki3][2]+((joinDegVal[kaki3][2]-lastJoinDegVal[kaki3][2])*c*(100/stepC)/100), spd);
//    
//    din3.moveSpeed(k41, lastJoinDegVal[kaki4][0]+((joinDegVal[kaki4][0]-lastJoinDegVal[kaki4][0])*c*(100/stepC)/100), spd);
//    din3.moveSpeed(k42, lastJoinDegVal[kaki4][1]+((joinDegVal[kaki4][1]-lastJoinDegVal[kaki4][1])*c*(100/stepC)/100), spd);
//    din3.moveSpeed(k43, lastJoinDegVal[kaki4][2]+((joinDegVal[kaki4][2]-lastJoinDegVal[kaki4][2])*c*(100/stepC)/100), spd);
//  }
//  din2.moveSpeed(k11, joinDegVal[kaki1][0], spd);
//  din2.moveSpeed(k12, joinDegVal[kaki1][1], spd);
//  din2.moveSpeed(k13, joinDegVal[kaki1][2], spd);
//  
//  din2.moveSpeed(k21, joinDegVal[kaki2][0], spd);
//  din2.moveSpeed(k22, joinDegVal[kaki2][1], spd);
//  din2.moveSpeed(k23, joinDegVal[kaki2][2], spd);
//  
//  din3.moveSpeed(k31, joinDegVal[kaki3][0], spd);
//  din3.moveSpeed(k32, joinDegVal[kaki3][1], spd);
//  din3.moveSpeed(k33, joinDegVal[kaki3][2], spd);
//  
//  din3.moveSpeed(k41, joinDegVal[kaki4][0], spd);
//  din3.moveSpeed(k42, joinDegVal[kaki4][1], spd);
//  din3.moveSpeed(k43, joinDegVal[kaki4][2], spd);
//    
//  for(int c=0; c<4; c++){
//    for(int t=0; t<3; t++){
//      lastJoinDegVal[c][t]=joinDegVal[c][t];
//    }
//  }
}

void changeHead(){
  if(head==FR)     { headPos=HEAD_NORMAL;}
  else if(head==RI){ headPos=HEAD_RIGHT; }
  else if(head==LE){ headPos=HEAD_LEFT;  }
  else{              headPos=HEAD_NORMAL;}
  
  din1.moveSpeed(leher, headPos, sp-200);  //normal
}

void checkApi(){
    din1.moveSpeed(leher, HEAD_RIGHT, 50);
    delay(250);
    din1.moveSpeed(leher, HEAD_NORMAL, 50);
    delay(250);
    din1.moveSpeed(leher, HEAD_LEFT, 50);
    delay(250);
    din1.moveSpeed(leher, HEAD_NORMAL, 50);
    delay(500);
}

void trackApi(){
  int qc=0;
  int lc=0;
  char flame;
  int hpi=0;
  int hp = HEAD_NORMAL;
  int c=0;

  Serial3.print(REQUEST_FLAME);
  while(!Serial3.available()){}
  while(Serial3.available()){ flame=Serial3.read(); }
  if(flame=='>'){ hpi=-20;  }
  else          { hpi=20;   }
  
  while(flame!='!'){
    din1.moveSpeed(leher, hp, 50);
    hp+=hpi;
    
    Serial3.print(REQUEST_FLAME);
    while(!Serial3.available()){}
    while(Serial3.available()){ flame=Serial3.read(); }
    if(flame=='>')      { hpi=-20;  }
    else if(flame=='<') { hpi=20;   }
    else{
      qc++;
      if(qc>20 && lc<10){
        if(hp>HEAD_NORMAL){
          if(statStep==MIN) jalan(sp);
          for(int x=0; x<((hp-HEAD_NORMAL)/61); x++){ belok(sp, KIRI);  }
          din1.moveSpeed(leher, HEAD_NORMAL, 50);
          hp=HEAD_NORMAL;
          jalan(sp); 
        }
        else{
          if(statStep==PLUS) jalan(sp);
          for(int x=0; x<((HEAD_NORMAL-hp)/58); x++){ belok(sp, KANAN);  }
          din1.moveSpeed(leher, HEAD_NORMAL, 50);
          hp=HEAD_NORMAL;
          jalan(sp);
        }
        lc++; 
        qc=0;
      }
      delay(500);
    }
    
    if(hp>HEAD_LEFT){ 
      hpi=-20;
      c++;
      if(c>5) break;
    }
    else if(hp<HEAD_RIGHT){ 
      hpi=20;
      c++;
      if(c>5) break;
    }
    delay(100);
  }

  if(flame!='!'){
    mundur(sp);
    mundur(sp);
    for(int x=0; x<5; x++){ belok(sp, KIRI);  }
    for(int x=0; x<6; x++){ jalan(sp);        }
  }
  else{
    Serial3.print('z');
    while(!Serial3.available()){}
    while(Serial3.available()){ flame=Serial3.read(); }
    if(flame=='k')  return;
    din1.moveSpeed(leher, hp+30, 50);
    delay(250);
    Serial3.print('z');
    while(!Serial3.available()){}
    while(Serial3.available()){ flame=Serial3.read(); }
    if(flame=='k')  return;
    din1.moveSpeed(leher, hp+20, 50);
    delay(250);
    Serial3.print('z');
    while(!Serial3.available()){}
    while(Serial3.available()){ flame=Serial3.read(); }
    if(flame=='k')  return;
    din1.moveSpeed(leher, hp-100, 50);
    delay(250);
    Serial3.print('z');
    while(!Serial3.available()){}
    while(Serial3.available()){ flame=Serial3.read(); }
  }
}

