  /*===============================================================GAZA ROBOTIK TEAM UNP============================================================================//
                                                             Bismillah KRPAI Berkaki 2018
                                                                BASITUNGKIN LABORATORY
                                                                JAN DIESEK PRODUCTION
                                                                
                                                                    This Version:
                                                                  Al - Ankabut V2.0
                                                                
                                                                    Next Version:
                                                                  BASITUNGKIN V 3.0
                                                                    
                                              UNIT KEGIATAN ROBOTIKA DAN OTOMASI UNIVERSITAS NEGERI PADANG
                                                         BERKAKI !!! API PADAM PUNTUANG ANYUIK
                                                          Code by Aldova Guswantri / 16130035
//===============================================================GAZA ROBOTIK TEAM UNP============================================================================*/

const int in1 = 0;
const int in2 = 1;
const int in3 = 2;
const int in4 = 3;
const int in5 = 4;

#define suruahtagak                 100
#define suruahkabalakang            101
#define suruahbelokkasuok           102
#define suruahbelokkakida           103
#define suruahputakasuok            104
#define suruahputakakida            105
#define suruahkamuko                106
#define suruahtembak                109
#define suruahmailak                110
#define suruahkamukoslow            111
#define suruahbelokkasuokslow       112
#define suruahbelokkakidaslow       113
#define suruahserongkasuok          114
#define suruahserongkakida          115
#define suruahgetout                116

#define iku    200
#define badan  201
#define kuduak 202
#define suok   203
#define kida   204

float teta6 = 0.10f, teta7 = 0.10f;
float L1, L2, L3, L4, teta1, teta2, teta3, teta4, teta5;
float alpha, beta, gama;
int alphaR, alphaL, betaR, betaL, gamaR, gamaL, alphamove, betamove, gamamove;
unsigned int logic1, logic2, logic3, logic4, logic5 ;
unsigned int kancang, tunggu=0;
float nilai =3.41, cx=27.00, fm=39.57, tb=4.50, Z_off=30;
unsigned int command;

const int servo1 = 1; const int servo2 = 2; const int servo3 = 3;
const int servo4 = 4; const int servo5 = 5; const int servo6 = 6;
const int servo7 = 7; const int servo8 = 8; const int servo9 = 9;
const int servo10 = 10; const int servo11 = 11; const int servo12 = 12;
const int servo13 = 13; const int servo14 = 14; const int servo15 = 15;
const int servo16 = 17; const int servo17 = 16; const int servo18 = 18;

#define AX_BUS_SERIAL1 1

Dynamixel AX(AX_BUS_SERIAL1);

void setup() {
  pinMode(in1, INPUT_ANALOG);
  pinMode(in2, INPUT_ANALOG);
  pinMode(in3, INPUT_ANALOG);
  pinMode(in4, INPUT_ANALOG);
  pinMode(in5, INPUT_ANALOG);
  AX.begin(3);
  AX.jointMode(servo1); AX.jointMode(servo2); AX.jointMode(servo3);
  AX.jointMode(servo4); AX.jointMode(servo5); AX.jointMode(servo6);
  AX.jointMode(servo7); AX.jointMode(servo8); AX.jointMode(servo9);
  AX.jointMode(servo10); AX.jointMode(servo11); AX.jointMode(servo12);
  AX.jointMode(servo13); AX.jointMode(servo14); AX.jointMode(servo15);
  AX.jointMode(servo16); AX.jointMode(servo17); AX.jointMode(servo18);
}

void loop(){
teta6 = (sq(35.10f)+sq(25.10f)-sq(18.10f))/(2*35.10f*25.10f);
teta7 = acos(teta6)*180/3.14;
SerialUSB.println(teta7);
//IK(servo14, servo13, servo15, suok, 1000, 1, 1, 1);
//bacoperintah();
//if(command == suruahmailak){mailak();}
//else if (command == suruahkamuko)          {kamuko(1000, 30);}
//else if (command == suruahkabalakang)      {kabalakangkancang(1000, 35);}
//else if (command == suruahbelokkasuok)     {belokkasuok(1000, 35);}
//else if (command == suruahbelokkakida)     {belokkakida(1000, 35);}
//else if (command == suruahputakasuok)      {putakasuok(1000, 35);}
//else if (command == suruahputakakida)      {putakakida(1000, 35);}
//else if (command == suruahtagak)           {tagak(300, 20);}
//else if (command == suruahserongkasuok)    {serongkasuok(600, 60);}
//else if (command == suruahserongkakida)    {serongkakida(600, 60);}
//else if (command == suruahkamukoslow)      {kamukokancang(1000, 60);}
//else if (command == suruahbelokkasuokslow) {belokkasuok(500, 60);}
//else if (command == suruahbelokkakidaslow) {belokkakida(500, 60);}
//else if (command == suruahtembak)          {tembak();}
//else tagak(300,500);
}

void kamuko(const unsigned int kancang, const unsigned int tunggu){
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, -5, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, 6, 25, 70);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, -6, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, 6, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 6, 25, 55);     IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -6, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, 6, 25 ,70);    IK(servo11, servo10, servo12, suok, kancang, 6, 25, 70);     IK(servo5, servo4, servo6, kida, kancang, 5, 25, 70);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);        IK(servo14, servo13, servo15, suok, kancang, 6, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -6, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -6, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 70);
delay (tunggu);
IK(servo16, servo17, servo18, suok, kancang, -6, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -6, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay (tunggu);
}


void kabalakang(const unsigned int kancang, const unsigned int tunggu){
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 70);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 70);        IK(servo14, servo13, servo15, suok, kancang, 5, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);        IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 70);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,70);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 70);     IK(servo5, servo4, servo6, kida, kancang, 5, 25, 70);
delay (tunggu);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);     IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay (tunggu);
}

void serongkasuok(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, -3, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -3, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, -6, 25, 55);
IK(servo8, servo7, servo9, kida, kancang, 6, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 6, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, 3, 25, 70);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -6, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -6, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, -3, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, 3, 25 , 55);   IK(servo11, servo10, servo12, suok, kancang, 3, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, 6, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -6, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -6, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, -3, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 3, 25 , 70);   IK(servo11, servo10, servo12, suok, kancang, 3, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, 6, 25, 70);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 6, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 6, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, 3, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -3, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -3, 25, 70);   IK(servo5, servo4, servo6, kida, kancang, -6, 25, 70);
delay (tunggu);
}

void serongkakida(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, -6, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -6, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, -3, 25, 55);
IK(servo8, servo7, servo9, kida, kancang, 3, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 3, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, 6, 25, 70);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -3, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -3, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, -6, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, 6, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 6, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -3, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -3, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -3, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, -6, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 6, 25 ,70);    IK(servo11, servo10, servo12, suok, kancang, 6, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, 3, 25, 70);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 3, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 3, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, 6, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -6, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -6, 25, 70);   IK(servo5, servo4, servo6, kida, kancang, 3, 25, 70);
delay (tunggu);
}

void belokkasuok(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, -1, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -1, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, -6, 25, 55);
IK(servo8, servo7, servo9, kida, kancang, 6, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 6, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, 1, 25, 70);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -6, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -6, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, -1, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, 1, 25 , 55);   IK(servo11, servo10, servo12, suok, kancang, 1, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, 6, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -6, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -6, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, -1, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 1, 25 , 70);   IK(servo11, servo10, servo12, suok, kancang, 1, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, 6, 25, 70);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 6, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 6, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, 1, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -1, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -1, 25, 70);   IK(servo5, servo4, servo6, kida, kancang, -6, 25, 70);
delay (tunggu);
}

void belokkakida(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, -6, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -6, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, -1, 25, 55);
IK(servo8, servo7, servo9, kida, kancang, 1, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 1, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, 6, 25, 70);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -1, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -1, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, -6, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, 6, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 6, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -1, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -1, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -1, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, -6, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 6, 25 ,70);    IK(servo11, servo10, servo12, suok, kancang, 6, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, 1, 25, 70);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 1, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 1, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, 6, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -6, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -6, 25, 70);   IK(servo5, servo4, servo6, kida, kancang, 1, 25, 70);
delay (tunggu);
}

void putakasuok(const unsigned int kancang, const unsigned int tunggu){
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 70);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 70);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 70);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,70);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 70);
delay (tunggu);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay (tunggu);
}

void putakasuokkancang(const unsigned int kancang, const unsigned int tunggu){
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 70);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 70);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,70);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 70);
delay (tunggu);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 70);
delay (tunggu);
}

void putakakida(const unsigned int kancang, const unsigned int tunggu){
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 70);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,70);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 70);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 70);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 70);
delay (tunggu);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay (tunggu);
}

void putakakidakancang(const unsigned int kancang, const unsigned int tunggu){
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 70);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 70);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 70);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,70);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 70);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 70);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,70);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 70);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 70);
delay (tunggu);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 70);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 70);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 70);
delay (tunggu);
}

void tagak(const unsigned int kancang, const unsigned int tunggu){
IK(servo8, servo7, servo9, kida, kancang, 0 ,25, 55);      IK(servo2, servo1, servo3, kida, kancang, 0, 25, 55);        IK(servo5, servo4, servo6, kida, kancang, 0, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, 0, 25, 55);   IK(servo11, servo10, servo12, suok, kancang, 0, 25, 55);     IK(servo14, servo13, servo15, suok, kancang, 0, 25, 55);
}

void IK(int ID1, int ID2, int ID3, int latakkaki, int spd, float x, float y, float z){

L1 = sqrt(sq(x)+sq(y));
teta1 = asin(y/L1)*180/PI;
L2 = L1-cx;
L3 = Z_off-z;
L4 = sqrt(sq(L2)+sq(L3));
teta2 = acos((sq(25)+sq(35)-sq(18))/(2*15*35))*180/PI;
teta3 = acos((sq(fm)+sq(tb)-sq(L4))/(2*fm*tb))*180/PI;
teta5 = asin(L2/L4)*180/PI;
SerialUSB.println(teta2);
gama = teta1;
alpha = teta2+teta5-90;
beta = teta3;
 
if(latakkaki==suok){alphamove=512+(alpha*nilai);
                    betamove=512-((180-beta)*nilai);
                    gamamove=512-(gama*nilai);}
else{alphamove=512-(alpha*nilai);
     betamove=512+((180-beta)*nilai);
     gamamove=512+(gama*nilai);}
     
  AX.setPosition (ID1, gamamove, spd);
  AX.setPosition (ID2, alphamove, spd);
  AX.setPosition (ID3, betamove, spd);
}

void bacoperintah(){
  logic1 = analogRead(in1);
  logic2 = analogRead(in2);
  logic3 = analogRead(in3);
  logic4 = analogRead(in4);
  logic5 = analogRead(in5);
//  SerialUSB.print(logic1);
//  SerialUSB.print("     |     ");
//    SerialUSB.print(logic2);
//  SerialUSB.print("     |     ");
//    SerialUSB.print(logic3);
//  SerialUSB.print("     |     ");
//    SerialUSB.print(logic4);
//  SerialUSB.print("     |     ");
//    SerialUSB.println(logic5);
  if(logic1 < 4000 && logic2 < 4000 && logic3 < 4000 && logic4 < 4000 && logic5 < 4000){command = suruahtagak;}
  else if(logic1 < 4000 && logic2 < 4000 && logic3 < 4000 && logic4 < 4000 && logic5 > 4000){command = suruahkabalakang;}
  else if(logic1 < 4000 && logic2 < 4000 && logic3 < 4000 && logic4 > 4000 && logic5 < 4000){command = suruahbelokkasuok;}
  else if(logic1 < 4000 && logic2 < 4000 && logic3 < 4000 && logic4 > 4000 && logic5 > 4000){command = suruahbelokkakida;}
  else if(logic1 < 4000 && logic2 < 4000 && logic3 > 4000 && logic4 < 4000 && logic5 < 4000){command = suruahputakasuok;}
  else if(logic1 < 4000 && logic2 < 4000 && logic3 > 4000 && logic4 < 4000 && logic5 > 4000){command = suruahputakakida;}
  else if(logic1 < 4000 && logic2 < 4000 && logic3 > 4000 && logic4 > 4000 && logic5 < 4000){command = suruahkamuko;}
  else if(logic1 < 4000 && logic2 < 4000 && logic3 > 4000 && logic4 > 4000 && logic5 > 4000){command = suruahtembak;}
  else if(logic1 < 4000 && logic2 > 4000 && logic3 < 4000 && logic4 < 4000 && logic5 < 4000){command = suruahmailak;}
  else if(logic1 < 4000 && logic2 > 4000 && logic3 < 4000 && logic4 < 4000 && logic5 > 4000){command = suruahkamukoslow;}
  else if(logic1 < 4000 && logic2 > 4000 && logic3 < 4000 && logic4 > 4000 && logic5 < 4000){command = suruahbelokkasuokslow;}
  else if(logic1 < 4000 && logic2 > 4000 && logic3 < 4000 && logic4 > 4000 && logic5 > 4000){command = suruahbelokkakidaslow;}
  else if(logic1 < 4000 && logic2 > 4000 && logic3 > 4000 && logic4 < 4000 && logic5 < 4000){command = suruahserongkasuok;}
  else if(logic1 < 4000 && logic2 > 4000 && logic3 > 4000 && logic4 < 4000 && logic5 > 4000){command = suruahserongkakida;}
  else if(logic1 < 4000 && logic2 > 4000 && logic3 > 4000 && logic4 > 4000 && logic5 < 4000){command = suruahgetout;}
  }
  
  /*==========================================================================================================================================================

                                    KONFIGURASI ID , POSISI SERIAL, DAN LETAK KAKI BASITUNGKIN V 2.0
  
          KAKI A                                      _____                            _____   KAKI D
          AX.setPosition (servo8, gamaL, spd);             \                          /        AX.setPosition (servo17, gamaR, spd);
          AX.setPosition (servo7, alphaL, spd);             \                        /         AX.setPosition (servo16, alphaR, spd);
          AX.setPosition (servo9, betaL, spd);               \==========/\==========/          AX.setPosition (servo18, betaR, spd);
                                                             I                      I  
                                                             I   Kuduak / Pinggang1 I
                                                             I                      I
                                                             I                      I
    KAKI B                                                   I----------------------I               KAKI E
    AX.setPosition (servo5, gamaL,spd);                      I                      I               AX.setPosition (servo14, gamaR, spd);
    AX.setPosition (servo4, alphaL, spd);       _____________I   Badan / Pinggang2  I_____________  AX.setPosition (servo13, alphaR, spd);
    AX.setPosition (servo6, betaL, spd);                     I                      I               AX.setPosition (servo15, betaR, spd);
                                                             I                      I 
                                                             I----------------------I
                                                             I                      I
                                                             I    Iku / Pinggang3   I
                                                             I                      I  
           KAKI C                                            I                      I          KAKI F
           AX.setPosition (servo2, gamaL, spd);              /======================\          AX.setPosition (servo11, gamaR, spd);
           AX.setPosition (servo1, alphaL, spd);            /                        \         AX.setPosition (servo10, alphaR, spd);
           AX.setPosition (servo3, betaL, spd);       _____/                          \_____   AX.setPosition (servo12, betaR, spd);

  ==========================================================================================================================================================*/
