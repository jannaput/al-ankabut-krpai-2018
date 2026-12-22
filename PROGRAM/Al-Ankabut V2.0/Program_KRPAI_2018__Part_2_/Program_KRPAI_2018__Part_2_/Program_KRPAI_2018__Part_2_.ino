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
#include <Wire.h>

#define ADDRESS 0x60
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

const byte depan       = 36;
const byte serbelkiri  = 24;
const byte serdepkiri  = 22;
const byte serbelkanan = 30;
const byte serdepkanan = 28;
const byte kiri        = 26;
const byte kanan       = 32;
const byte belakang    = 34;
const byte SA_OK       = 51;
const byte tabaka      = 53;
const byte logictembak = 12;

#define tagak               111    
#define kabalakang          113
#define belokkasuok         114
#define belokkakida         115
#define putakasuok          116
#define putakakida          117
#define kamuko              118
#define mailak              119
#define tembak              120
#define getout              121
#define kamukoslow          122
#define belokkasuokslow     123
#define belokkakidaslow     124
#define serongkasuok        125
#define serongkakida        126

#define arahatas    130
#define arahkanan   131
#define arahbawah   132
#define arahkiri    133

#define lantaihitam       150
#define garisbelakang     151
#define garisdepan        152

#define kosong 14

const byte menubutton = 11;
const byte sarine = A12;
const byte UVtron = A15;
const byte sharppin[] = {A14, A13};

long lamobunyi, jarak;
unsigned int jarakdepan, jarakbelakang, jarakserdepkanan, jarakserdepkiri, jarakserbelkanan, jarakserbelkiri, jarakkanan, jarakkiri;
unsigned int menustate = tampilsrf, perintah = berhenti, statusapi = tidakadaapi, adaboneka = 0, tidakadaboneka = 0, pintu = start, cari = 0;
unsigned int butt, sharp1, sharp2, sharp3, suduik, UVvalue, alert, flamemidside, flamerightside, flameleftside, flameoutright, flameoutleft;
unsigned int flame1, flame2, flame3, flame4, flame5, flame6, flame7, flame8, flame9, flame10, flame11, flame12;
unsigned int logic1, logic2, logic3, logic4, logic5, arah;
int ledState = LOW;
unsigned long previousMillis = 0;
const long interval = 350;
unsigned long currentMillis;
int logicgaris1, logicgaris2, logicgaris3, statusgaris;


void setup() {
  Wire.begin();
  inisialisasipin();
  kirim(tagak);
  delay(1500);
}

void loop(){ 
  kirim(kamuko);
//  bacojarak();
//  bacoflame();
//  Serial.print(flame1);
//  Serial.print("     |     ");
//  Serial.print(flame2);
//  Serial.print("     |     ");
//    Serial.print(flame3);
//  Serial.print("     |     ");
//    Serial.print(flame4);
//  Serial.print("     |     ");
//    Serial.print(flame5);
//  Serial.print("     |     ");
//    Serial.print(flame6);
//  Serial.print("     |     ");
//    Serial.print(flame7);
//  Serial.print("     |     ");
//    Serial.print(flame8);
//  Serial.print("     |     ");
//    Serial.print(flame9);
//  Serial.print("     |     ");
//    Serial.print(flame10);
//  Serial.print("     |     ");
//    Serial.print(flame11);
//  Serial.print("     |     ");
//  Serial.println(flame12);
//  bacogaris();
//  if (statusgaris == lantaihitam){Serial.println("Garis hitam");}
//  else if(statusgaris == garisdepan){Serial.println("Garis depan");}
//  else if(statusgaris == garisbelakang){Serial.println("Garis belakang");}
//  bacojarak();
//  navigasikanan();

//  alert = analogRead(sarine);
//  if(alert>65){
//    perintah = jelajah;
//    digitalWrite(SA_OK, LOW);
//    }
//  
//  if (perintah == jelajah && statusapi == tidakadaapi){
//    navigasikanan();
//  }
//  else if (perintah == jelajah && statusapi == adaapi){
//    trackingapi();
//    digitalWrite(tabaka, LOW);
//  }
//  else if (perintah == jelajah && statusapi == padam){
//    kirim(tagak);
//  }
//  else kirim(tagak);
  }

void inisialisasipin(){
  pinMode(logictembak, OUTPUT);
  Serial.begin(9600);
  digitalWrite(logictembak, LOW);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(35, INPUT);
  pinMode(37, INPUT);
  pinMode(39, INPUT);
  pinMode(SA_OK, OUTPUT);
  pinMode(tabaka, OUTPUT);
  digitalWrite(SA_OK, HIGH);
  digitalWrite(tabaka, HIGH);

}

void bacogaris(){
  logicgaris1 = digitalRead(35);
  logicgaris2 = digitalRead(37);
  logicgaris3 = digitalRead(39);

  if     (logicgaris1 == 0 && logicgaris2 == 0 && logicgaris3 == 0){statusgaris = lantaihitam;}
  else if(logicgaris1 == 0 && logicgaris2 == 0 && logicgaris3 == 1){statusgaris = garisbelakang;}
  else if(logicgaris1 == 0 && logicgaris2 == 1 && logicgaris3 == 0){statusgaris = garisdepan;}
  }

void bacojarak() {
  for (int i = 0; i < 2; i++) {
    pinMode(sharppin[i], INPUT);
    float sv = analogRead(sharppin[i]) * 0.0048828125;
    int jaraksharp = 13 * pow(sv, -1);
    if (i == 0) {
      sharp1 = jaraksharp;
    }
    else {
      sharp2 = jaraksharp;
    }
 }
  ult(depan);
  jarakdepan = jarak;
  ult(kanan);
  jarakkanan = jarak;
  ult(kiri);
  jarakkiri = jarak;
  ult(serdepkanan);
  jarakserdepkanan = jarak;
  ult(serdepkiri);
  jarakserdepkiri = jarak;
  ult(serbelkanan);
  jarakserbelkanan = jarak;
  ult(serbelkiri);
  jarakserbelkiri = jarak;
  ult(belakang);
  jarakbelakang = jarak;
}

void bacoapiiduik() {
for(int a = 0; a < 20; a++){UVvalue = analogRead(UVtron);
                            if (UVvalue > 100) {statusapi = adaapi;}
                           }
}

void bacoapimati(){
  for(int b = 0; b < 20; b++)  {UVvalue = analogRead(UVtron);
                                if (UVvalue < 500){
                                statusapi = padam;
                                digitalWrite(tabaka, HIGH);
                                digitalWrite(logictembak, LOW);
                                kirim(mailak);
                                }
                }
  }

//void bacokompas(){
//   byte highByte;
//   byte lowByte;
//   Wire.beginTransmission(ADDRESS);
//   Wire.write(2);
//   Wire.endTransmission();
//   Wire.requestFrom(ADDRESS, 2);
//   while(Wire.available() < 2);
//   highByte = Wire.read();
//   lowByte = Wire.read();
//   unsigned int bearing = ((highByte<<8)+lowByte)/10;
//   if (bearing>187 && bearing<333){arah = arahatas;}
//   else if(bearing>78 && bearing <187){arah = arahkanan; }
//   else if(bearing>35 && bearing < 78){arah = arahbawah; }
//   else if(bearing>333 && bearing<35){arah = arahkiri;}
//  }

void bacoflame() {
  flame1 = analogRead(A0);
  flame2 = analogRead(A1);
  flame3 = analogRead(A2);
  flame4 = analogRead(A3);
  flame5 = analogRead(A4);
  flame6 = analogRead(A5);
  flame7 = analogRead(A6);
  flame8 = analogRead(A7);
  flame9 = analogRead(A8);
  flame10 = analogRead(A9);
  flame11 = analogRead(A10);
  flame12 = analogRead(A11);
}

void hindari() {
  bacojarak();
  if (jarakserbelkanan > 30 || jarakkanan > 30) {
     if (jarakserdepkiri < 10) {
      kirim(putakasuok);
      }
      else if (jarakserdepkanan < 10) {
      kirim(putakakida);
      }
      else kirim(belokkasuok);
  }
  else if (jarakdepan > 30){
    if (jarakserdepkiri < 10) {
      kirim(putakasuok);
      }
  else if (jarakserdepkanan < 10) {
      kirim(putakakida);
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
  if (jarakserbelkanan > 30 || jarakkanan > 30) {
//    if (sharp2 > 2 && sharp2 < 14){
//    for(int c=0; c<5; c++){
//      bacojarak();
//      if(jarakdepan > 45){adaboneka +=1;}
//      else{tidakadaboneka +=1;}
//      }
//    if (adaboneka > tidakadaboneka){ 
//      kirim (mailak);
//      }
//    else {
//      kirim(putakakida);
//      }
//      adaboneka = 0;
//      tidakadaboneka = 0;
//    }
//     else{ 
      
      if (jarakserdepkiri < 10) {
      kirim(putakasuok);
      }
      else if (jarakserdepkanan < 10) {
      kirim(putakakida);
      }
      else kirim(belokkasuok);
      }

      
//}


  else if (sharp2 > 2 && sharp2 < 14){
    for(int c=0; c<5; c++){
      bacojarak();
      if(jarakdepan > 40){adaboneka +=1;}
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
  else if (jarakdepan > 30){
    if (jarakserdepkiri < 10) {
      kirim(putakasuok);
      }
  else if (jarakserdepkanan < 10) {
      kirim(putakakida);
      }
  else kirim(kamuko);
    }
  else {
    kirim(putakakida);
    }
  }


void navigasikiri() {
  bacojarak();
  if (jarakserbelkiri > 30 || jarakkiri > 30) {
      if (jarakserdepkiri < 12) {
      kirim(putakasuok);
      }
      else if (jarakserdepkanan < 12) {
      kirim(putakakida);
      }
      else kirim(belokkakida);
      }
  else if (sharp2 > 2 && sharp2 < 14){
    for(int c=0; c<5; c++){
      bacojarak();
      if(jarakdepan > 40){adaboneka +=1;}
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
  else if (jarakdepan > 30){
    if (jarakserdepkiri < 12) {
      kirim(putakasuok);
      }
  else if (jarakserdepkanan < 12) {
      kirim(putakakida);
      }
  else kirim(kamuko);
  }
  else {
    kirim(putakasuok);
    } 
}



void trackingapi(){
  bacoflame();
  bacojarak();
  flamerightside = flame3 + flame4 + flame5 + flame6;
  flamemidside = flame5 + flame6 + flame7 + flame8 ;
  flameleftside = flame7 + flame8 + flame9 + flame10;
  if(flame11 > 200 || flame12 > 200){kirim(putakakida);}
  else if(flame1 > 200 || flame2 > 200){kirim(putakasuok);}
  
  if (flame5 > 300 || flame6 > 300 || flame7 > 300 || flame8 > 300){
   if((sharp1 > 2 && sharp1 < 16) || (sharp2 > 2 && sharp2 < 16)){
    if(flame5 < 100 || flame6 < 100 || flame7 < 100 || flame8 < 100){
      hindari();
      //navigasikanan();
      }
    else{
      kirim(tagak);
      digitalWrite(logictembak, HIGH);
      delay(1500);
      digitalWrite(logictembak, LOW);
      delay(2000);
      bacoapimati();
      bacoapimati();
       }
     }
    else {
        if (flamemidside > flameleftside && flamemidside > flamerightside){kirim(kamukoslow);}
        else if(flamerightside > flameleftside){kirim(serongkasuok);}
        else if(flameleftside > flamerightside){kirim(serongkakida);}
        else kirim(putakasuok);
        }
  }
     else hindari();
    //navigasikanan();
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
  if(suruah == tagak)               {logic1 = 0; logic2 = 0; logic3 = 0; logic4 = 0; logic5 = 0;}
  else if(suruah == kabalakang)     {logic1 = 0; logic2 = 0; logic3 = 0; logic4 = 0; logic5 = 1;}
  else if(suruah == belokkasuok)    {logic1 = 0; logic2 = 0; logic3 = 0; logic4 = 1; logic5 = 0;}
  else if(suruah == belokkakida)    {logic1 = 0; logic2 = 0; logic3 = 0; logic4 = 1; logic5 = 1;}
  else if(suruah == putakasuok)     {logic1 = 0; logic2 = 0; logic3 = 1; logic4 = 0; logic5 = 0;}
  else if(suruah == putakakida)     {logic1 = 0; logic2 = 0; logic3 = 1; logic4 = 0; logic5 = 1;}
  else if(suruah == kamuko)         {logic1 = 0; logic2 = 0; logic3 = 1; logic4 = 1; logic5 = 0;}
  else if(suruah == tembak)         {logic1 = 0; logic2 = 0; logic3 = 1; logic4 = 1; logic5 = 1;}
  else if(suruah == mailak)         {logic1 = 0; logic2 = 1; logic3 = 0; logic4 = 0; logic5 = 0;}
  else if(suruah == kamukoslow)     {logic1 = 0; logic2 = 1; logic3 = 0; logic4 = 0; logic5 = 1;}
  else if(suruah == belokkasuokslow){logic1 = 0; logic2 = 1; logic3 = 0; logic4 = 1; logic5 = 0;}
  else if(suruah == belokkakidaslow){logic1 = 0; logic2 = 1; logic3 = 0; logic4 = 1; logic5 = 1;}
  else if(suruah == serongkasuok)   {logic1 = 0; logic2 = 1; logic3 = 1; logic4 = 0; logic5 = 0;}
  else if(suruah == serongkakida)   {logic1 = 0; logic2 = 1; logic3 = 1; logic4 = 0; logic5 = 1;}
  else if(suruah == getout)         {logic1 = 0; logic2 = 1; logic3 = 1; logic4 = 1; logic5 = 0;}
  
  digitalWrite(7, logic1);
  digitalWrite(6, logic2);
  digitalWrite(5, logic3);
  digitalWrite(4, logic4);
  digitalWrite(3, logic5);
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
  Serial.print(jarakserdepkanan);
  Serial.print("   ");
  Serial.println(jarakserdepkiri);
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
  lcd.print(jarakserdepkiri);
  lcd.setCursor(7, 0);
  lcd.print(jarakdepan);
  lcd.setCursor(12, 0);
  lcd.print(jarakserdepkanan);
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
