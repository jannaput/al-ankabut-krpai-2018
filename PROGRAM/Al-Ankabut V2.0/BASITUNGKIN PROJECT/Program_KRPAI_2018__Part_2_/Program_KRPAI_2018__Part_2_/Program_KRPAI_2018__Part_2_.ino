/*===============================================================GAZA ROBOTIK TEAM UNP============================================================================//
                                                             Bismillah KRPAI Berkaki 2018
                                                            BASITUNGKIN LABORATORY PROJECT
                                                                  
                                                                    This Version:
                                                                  Al - Ankabut V2.0
                                                                
                                                                    Next Version:
                                                                  BASITUNGKIN V 3.0
                                                                    
                                                      Gaza Robotic TEAM Universitas Negeri Padang
                                                         BERKAKI !!! API PADAM PUNTUANG ANYUIK
                                                          Code by Aldova Guswantri / 16130035
//===============================================================GAZA ROBOTIK TEAM UNP============================================================================*/
#include <LiquidCrystal.h>

#define tampilsrf       0
#define tampilflame     1
#define tampilsharp     2
#define tampilexe       3
#define tampilgaris     4
#define tampilUVkompas  5

#define adaapi          6
#define tidakadaapi     7                                                                                                                                                                                                                                                                                                                               
#define padam           8

#define berhenti        9
#define takuruang       10
#define jelajah         11

#define start           189
#define homeroom        190

const byte depan = 47;
const byte serbelkiri = 49;
const byte serdepkiri = 37;
const byte serbelkanan= 35;
const byte serdepkanan = 51;
const byte kiri = 53;
const byte kanan = 43;
const byte belakang = 45;
const byte SA_OK = 52;
const byte tabaka = 50;
const byte logictembak = 12;

#define tagak                  111     
#define kabalakang             113
#define belokkasuok            114
#define belokkakida            115
#define putakasuok             116
#define putakakida             117
#define kamuko                 118
#define siram                  121
#define mailak                 122
#define kalua                  123
#define tembak                 124

#define kosong 14
#define cari   15

const byte menubutton = 11;
const byte sarine = A11;
const byte UVtron = A15;
const byte flameApin[] = {A0, A1, A2, A3, A4, A5, A6, A7};
const byte flameBpin[] = {48, 46, 44, 42, 40};
const byte garispin[] = {A10, A9};
const byte sharppin[] = {A12, A13, A14};

long lamobunyi, jarak;
unsigned int jarakdepan, jarakbelakang, jarakserka, jarakserki, jarakkanan, jarakkiri;
unsigned int menustate = tampilsrf, perintah = berhenti, statusapi = tidakadaapi, adaboneka = 0, tidakadaboneka = 0, pintu = start;
unsigned int butt, sharp1, sharp2, sharp3, suduik, flame1, flame2, flame3, UVvalue, alert, flamemidside, flamerightside, flameleftside;
unsigned int flameD1, flameD2, flameD3, flameD4, flameD5, flameA1, flameA2, flameA3, flameA4, flameA5, flameA6, flameA7, flameA8;
unsigned int garisdepan, garisbelakang;
bool logic1, logic2, logic3, logic4, logic5;
int ledState = LOW;
unsigned long previousMillis = 0;
const long interval = 500;
unsigned long currentMillis;

LiquidCrystal lcd (2, 3, 4, 5, 6, 7);

void setup() {
  inisialisasipin();
}

void loop(){
  currentMillis = millis();
  lcd.setCursor(1,0);
  lcd.print(" ROBOTIC UNP");
  bacogaris();
  alert = analogRead(sarine);
  if(alert>150){
    perintah = jelajah;
    digitalWrite(SA_OK, HIGH);  
    }
  if(digitalRead(menubutton) == 1){
    while(digitalRead(menubutton) == 1){}
    perintah = berhenti; 
    digitalWrite(SA_OK, LOW);
    }
  else if (perintah == jelajah && statusapi == tidakadaapi){
    navigasikanan();
  }
  else if (perintah == jelajah && statusapi == adaapi){
    trackingapi();
    indikatorapi();
  }
  else if (perintah == jelajah && statusapi == padam){
    navigasikiri();
  }
  else kirim(tagak);
  }

void inisialisasipin(){
  pinMode(menubutton, INPUT);
  pinMode(logictembak, OUTPUT);
  Serial.begin(9600);
  lcd.begin(16,2);
  digitalWrite(logictembak, LOW);
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);

  for (int i = 0; i < 8; i++) {
    pinMode(flameBpin[i], INPUT);
  }

  for (int i = 0; i < 5; i++) {
    pinMode(flameApin[i], INPUT);
  }
  
  for (int i = 0; i < 2; i++) {
    pinMode(garispin[i], INPUT);
  }

  for (int i = 0; i < 3; i++) {
    pinMode(sharppin[i], INPUT);
  }
}


void bacojarak() {
  for (int i = 0; i < 3; i++) {
    pinMode(sharppin[i], INPUT);
    float sv = analogRead(sharppin[i]) * 0.0048828125;
    int jaraksharp = 13 * pow(sv, -1);
    if (i == 0) {
      sharp1 = jaraksharp;
    }
    else if (i == 1) {
      sharp2 = jaraksharp;
    }
    else {sharp3 = jaraksharp;
  }
  ult(depan);
  jarakdepan = jarak;
  ult(kanan);
  jarakkanan = jarak;
  ult(kiri);
  jarakkiri = jarak;
  ult(serdepkanan);
  jarakserka = jarak;
  ult(serdepkiri);
  jarakserki = jarak;
 }
}

void bacoapiiduik() {
  UVvalue = analogRead(UVtron);
  if (UVvalue < 20) {
    statusapi = adaapi;
  }
}

void bacoapimati(){
  UVvalue = analogRead(UVtron);
  if (UVvalue >50){
    statusapi = padam;
    digitalWrite(tabaka, LOW);
    digitalWrite(logictembak, LOW);
    kirim(mailak);
    delay(500);
    }
  }

void bacoflame() {
  flameA1 = analogRead(A0);
  flameA2 = analogRead(A1);
  flameA3 = analogRead(A2);
  flameA4 = analogRead(A3);
  flameA5 = analogRead(A4);
  flameA6 = analogRead(A5);
  flameA7 = analogRead(A6);
  flameA8 = analogRead(A7);
  flameD1 = digitalRead(48);
  flameD2 = digitalRead(46);
  flameD3 = digitalRead(44);
  flameD4 = digitalRead(42);
  flameD5 = digitalRead(40);
}

void bacogaris() {
  garisbelakang = analogRead(A10);
  garisdepan = analogRead(A9);  
}


void kaluaruangan() {
  bacogaris();
  if(garisbelakang > 900){
    perintah = jelajah ;
    pintu = homeroom; 
    }
  bacojarak();
  if (jarakkanan > 25) {
      if (jarakserki < 12) {
      kirim(putakasuok);
      }
      else if (jarakserka < 12) {
      kirim(putakakida);
      }
      else kirim(belokkasuok);
  }
  else if ((sharp1 > 2 && sharp1 < 10) || (sharp2 > 2 && sharp2 < 10) || (sharp3 > 2 && sharp3 < 10)){
    for(int c=0; c<10; c++){
      ult(depan);
      jarakdepan = jarak;
      if(jarakdepan>25){adaboneka +=1;}
      else{tidakadaboneka +=1;}
      }
    if (adaboneka > tidakadaboneka){ 
      kirim (mailak);
      }
    else {
      kirim(putakakida);
      }
      adaboneka = 0;
      tidakadaboneka = 0;
    }
  else if (jarakdepan > 20){
    if (jarakserki < 12) {
      kirim(belokkasuok);
      }
  else if (jarakserka < 12) {
      kirim(belokkakida);
      }
  else kirim(kamuko);
    }
  else {
    kirim(putakakida);
    } 
  }

void navigasikanan() {
  bacoapiiduik();
  bacojarak();
  if (jarakkanan > 25) {
      if (jarakserki < 15) {
      kirim(putakasuok);
      }
      else if (jarakserka < 15) {
      kirim(putakakida);
      }
      else kirim(belokkasuok);
  }
  else if ((sharp1 > 2 && sharp1 < 10) || (sharp2 > 2 && sharp2 < 10) || (sharp3 > 2 && sharp3 < 10)){
    for(int c=0; c<10; c++){
      ult(depan);
      jarakdepan = jarak;
      if(jarakdepan>25){adaboneka +=1;}
      else{tidakadaboneka +=1;}
      }
    if (adaboneka > tidakadaboneka){ 
      kirim (mailak);
      }
    else {
      kirim(putakakida);
      }
      adaboneka = 0;
      tidakadaboneka = 0;
    }
  else if (jarakdepan > 20){
    if (jarakserki < 12) {
      kirim(belokkasuok);
      }
  else if (jarakserka < 12) {
      kirim(belokkakida);
      }
  else kirim(kamuko);
    }
  else {
    kirim(putakakida);
    } 
}

void navigasikiri(){
  bacojarak();
  if (jarakkiri > 25) {
      if (jarakserki < 15) {
      kirim(putakasuok);
      }
      else if (jarakserka < 15) {
      kirim(putakakida);
      }
      else kirim(belokkakida);
  }
  else if ((sharp1 > 2 && sharp1 < 10) || (sharp2 > 2 && sharp2 < 10) || (sharp3 > 2 && sharp3 < 10)){
    for(int c=0; c<10; c++){
      ult(depan);
      jarakdepan = jarak;
      if(jarakdepan>25){adaboneka +=1;}
      else{tidakadaboneka +=1;}
      }
    if (adaboneka > tidakadaboneka){ 
      kirim (mailak);
      }
    else {
      kirim(putakasuok);
      }
      adaboneka = 0;
      tidakadaboneka = 0;
    }
  else if (jarakdepan > 20){
    if (jarakserki < 12) {
      kirim(belokkasuok);
      }
  else if (jarakserka < 12) {
      kirim(belokkakida);
      }
  else kirim(kamuko);
    }
  else {
    kirim(putakasuok);
    } 
}

void trackingapi(){
  bacoflame();
  flamemidside = flameA3 + flameA4 + flameA5 + flameA6 ;
  flameleftside = flameA1 + flameA2 + flameA3 + flameA4 ;
  flamerightside = flameA5 + flameA6 + flameA7 + flameA8;
  bacojarak();
  bacogaris();
  if (flameA3 > 300 || flameA4 > 300 || flameA5 > 300 || flameA6 > 300 ){
   if(sharp1 > 2 && sharp1 < 12){
    if(flameA4 < 100 || flameA5 < 100){
      navigasikanan();
      }
    else{
    kirim(tagak);
    digitalWrite(logictembak, HIGH);
    delay(1500);
    digitalWrite(logictembak, LOW);
    bacoapiiduik();
    delay(2000);
    bacoapimati();
       }
     }
    else {
        if (flamemidside > flamerightside && flamemidside > flameleftside){kirim(kamuko);}
        else if(flamerightside > flameleftside){kirim(belokkasuok);}
        else kirim(belokkakida);
      }
    }
  else {
    if(garisdepan > 900){
    kirim(mailak);
    delay(1000);
    }
    else navigasikanan();
  }
}

void ult(const unsigned int SIGpin) {
  pinMode(SIGpin, OUTPUT);
  digitalWrite(SIGpin, LOW);
  delayMicroseconds(2);
  digitalWrite(SIGpin, HIGH);
  delayMicroseconds(5);
  digitalWrite(SIGpin, LOW);
  pinMode(SIGpin, INPUT);
  long lamobunyi = pulseIn(SIGpin, HIGH);
  jarak = (lamobunyi / 2) * 0.03448;
}

void kirim(const byte suruah){
  if(suruah == tagak){logic1 = 0; logic2 = 0; logic3 = 0; logic4 = 0; logic5 = 0;}
  else if(suruah == kabalakang){logic1 = 0; logic2 = 0; logic3 = 0; logic4 = 0; logic5 = 100;}
  else if(suruah == belokkasuok){logic1 = 0; logic2 = 0; logic3 = 0; logic4 = 100; logic5 = 0;}
  else if(suruah == belokkakida){logic1 = 0; logic2 = 0; logic3 = 0; logic4 = 100; logic5 = 100;}
  else if(suruah == putakasuok){logic1 = 0; logic2 = 0; logic3 = 100; logic4 = 0; logic5 = 0;}
  else if(suruah == putakakida){logic1 = 0; logic2 = 0; logic3 = 100; logic4 = 0; logic5 = 100;}
  else if(suruah == kamuko){logic1 = 0; logic2 = 0; logic3 = 100; logic4 = 100; logic5 = 0;}
  else if(suruah == tembak){logic1 = 0; logic2 = 100; logic3 = 0; logic4 = 0; logic5 = 100;}
  else if(suruah == mailak){logic1 = 0; logic2 = 100; logic3 = 0; logic4 = 100; logic5 = 0;}
  else if(suruah == kalua){logic1 = 0; logic2 = 100; logic3 = 0; logic4 = 100; logic5 = 100;}
  analogWrite(2, logic1);
  analogWrite(3, logic2);
  analogWrite(4, logic3);
  analogWrite(5, logic4);
  analogWrite(6, logic5);
  }

void indikatorapi() {
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    if (ledState == LOW) {
      ledState = HIGH;
    } else {
      ledState = LOW;
    }
    digitalWrite(tabaka, ledState);
  }
}


 /**************************************************************************************************************************************************************************************** 
    
 void bacokaliliang(){
  bacojarak();
  flame1=analogRead(A0);
  Serial.print(flame1);
  Serial.print("   ");
  flame2=analogRead(A1);
  Serial.print(flame2);
  Serial.print("   ");
  flame3=analogRead(A2);
  Serial.print(flame3);
  Serial.print("   ");
  Serial.print("   ");
  Serial.print(jarakdepan);
  Serial.print("   ");
  Serial.print(jarakkanan);
  Serial.print("   ");
  Serial.print(jarakkiri);
  Serial.print("   ");
  Serial.print(jarakserka);
  Serial.print("   ");
  Serial.println(jarakserki);
  }

  void bacoflame() {
  flameA1 = analogRead(A0);
  Serial.print("   ");
  Serial.print(flameA1);
  flameA2 = analogRead(A1);
  Serial.print("   ");
  Serial.print(flameA2);  
  flameA3 = analogRead(A2);
  Serial.print("   ");
  Serial.print(flameA3);
  flameA4 = analogRead(A3);
  Serial.print("   ");
  Serial.print(flameA4);
  flameA5 = analogRead(A4);
  Serial.print("   ");
  Serial.print(flameA5);
  flameA6 = analogRead(A5);
  Serial.print("   ");
  Serial.print(flameA6);
  flameA7 = analogRead(A6);
  Serial.print("   ");
  Serial.print(flameA7);
  flameA8 = analogRead(A7);
  Serial.print("   ");
  Serial.print(flameA8);
  flameD1 = digitalRead(48);
  Serial.print("   ");
  Serial.print(flameD1);
  flameD2 = digitalRead(46);
  Serial.print("   ");
  Serial.print(flameD2);
  flameD3 = digitalRead(44);
  Serial.print("   ");
  Serial.print(flameD3);
  flameD4 = digitalRead(42);
  Serial.print("   ");
  Serial.print(flameD4);
  flameD5 = digitalRead(40);
  Serial.print("   ");
  Serial.println(flameD5);
}

  /*void tampilkandata(){
  if(digitalRead(menubutton)==HIGH){
                 menustate++;{
    while (jarakdepan < 20) {
      Serial3.write(suruahputakakida);
      ult(echo_depan, trig_depan);
      jarakdepan = jarak; 
    }
                 if(menustate>tampilUVkompas) menustate=tampilsrf;}
  lcd.clear();

  if(menustate==tampilsrf){
  lcd.setCursor(2, 0);
  lcd.print(jarakserki);
  lcd.setCursor(7, 0);
  lcd.print(jarakdepan);
  lcd.setCursor(12, 0);
  lcd.print(jarakserka);
  lcd.setCursor(2, 1);
  lcd.print(jarakkiri);
  lcd.setCursor(7, 1);
  lcd.print(jarakbelakang);
  lcd.setCursor(12, 1);
  lcd.print(jarakkanan);}
  else if(menustate==tampilflame){lcd.setCursor(2, 0);
  lcd.print("2");}
  else if(menustate==tampilsharp){lcd.setCursor(2, 0);
  lcd.print("3");}
  else if(menustate==tampilexe){lcd.setCursor(2, 0);
  lcd.print("4");}
  else if(menustate==tampilgaris){lcd.setCursor(2, 0);
  lcd.print("5");}
  else if(menustate==tampilUVkompas){lcd.setCursor(2, 0);
  lcd.print("6");}
  }*/

/*void kompas() {
  byte highByte;
  byte lowByte;
  Wire.beginTransmission(ADDRESS);
  Wire.write(2);
  Wire.endTransmission();
  Wire.requestFrom(ADDRESS, 2);
  while (Wire.available() < 2);
  highByte = Wire.read();
  lowByte = Wire.read();
  unsigned int bearing = ((highByte << 8) + lowByte) / 10;
  Serial.println(bearing);
  }
*/

//
//
////mendeteksi se
//  bacogaris();
//  if(garisdepan >900){
//    statuspintu = terdeteksi;  
//  }
//  
////untuak dalam kondisi alah terdeteksi
//  bacogaris();
//  if (garisbelakang > 900){
//    statusmasuak = didalam;
//    }
//
//if(statusmasuk == dilua){
//  navigasikanan();
//  }
//else{
//  bacoapi();
//  kirim(tagak);
//  delay(1000);  
//  }
