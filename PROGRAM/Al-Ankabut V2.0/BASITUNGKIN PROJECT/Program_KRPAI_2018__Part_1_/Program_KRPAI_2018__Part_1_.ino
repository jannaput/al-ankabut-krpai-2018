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
#include "DynamixelSerial3.h"
#include "DynamixelSerial1.h"
#include "DynamixelSerial2.h"


#define suruahtagak                 100
#define suruahkabalakang            101
#define suruahbelokkasuok           102
#define suruahbelokkakida           103
#define suruahputakasuok            104
#define suruahputakakida            105
#define suruahkamuko                106
#define suruahtembak                109
#define suruahmailak                110
#define suruahkalua                 111

#define iku    9
#define badan  10
#define kuduak 11
#define suok   12
#define kida   13

DynamixelSerial1Class pinggang1;
DynamixelSerial2Class pinggang2;
DynamixelClass pinggang3;

float L, L1, alpha, alphaA, alphaB, beta, gama;
int alphaR, alphaL, betaR, betaL, gamaR, gamaL, alphamove, betamove, gamamove;
unsigned int logic1, logic2, logic3, logic4, logic5 ;
int kancang=1000, tunggu=0;
float nilai =3.41, pinggang=27.00, paho=50.00, lutuik=50.00;
int command;

void setup(){
 pinggang1.begin(1000000);
 pinggang3.begin(1000000);
 pinggang2.begin(1000000);
 Serial.begin(57600);
 pinMode(logic1, INPUT);
 pinMode(logic2, INPUT);
 pinMode(logic3, INPUT);
 pinMode(logic4, INPUT);
 pinMode(logic5, INPUT);
 delay(1000);
}

void loop(){
 bacoperintah();
  if(command == suruahmailak){mailak();}
  else if(command == suruahkamuko){kamuko(900, 5);}
  else if(command == suruahkabalakang){kabalakang(900, 5);}
  else if(command == suruahbelokkasuok){belokkasuok(900, 5);}
  else if(command == suruahbelokkakida){belokkakida(900, 5);}
  else if(command == suruahputakasuok){putakasuok(900, 5);}
  else if(command == suruahputakakida){putakakida(900, 5);}
  else if(command == suruahtembak){tembak();}
  else if(command == suruahtagak){tagak(300, 20);}
  else tagak(300,200); 
 }


void kamuko(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
delay (tunggu);
}

void kabalakang(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);      IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
delay (tunggu);
}

void belokkasuok(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -1, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, -1, 25, 55);   IK(16, 17, 18, badan, kida, kancang, -6, 25, 55);
IK(1, 2, 3, kuduak, kida, kancang, 6, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 6, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 1, 25, 62);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -6, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -6, 25, 62); IK(13, 15, 14, badan, suok, kancang, -1, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 1, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 1, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 6, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -6, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -6, 25, 55); IK(13, 15, 14, badan, suok, kancang, -1, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 1, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 1, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 6, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 6, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 6, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 1, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -1, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, -1, 25, 62);   IK(16, 17, 18, badan, kida, kancang, -6, 25, 62);
delay (tunggu);
}

void belokkakida(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -6, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -6, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -1, 25, 55);
IK(1, 2, 3, kuduak, kida, kancang, 1, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 1, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 6, 25, 62);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -1, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -1, 25, 62); IK(13, 15, 14, badan, suok, kancang, -6, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 6, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 6, 25, 55);     IK(16, 17, 18, badan, kida, kancang, -1, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -1, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -1, 25, 55); IK(13, 15, 14, badan, suok, kancang, -6, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 6, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 6, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 1, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 1, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 1, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 6, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -6, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -6, 25, 62);    IK(16, 17, 18, badan, kida, kancang, 1, 25, 62);
delay (tunggu);
}

void putakasuok(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
delay (tunggu);
}

void putakakida(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);  IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);   IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);      IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);   IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);      IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);  IK(11, 10, 12, iku, kida, kancang, -5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);  IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);  IK(11, 10, 12, iku, kida, kancang, -5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
delay (tunggu);
}


void tagak(const unsigned int kancang, const unsigned int tunggu){
IK(1, 2, 3, kuduak, kida, kancang, 0 ,25, 55);   IK(11, 10, 12, iku, kida, kancang, 0, 25, 55);   IK(16, 17, 18, badan, kida, kancang, 0, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 0, 25, 55);   IK(8, 7, 9, iku, suok, kancang, 0, 25, 55);      IK(13, 15, 14, badan, suok, kancang, 0, 25, 55);
}

void tembak(){
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakakida(900, 5);
  putakakida(900, 5);
  putakakida(900, 5);
  putakakida(900, 5);
  putakakida(900, 5);
  putakakida(900, 5);
  putakakida(900, 5);
  putakakida(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  }

void mailak(){
  kabalakang(900, 5);
  kabalakang(900, 5);
  kabalakang(900, 5);
  kabalakang(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  putakasuok(900, 5);
  }

void IK(int ID1, int ID2, int ID3, int posisikaki, int latakkaki, int spd, float x, float y, float z){
L1=sqrt(sq(x)+sq(y));
gama=asin(x/L1)*180/PI;
L=sqrt(sq(L1-pinggang)+sq(z));
alphaA=acos(z/L)*180/PI;                                                 
alphaB=acos((sq(paho)+sq(L)-sq(lutuik))/(2*paho*L))*180/PI;
beta=acos((sq(lutuik)+sq(paho)-sq(L))/(2*lutuik*paho))*180/PI;
alpha=alphaA+alphaB-90;
if(latakkaki==suok){alphamove=499+(alpha*nilai);
                    betamove=479-((180-beta)*nilai);
                    gamamove=511+(gama*nilai);}
else{alphamove=523-(alpha*nilai);
     betamove=543+((180-beta)*nilai);
     gamamove=511-(gama*nilai);}
if(posisikaki==kuduak){
  pinggang1.moveSpeed (ID1, gamamove, spd);
  pinggang1.moveSpeed (ID2, alphamove, spd);
  pinggang1.moveSpeed (ID3, betamove, spd);}
else if(posisikaki==iku){  
  pinggang3.moveSpeed (ID1, gamamove, spd);
  pinggang3.moveSpeed (ID2, alphamove, spd);           
  pinggang3.moveSpeed (ID3, betamove, spd);}
else{  
  pinggang2.moveSpeed (ID1, gamamove,spd);
  pinggang2.moveSpeed (ID2, alphamove, spd);
  pinggang2.moveSpeed (ID3, betamove, spd);}
}

void bacoperintah(){
  logic1 = digitalRead(22);
  logic2 = digitalRead(24);
  logic3 = digitalRead(26);
  logic4 = digitalRead(28);
  logic5 = digitalRead(30);
  if(logic1 == 0 && logic2 == 0 && logic3 == 0 && logic4 == 0 && logic5 == 0){command = suruahtagak;}
  else if(logic1 == 0 && logic2 == 0 && logic3 == 0 && logic4 == 0 && logic5 == 1){command = suruahkabalakang;}
  else if(logic1 == 0 && logic2 == 0 && logic3 == 0 && logic4 == 1 && logic5 == 0){command = suruahbelokkasuok;}
  else if(logic1 == 0 && logic2 == 0 && logic3 == 0 && logic4 == 1 && logic5 == 1){command = suruahbelokkakida;}
  else if(logic1 == 0 && logic2 == 0 && logic3 == 1 && logic4 == 0 && logic5 == 0){command = suruahputakasuok;}
  else if(logic1 == 0 && logic2 == 0 && logic3 == 1 && logic4 == 0 && logic5 == 1){command = suruahputakakida;}
  else if(logic1 == 0 && logic2 == 0 && logic3 == 1 && logic4 == 1 && logic5 == 0){command = suruahkamuko;}
  else if(logic1 == 0 && logic2 == 1 && logic3 == 0 && logic4 == 0 && logic5 == 1){command = suruahtembak;}
  else if(logic1 == 0 && logic2 == 1 && logic3 == 0 && logic4 == 1 && logic5 == 0){command = suruahmailak;}
  else if(logic1 == 0 && logic2 == 1 && logic3 == 0 && logic4 == 1 && logic5 == 1){command = suruahkalua;}
  }
/************************************************************************************************************************************

                                    KONFIGURASI ID , POSISI SERIAL, DAN LETAK KAKI BASITUNGKIN V 2.0
  
          KAKI A                                 _____                            _____   KAKI D
          pinggang1.moveSpeed (1, gamaL, spd);        \                          /        pinggang1.moveSpeed (5, gamaR, spd);
          pinggang1.moveSpeed (2, alphaL, spd);        \                        /         pinggang1.moveSpeed (4, alphaR, spd);
          pinggang1.moveSpeed (3, betaL, spd);          \==========/\==========/          pinggang1.moveSpeed (6, betaR, spd);
                                                        I                      I  
                                                        I   Kuduak / Pinggang1 I
                                                        I                      I
                                                        I                      I
    KAKI B                                              I----------------------I               KAKI E
    pinggang2.moveSpeed (16, gamaL,spd);                I                      I               pinggang2.moveSpeed (13, gamaR, spd);
    pinggang2.moveSpeed (17, alphaL, spd); _____________I   Badan / Pinggang2  I_____________  pinggang2.moveSpeed (15, alphaR, spd);
    pinggang2.moveSpeed (18, betaL, spd);               I                      I               pinggang2.moveSpeed (14, betaR, spd);
                                                        I                      I 
                                                        I----------------------I
                                                        I                      I
                                                        I    Iku / Pinggang3   I
                                                        I                      I  
          KAKI C                                        I                      I          KAKI F
          pinggang3.moveSpeed (11, gamaL, spd);         /======================\          pinggang3.moveSpeed (8, gamaR, spd);
          pinggang3.moveSpeed (10, alphaL, spd);       /                        \         pinggang3.moveSpeed (7, alphaR, spd);
          pinggang3.moveSpeed (12, betaL, spd);  _____/                          \_____   pinggang3.moveSpeed (9, betaR, spd);


Gerakan versi lambek:
void kamuko(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
delay (tunggu);
}

void kabalakang(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);      IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
delay (tunggu);
}

void belokkasuok(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -1, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, -1, 25, 55);   IK(16, 17, 18, badan, kida, kancang, -7, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -7, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -7, 25, 62); IK(13, 15, 14, badan, suok, kancang, -1, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 1, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 1, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 7, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -7, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -7, 25, 55); IK(13, 15, 14, badan, suok, kancang, -1, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 1, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 1, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 7, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 7, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 7, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 1, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -1, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, -1, 25, 62);   IK(16, 17, 18, badan, kida, kancang, -7, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 7, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 7, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 1, 25, 62);
delay (tunggu);
}

void belokkakida(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -7, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -7, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -1, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -1, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -1, 25, 62); IK(13, 15, 14, badan, suok, kancang, -7, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 7, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 7, 25, 55);     IK(16, 17, 18, badan, kida, kancang, -1, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -1, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -1, 25, 55); IK(13, 15, 14, badan, suok, kancang, -7, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 7, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 7, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 1, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 1, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 1, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 7, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -7, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -7, 25, 62);    IK(16, 17, 18, badan, kida, kancang, 1, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 1, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 1, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 7, 25, 62);
delay (tunggu);
}

void putakasuok(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
delay (tunggu);
}

void putakakida(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);  IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);   IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);      IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);   IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);      IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);  IK(11, 10, 12, iku, kida, kancang, -5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);  IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);  IK(11, 10, 12, iku, kida, kancang, -5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
delay (tunggu);
}

void tagak(const unsigned int kancang, const unsigned int tunggu){
IK(1, 2, 3, kuduak, kida, kancang, 0 ,25, 55);   IK(11, 10, 12, iku, kida, kancang, 0, 25, 55);   IK(16, 17, 18, badan, kida, kancang, 0, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 0, 25, 55);   IK(8, 7, 9, iku, suok, kancang, 0, 25, 55);      IK(13, 15, 14, badan, suok, kancang, 0, 25, 55);
}

Gerakan Versi capek:
void kamuko(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
}

void kabalakang(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);      IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
}

void belokkasuok(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -1, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, -1, 25, 55);   IK(16, 17, 18, badan, kida, kancang, -6, 25, 55);
IK(1, 2, 3, kuduak, kida, kancang, 6, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 6, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 1, 25, 62);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -6, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -6, 25, 62); IK(13, 15, 14, badan, suok, kancang, -1, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 1, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 1, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 6, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -6, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -6, 25, 55); IK(13, 15, 14, badan, suok, kancang, -1, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 1, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 1, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 6, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 6, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 6, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 1, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -1, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, -1, 25, 62);   IK(16, 17, 18, badan, kida, kancang, -6, 25, 62);
delay (tunggu);
}

void belokkakida(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -6, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -6, 25, 55);    IK(16, 17, 18, badan, kida, kancang, -1, 25, 55);
IK(1, 2, 3, kuduak, kida, kancang, 1, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 1, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 6, 25, 62);
delay(tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -1, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -1, 25, 62); IK(13, 15, 14, badan, suok, kancang, -6, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 6, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 6, 25, 55);     IK(16, 17, 18, badan, kida, kancang, -1, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -1, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -1, 25, 55); IK(13, 15, 14, badan, suok, kancang, -6, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 6, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 6, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 1, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 1, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 1, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 6, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -6, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -6, 25, 62);    IK(16, 17, 18, badan, kida, kancang, 1, 25, 62);
delay (tunggu);
}

void putakasuok(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 62); IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);    IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, -5, 25, 55); IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);    IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);    IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);    IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
}

void putakakida(const unsigned int kancang, const unsigned int tunggu){
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,55);  IK(8, 7, 9, iku, suok, kancang, -5, 25, 55);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 55);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 62);  IK(11, 10, 12, iku, kida, kancang, -5, 25, 62);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 62);   IK(11, 10, 12, iku, kida, kancang, 5, 25, 62);   IK(13, 15, 14, badan, suok, kancang, -5, 25, 62);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,55);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 55);      IK(16, 17, 18, badan, kida, kancang, -5, 25, 55);
delay (tunggu); 
IK(1, 2, 3, kuduak, kida, kancang, 5, 25, 55);   IK(11, 10, 12, iku, kida, kancang, 5, 25, 55);   IK(13, 15, 14, badan, suok, kancang, -5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, 5, 25 ,62);   IK(8, 7, 9, iku, suok, kancang, 5, 25, 62);      IK(16, 17, 18, badan, kida, kancang, -5, 25, 62);
delay (tunggu);
IK(1, 2, 3, kuduak, kida, kancang, -5, 25, 55);  IK(11, 10, 12, iku, kida, kancang, -5, 25, 55);  IK(13, 15, 14, badan, suok, kancang, 5, 25, 55);
IK(4, 5, 6, kuduak, suok, kancang, -5, 25 ,62);  IK(8, 7, 9, iku, suok, kancang, -5, 25, 62);     IK(16, 17, 18, badan, kida, kancang, 5, 25, 62);
delay (tunggu);
}

void tagak(const unsigned int kancang, const unsigned int tunggu){
IK(1, 2, 3, kuduak, kida, kancang, 0 ,25, 55);   IK(11, 10, 12, iku, kida, kancang, 0, 25, 55);   IK(16, 17, 18, badan, kida, kancang, 0, 25, 55);
delay(tunggu);
IK(4, 5, 6, kuduak, suok, kancang, 0, 25, 55);   IK(8, 7, 9, iku, suok, kancang, 0, 25, 55);      IK(13, 15, 14, badan, suok, kancang, 0, 25, 55);
}

************************************************************************************************************************************/  
  
