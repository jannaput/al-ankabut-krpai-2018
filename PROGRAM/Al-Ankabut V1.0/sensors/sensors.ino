#define ON_SRF            11
#define ON_SRF2           12
#define ON_SHARP          13
#define ON_GARIS_UV_SOUND 14
#define ON_FLAME1         15
#define ON_FLAME2         16
#define ON_COMMAND        17

#define ON_SCANNING       21
#define ON_TEMBAK         22
#define ON_NAVIGASI       23
#define ON_TRACKING_API       23

#define KANAN       125
#define KIRI        126

#define KANAN_KANAN1  1
#define KANAN_KANAN2  0
#define KANAN_SERONG  2
#define KANAN_DEPAN   3
#define KIRI_KIRI1    7
#define KIRI_KIRI2    5
#define KIRI_SERONG   6
#define KIRI_DEPAN    3

#include <LiquidCrystal.h>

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

LiquidCrystal lcd(8, 9, 10, 11, 12, 13);
const byte menuButPin = 42;
const byte tembakWaterPin = 7;
const byte garis1Pin = A14;
const byte garis2Pin = A15;
const byte uvtPin = A5;
const byte echoPin[] = { 22, 26, 30, 34, 23, 27, 31, 35 };
const byte triggerPin[] = { 24, 28, 32, 36, 25, 29, 33, 37 };
const byte flamePin[10] = {A0, A1, A2, A3, A4, A8, A9, A10, A11, A12};
const byte ledApiPin = 38;
const byte soundPin = A13;
const byte ledSoundPin = 44;
const byte alertPin = 46;


int sensorGaris[2] = {0};
int uvtron = 0;
float srfv[8] = {0};
float srfvO[8] = {0};
int sharp[2] = {0};
int sound = 0;
int flame[10] = {0};

int disState = ON_SRF;
int ledState = 0;
int alertState = 0;
int robotState = ON_NAVIGASI;

char command = IDLES;
char lastCommand = command;
char commmandReq;
char lastCommandReq;

int navC = 0;
int statNav = 0;
bool adaApi = false;
bool lahPadamApi = false;
boolean reported = true;
char garis = TIDAK_ADA_GARIS;
char request;

int tracking = KANAN;
int lhLamoIduik = 0;

long disTime;
long ledTime;
long robotTime;
long iduikTime;

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);
  lcd.begin(16, 2);

  initSrf();

  pinMode(menuButPin, INPUT);
  pinMode(ledApiPin, OUTPUT);
  pinMode(tembakWaterPin, OUTPUT);
  pinMode(soundPin, INPUT);
  pinMode(alertPin, OUTPUT);
  pinMode(ledSoundPin, HIGH);
  digitalWrite(ledSoundPin, LOW);
  digitalWrite(alertPin, LOW);
  digitalWrite(ledApiPin, LOW);
  digitalWrite(tembakWaterPin, LOW);

  delay(250);
  
  sensor();
  disTime=millis();
  ledTime=millis();

  int hc=0;
  long hTime=millis();
  long dt=millis();
  long tt=millis();
  sound=analogRead(soundPin);
  while(hc<4){
    sound=analogRead(soundPin);
    if(sound>35){
      hc++;
      hTime=millis();
      digitalWrite(ledSoundPin, HIGH);
    }
    if(millis()-hTime>200){
      hc=0;
      digitalWrite(ledSoundPin, LOW);
    }

    if(millis()-dt>300){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(sound);
      lcd.setCursor(0, 1);
      lcd.print(hc);
      dt=millis();
    }
    delay(50);

    if(millis()-tt>35000){  break;  }
  }
  Serial1.print('g');
  
  digitalWrite(ledSoundPin, LOW);
  iduikTime=millis();
}

void loop() {
  sensor();
  if(tracking==KANAN){ trackingKanan(); }
  else               { trackingKiri();  }

  
  if(millis()-disTime>250);{
    tampilanLCD();
    disTime=millis();
  }
  
  if(Serial1.available()){
    char in;
    while(Serial1.available()){ in = Serial1.read();  request=in;}
    if(in==REQUEST_COM){
      if((flame[0]>400 || flame[1]>400 || flame[2]>400 || flame[3]>400 || 
          flame[4]>400 || flame[5]<700 || flame[6]<700 || flame[7]<700 || flame[8]<700 || 
          flame[9]<700) && alertState==4){
          Serial1.print(TRACK_API);
      } 
      else{ Serial1.print(command); }
      //Serial1.print(command);
    }
    else if(in==REQUEST_SRFDEPAN){
        if(srfv[KANAN_DEPAN]<14.0f){  Serial1.print(DEKAT); }
        else                       {  Serial1.print(JAUH);  }
    }
    else if(in==REQUEST_SRFSERONG_KANAN){
        if(srfv[KANAN_SERONG]<19.0f){  Serial1.print(DEKAT); }
        else                       {  Serial1.print(JAUH);  }
    }
    else if(in==REQUEST_SRFSERONG_KIRI){
        if(srfv[KIRI_SERONG]<19.0f){  Serial1.print(DEKAT); }
        else                       {  Serial1.print(JAUH);  }
    }
    else if(in==REQUEST_SRFSAMPING_KANAN){
        if(srfv[KANAN_KANAN2]<15.0f){  Serial1.print(DEKAT); }
        else                       {  Serial1.print(JAUH);  }
    }
    else if(in==REQUEST_SRFSAMPING_KIRI){
        if(srfv[KIRI_KIRI2]<15.0f){  Serial1.print(DEKAT); }
        else                       {  Serial1.print(JAUH);  }
    }
    else if(in==REQUEST_UV){
      if(uvtron<20){ Serial1.print('!'); }
      else      { Serial1.print('?'); }
    }
    else if(in==REQUEST_FLAME){
      if(flame[6]<500 && flame[7]<500){ 
          //tembak water
          Serial1.print('!');  
          alertState = 3;
      }
      else if(flame[0]>400 || flame[1]>400 || flame[2]>400  || flame[3]>400  
                      || flame[4]>400 || flame[5]<700){ 
        Serial1.print('>'); 
      }
      else if( flame[8]<700 || flame[9]<700){
        Serial1.print('<');
      }
      else{
        Serial1.print('?');
      }
    }
    else if(in==REQUEST_PASS){
    }
    else if(in==REQUEST_GARIS){
    }
    else if(in=='k'){
    }
    else if(in=='z'){
      tembak();  
      for(int x=0; x<5; x++){ uvtron=analogRead(uvtPin);  }
      if(uvtron<20){  Serial1.print('n'); }
      else         {  Serial1.print('k'); alertState=0; }
    }
  }

  LED();
  
  setDataLamo();
  lastCommand=command;

  if(millis()-iduikTime>20000)  lhLamoIduik=1;
}

void trackingKanan(){
  if(srfv[KANAN_SERONG]>16.0f){
    if(srfv[KANAN_DEPAN]<13.5f){
      if(lastCommand==BELOK_KANAN){
        command=BELOK_KIRI;
        if(statNav==BELOK_KIRI){ navC++;  }
        else{                    navC=0; statNav = BELOK_KIRI;  }
      }
      else{
        command = BELOK_KANAN;
        if(statNav==BELOK_KANAN){ navC++;  }
        else{                    navC=0; statNav = BELOK_KANAN;  }
      }
    }
    else if((srfv[KANAN_SERONG]-srfvO[KANAN_SERONG]>25.0f) || (srfv[KANAN_SERONG]-srfvO[KANAN_SERONG]<10.0f)){
      command = BELOK_KANAN;
      if(statNav==BELOK_KANAN){ navC++;  }
      else{                    navC=0; statNav = BELOK_KANAN;  }
    }
    else if(srfv[KANAN_SERONG]-srfvO[KANAN_SERONG]>=10.0f){
      command = SERONG_KANAN;
      if(statNav==SERONG_KANAN){ navC++;  }
      else{                    navC=0; statNav = SERONG_KANAN;  }
    }
  }
  else{// if(srfv[KANAN_SERONG]<=13.0f){
    if(srfv[KANAN_DEPAN]<13.5f){
      command = BELOK_KIRI; 
      if(statNav==BELOK_KIRI){ navC++;  }
      else{                    navC=0; statNav = BELOK_KIRI;  }
    }
    else if(srfv[KANAN_SERONG]<srfv[KANAN_KANAN2]){
      command = SERONG_KIRI;
      if(statNav==SERONG_KIRI){ navC++;  }
      else{                    navC=0; statNav = SERONG_KIRI;  }
    }
    else{
      if(sharp[0]<13 || sharp[1]<13){
        command=ADA_BONEKA;
        navC=0;
      }
      else{
        command = MAJU;
        navC=0;
      }
    }
  }
}

/*
void trackingKananO(){
  //-----------------------------------------normal---------------------------------------
  if(srfv[0]>4.0f && srfv[0]<13.0f){
    //----------------------------------------------mentok-----------------------------
    if(srfv[2]<13.0f){ 
      command = BELOK_KIRI; 
      if(statNav==BELOK_KIRI){ navC++;  }
      else{                    navC=0; statNav = BELOK_KIRI;  }
    }
    //----------------------------------------------indak mentok---------------------------------
    else{
      //----------------------------------------------------boneka----------------------------------
      if(((sharp[0]>0 && sharp[0]<25) && (sharp[1]>0 && sharp[1]<25)) || ((sharp[2]>0 && sharp[2]<25) && (sharp[2]>0 && sharp[2]<25)) || ((sharp[1]>0 && sharp[1]<25) && (sharp[2]>0 && sharp[2]<25))){
        command = ADA_BONEKA; 
        if(statNav==BELOK_KIRI){  navC++; }
        else{                     navC=0; statNav = BELOK_KIRI; }
      }
      //-------------------------------------------dak ado boneka------------------------
      else{ 
        command = MAJU; 
        if(statNav==MAJU){  navC++; }
        else{               navC=0; statNav = MAJU; }
      }
    }
  }
  //--------------------------------dakek dindiang-------------------------------------
  else if(srfv[0]<=5.0f){
    //-------------------------------------mentok--------------------------------------
    if(srfv[2]<13.0f){ 
      command = BELOK_KIRI; 
      if(statNav==BELOK_KIRI){  navC++; }
      else{                     navC=0; statNav = BELOK_KIRI; }
    }
    //-------------------------------------indak mentok------------------------------
    else{
      //--------------------------------------------boneka-------------------------
      if(((sharp[0]>0 && sharp[0]<25) && (sharp[1]>0 && sharp[1]<25)) || ((sharp[0]>0 && sharp[0]<25) && (sharp[2]>0 && sharp[2]<25)) || ((sharp[1]>0 && sharp[1]<25) && (sharp[2]>0 && sharp[2]<25))){
        command = ADA_BONEKA; 
        if(statNav==BELOK_KIRI){ navC++; }
        else{                   navC=0; statNav = BELOK_KIRI; }
      }
      //-------------------------------------------dak ado boneka----------------------
      else{ command = SERONG_KIRI; }
    } 
  }
  //------------------------------jauah kanan--------------------------------------
  else if(srfv[0]>=13.0f){
    //---------------------------------tangguang kanan------------------------------
    if(srfv[0]<21.0f && srfv[3]<10.0f){
      //-------------------------------------mentok---------------------------------
      if(srfv[2]<13.0f){ 
        command = BELOK_KIRI; 
        if(statNav==BELOK_KIRI){  navC++; }
        else{                     navC=0; statNav = BELOK_KIRI; }
      }
      //------------------------------------indak mentok------------------------------
      else{
        //----------------------------------------boneka-----------------------------
        if(((sharp[0]>0 && sharp[0]<25) && (sharp[1]>0 && sharp[1]<25)) || ((sharp[0]>0 && sharp[0]<25) && (sharp[2]>0 && sharp[2]<25)) || ((sharp[1]>0 && sharp[1]<25) && (sharp[2]>0 && sharp[2]<25))){
          command = ADA_BONEKA_2; 
          if(statNav==BELOK_KIRI){  navC++; }
          else{                     navC=0; statNav = BELOK_KIRI; }
        }
        //---------------------------------------dak ado boneka--------------------
        else{ command = SERONG_KANAN; }
      }
    }
    //-------------------------------jauah kanan-------------------------
    else{
      //-----------------------------------mentok------------------------------------
      if(srfv[2]<13.0f){
        if(statNav==BELOK_KANAN){ 
          command = BELOK_KIRI; 
          if(statNav==BELOK_KIRI){  navC++; }
          else{                     navC=0; statNav = BELOK_KIRI;  }
        }
        else{ 
          command = BELOK_KANAN; 
          if(statNav==BELOK_KANAN){ navC++; }
          else{                     navC=0; statNav = BELOK_KANAN;  }
        }
      }
      //------------------------------------indak mentok-------------------------
      else{
        //------------------------------------------taserong-----------------------
        if(srfv[1]<10.0f){ command = BELOK_KIRI;  }
        //------------------------------------------ndak taserong------------------
        else{ 
          command = BELOK_KANAN;  
          if(statNav==BELOK_KANAN){ navC++; }
          else{                     navC=0; statNav=BELOK_KANAN;  }
        }
      }
    }
  }
  
  if(navC>7 && statNav!=MAJU){
    if(statNav==BELOK_KANAN){ command = TASANGKUIK; }
    else{                     command = TASANGKUIK_2; }
      
    navC=0;
  }
}
*/

void trackingKiri(){
  if(srfv[KIRI_KIRI1]>13.0f){
    if(srfv[KIRI_DEPAN]<13.5f){
        if(lastCommand==BELOK_KIRI2){
          command=BELOK_KANAN2;
          if(statNav==BELOK_KANAN2){ navC++;  }
          else{                    navC=0; statNav = BELOK_KANAN2;  }
        }
        else{
          command = BELOK_KIRI2;
          if(statNav==BELOK_KIRI2){ navC++;  }
          else{                    navC=0; statNav = BELOK_KIRI2;  }
        }
    }
    else if((srfv[KIRI_KIRI1]-srfvO[KIRI_KIRI1]>25.0f) || (srfv[KIRI_KIRI1]-srfvO[KIRI_KIRI1]<10.0f)){
      command = BELOK_KIRI2;
      if(statNav==BELOK_KIRI2){ navC++;  }
      else{                    navC=0; statNav = BELOK_KIRI2;  }
    }
    else if(srfv[KIRI_KIRI1]-srfvO[KIRI_KIRI1]>=10.0f){
      command = SERONG_KIRI;
      if(statNav==SERONG_KIRI){ navC++;  }
      else{                    navC=0; statNav = SERONG_KIRI;  }
    }
  }
  else{
    if(srfv[KIRI_DEPAN]<13.5f){
      command = BELOK_KANAN2; 
      if(statNav==BELOK_KANAN2){ navC++;  }
      else{                    navC=0; statNav = BELOK_KANAN2;  }
    }
    else if(srfv[KIRI_SERONG]<srfv[KIRI_KIRI2]){
      command = SERONG_KANAN;
      if(statNav==SERONG_KANAN){ navC++;  }
      else{                    navC=0; statNav = SERONG_KANAN;  }
    }
    else{
      if(sharp[0]<13 || sharp[1]<13){
        command=ADA_BONEKA;
        navC=0;
      }
      else{
        command = MAJU;
        navC=0;
      }
    }
  }
}

void sensor(){
  //----------------------srf----------------------------------
  for(int x=0; x<8; x++){
    if(x==4){ srfv[x] = 50.0f; }
    else {srfv[x] = srf(triggerPin[x], echoPin[x]);}
  }

  //----------------------sharp-----------------------------
  sharp[0] = s1.distance();
  sharp[1] = s2.distance();
  if(sharp[0]<0)  sharp[0]=50;
  if(sharp[1]<0)  sharp[1]=50;

  //------------------------sensor garis---------------------------
  sensorGaris[0] = analogRead(garis1Pin);
  sensorGaris[1] = analogRead(garis2Pin);
  if(garis==TIDAK_ADA_GARIS){
    if(sensorGaris[1]>500){
      if(sensorGaris[0]<500){ garis=JURING; }
      else{                   garis=GARIS;  }
    }
  }

  //------------------------uvtron---------------------------------
  uvtron = analogRead(uvtPin);
  if(uvtron<20){
    alertState=4;
  }

  //-------------------------flame array-------------------------
  for(int x=0; x<10; x++){  flame[x] = analogRead(flamePin[x]); }

  //----------------------------sound sensor--------------------
  sound = analogRead(soundPin);
}

float srf(byte trig, byte ech){
  float val;
  
  digitalWrite(trig, LOW);                   // Set the trigger pin to low for 2uS
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);                  // Send a 10uS high to trigger ranging
  delayMicroseconds(10);
  digitalWrite(trig, LOW);                   // Send pin low again
  int distance = pulseIn(ech, HIGH);        // Read in times pulse
  val= distance/45.0f;                        // Calculate distance from time of pulse
  if(val<0.0f)  val=100.0f;
  return val;
}

void tampilanLCD(){
  //------------------------tombol menu----------------------------
  if(digitalRead(menuButPin)){
    while(digitalRead(menuButPin)){}
    disState++;
    if(disState>ON_COMMAND) disState=ON_SRF;
  }

  //----------------------tampilan lcd--------------------
  lcd.clear();
  if(disState==ON_SRF){
    lcd.setCursor(0, 0);
    lcd.print(srfv[0]);
    lcd.setCursor(8, 0);
    lcd.print(srfv[1]);
    lcd.setCursor(0, 1);
    lcd.print(srfv[2]);
    lcd.setCursor(8, 1);
    lcd.print(srfv[3]);
  }
  else if(disState==ON_SRF2){
    lcd.setCursor(0, 0);
    lcd.print(srfv[5]);
    lcd.setCursor(8, 0);
    lcd.print(srfv[7]);
    lcd.setCursor(0, 1);
    lcd.print(srfv[6]);
    lcd.setCursor(8, 1);
    lcd.print(srfv[3]);
  }
  else if(disState==ON_SHARP){
    lcd.setCursor(0, 0);
    lcd.print(sharp[0]);
    lcd.setCursor(8, 0);
    lcd.print(sharp[1]);
    lcd.setCursor(10, 1);
    lcd.print("SHARP");
  }
  else if(disState==ON_GARIS_UV_SOUND){
    lcd.setCursor(0, 0);
    lcd.print(sensorGaris[0]);
    lcd.setCursor(8, 0);
    lcd.print(sensorGaris[1]);
    lcd.setCursor(0, 1);
    lcd.print(uvtron);
    lcd.setCursor(5, 1);
    lcd.print(sound);
    lcd.setCursor(10, 1);
    lcd.print("G-UV-S");
  }
  else if(disState==ON_FLAME1){
    lcd.setCursor(0, 0);
    lcd.print(flame[0]);
    lcd.setCursor(5, 0);
    lcd.print(flame[1]);
    lcd.setCursor(10, 0);
    lcd.print(flame[2]);
    lcd.setCursor(0, 1);
    lcd.print(flame[3]);
    lcd.setCursor(5, 1);
    lcd.print(flame[4]);
    lcd.setCursor(10, 1);
    lcd.print("FLAME1");
  }
  else if(disState==ON_FLAME2){
    lcd.setCursor(0, 0);
    lcd.print(flame[5]);
    lcd.setCursor(5, 0);
    lcd.print(flame[6]);
    lcd.setCursor(10, 0);
    lcd.print(flame[7]);
    lcd.setCursor(0, 1);
    lcd.print(flame[8]);
    lcd.setCursor(5, 1);
    lcd.print(flame[9]);
    lcd.setCursor(10, 1);
    lcd.print("FLAME2");
  }
  else if(disState==ON_COMMAND){
    lcd.setCursor(0, 0);
    lcd.print(command);
    lcd.setCursor(5, 0);
    lcd.print(garis);
    lcd.setCursor(10, 0);
    lcd.print(request);
    lcd.setCursor(8, 1);
    lcd.print("command");
  }
}

void setDataLamo(){
  for(int x=0; x<8; x++){
    srfvO[x] = srfv[x];
  }
}

void initSrf(){ 
  for(int x=0; x<8; x++){
    pinMode(triggerPin[x], OUTPUT);
    pinMode(echoPin[x], INPUT);
  }
}

void LED(){
  if(alertState==1){
    if(millis()-ledTime>750){
      if(ledState==0){  digitalWrite(ledApiPin, HIGH); ledState=1; }
      else{             digitalWrite(ledApiPin, LOW);  ledState=0; }

      ledTime=millis();
    }
  }
  else if(alertState==2){
    if(millis()-ledTime>500){
      if(ledState==0){  digitalWrite(ledApiPin, HIGH); ledState=1; }
      else{             digitalWrite(ledApiPin, LOW);  ledState=0; }

      ledTime=millis();
    }
  }
  else if(alertState==3){
    if(millis()-ledTime>200){
      if(ledState==0){  digitalWrite(ledApiPin, HIGH); ledState=1; }
      else{             digitalWrite(ledApiPin, LOW);  ledState=0; }

      ledTime=millis();
    }
  }
  else if(alertState==4){   digitalWrite(ledApiPin, HIGH);    }
  else{ digitalWrite(ledApiPin, LOW);  }
}

void tembak(){
  digitalWrite(tembakWaterPin, HIGH);
  delay(250);
  digitalWrite(tembakWaterPin, LOW);
  delay(500);
  digitalWrite(tembakWaterPin, HIGH);
  delay(250);
  digitalWrite(tembakWaterPin, LOW);
}

