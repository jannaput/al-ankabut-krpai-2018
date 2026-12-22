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

const int in1 = 22;
const int in2 = 24;
const int in3 = 26;
const int in4 = 28;
const int in5 = 30;

const int servo1 = 1; const int servo2 = 2; const int servo3 = 3;
const int servo4 = 4; const int servo5 = 5; const int servo6 = 6;
const int servo7 = 7; const int servo8 = 8; const int servo9 = 9;
const int servo10 = 10; const int servo11 = 11; const int servo12 = 12;
const int servo13 = 13; const int servo14 = 14; const int servo15 = 15;
const int servo16 = 16; const int servo17 = 17; const int servo18 = 18;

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

#define iku    200
#define badan  201
#define kuduak 202
#define suok   203
#define kida   204

float L, L1, alpha, alphaA, alphaB, beta, gama;
int alphaR, alphaL, betaR, betaL, gamaR, gamaL, alphamove, betamove, gamamove;
unsigned int logic1, logic2, logic3, logic4, logic5 ;
int kancang=1000, tunggu=0;
float nilai =3.41, pinggang=27.00, paho=50.00, lutuik=50.00;
int command;

/* Serial device defines for dxl bus */
#define AX_BUS_SERIAL1 1   //Dynamixel on Serial1(USART1)  <-OpenCM9.04
#define DXL_BUS_SERIAL2 2  //Dynamixel on Serial2(USART2)  <-LN101,BT210
#define DXL_BUS_SERIAL3 3  //Dynamixel on Serial3(USART3)  <-OpenCM 485EXP

Dynamixel AX(AX_BUS_SERIAL1);

void setup() {
  // Dynamixel 2.0 Baudrate -> 0: 9600, 1: 57600, 2: 115200, 3: 1Mbps 
  AX.begin(3);
  AX.jointMode(1); AX.jointMode(2); AX.jointMode(3);
  AX.jointMode(4); AX.jointMode(5); AX.jointMode(6);
  AX.jointMode(7); AX.jointMode(8); AX.jointMode(9);
  AX.jointMode(10); AX.jointMode(11); AX.jointMode(12);
  AX.jointMode(13); AX.jointMode(14); AX.jointMode(15);
  AX.jointMode(16); AX.jointMode(17); AX.jointMode(18);
  
 pinMode(in1, INPUT);
 pinMode(in2, INPUT);
 pinMode(in3, INPUT);
 pinMode(in4, INPUT);
 pinMode(in5, INPUT);
 delay(1000);
}

void loop() {
 bacoperintah();
  if(command == suruahmailak){mailak();}
  else if(command == suruahkamuko){kamuko(900, 10);}
  else if(command == suruahkabalakang){kabalakang(900, 10);}
  else if(command == suruahbelokkasuok){belokkasuok(900, 10);}
  else if(command == suruahbelokkakida){belokkakida(900, 10);}
  else if(command == suruahputakasuok){putakasuok(900, 10);}
  else if(command == suruahputakakida){putakakida(900, 10);}
  else if(command == suruahtembak){getout();}
  else if(command == suruahtagak){tagak(300, 20);}
  else tagak(300,200); 
}

void kamuko(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 65);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 65);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 65);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);     IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,65);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 65);     IK(servo5, servo4, servo6, kida, kancang, 5, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);        IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,65);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 65);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 60);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 65);        IK(servo14, servo13, servo15, suok, kancang, 5, 25, 65);
delay (tunggu);
}

void kabalakang(cons t unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);     IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 65);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 65);        IK(servo14, servo13, servo15, suok, kancang, 5, 25, 65);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);        IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,65);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 65);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,65);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 65);     IK(servo5, servo4, servo6, kida, kancang, 5, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 65);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 65);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 65);
delay (tunggu);
}

void belokkasuok(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, -1, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -1, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, -6, 25, 55);
IK(servo8, servo7, servo9, kida, kancang, 6, 25, 65);       IK(servo2, servo1, servo3, kida, kancang, 6, 25, 65);       IK(servo14, servo13, servo15, suok, kancang, 1, 25, 65);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -6, 25, 65);      IK(servo2, servo1, servo3, kida, kancang, -6, 25, 65);      IK(servo14, servo13, servo15, suok, kancang, -1, 25, 65);
IK(servo16, servo17, servo18, suok, kancang, 1, 25 , 55);   IK(servo11, servo10, servo12, suok, kancang, 1, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, 6, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -6, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -6, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, -1, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 1, 25 , 65);   IK(servo11, servo10, servo12, suok, kancang, 1, 25, 65);    IK(servo5, servo4, servo6, kida, kancang, 6, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 6, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 6, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, 1, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -1, 25 ,65);   IK(servo11, servo10, servo12, suok, kancang, -1, 25, 65);   IK(servo5, servo4, servo6, kida, kancang, -6, 25, 65);
delay (tunggu);
}

void belokkakida(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, -6, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -6, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, -1, 25, 55);
IK(servo8, servo7, servo9, kida, kancang, 1, 25, 65);       IK(servo2, servo1, servo3, kida, kancang, 1, 25, 65);       IK(servo14, servo13, servo15, suok, kancang, 6, 25, 65);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -1, 25, 65);      IK(servo2, servo1, servo3, kida, kancang, -1, 25, 65);      IK(servo14, servo13, servo15, suok, kancang, -6, 25, 65);
IK(servo16, servo17, servo18, suok, kancang, 6, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 6, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -1, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -1, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -1, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, -6, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 6, 25 ,65);    IK(servo11, servo10, servo12, suok, kancang, 6, 25, 65);    IK(servo5, servo4, servo6, kida, kancang, 1, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 1, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 1, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, 6, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -6, 25 ,65);   IK(servo11, servo10, servo12, suok, kancang, -6, 25, 65);   IK(servo5, servo4, servo6, kida, kancang, 1, 25, 65);
delay (tunggu);
}

void putakasuok(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 65);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 65);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 65);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,65);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 65);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 65);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,65);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 65);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 65);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 65);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 65);
delay (tunggu);
}

void putakakida(const unsigned int kancang, const unsigned int tunggu){
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,55);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 55);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 55);
delay(tunggu);
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 65);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 65);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 65);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,55);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 55);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 55);
delay (tunggu); 
IK(servo8, servo7, servo9, kida, kancang, 5, 25, 55);       IK(servo2, servo1, servo3, kida, kancang, 5, 25, 55);       IK(servo14, servo13, servo15, suok, kancang, -5, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, 5, 25 ,65);    IK(servo11, servo10, servo12, suok, kancang, 5, 25, 65);    IK(servo5, servo4, servo6, kida, kancang, -5, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 55);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 55);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 55);
IK(servo16, servo17, servo18, suok, kancang, -5, 25 ,65);   IK(servo11, servo10, servo12, suok, kancang, -5, 25, 65);   IK(servo5, servo4, servo6, kida, kancang, 5, 25, 65);
delay (tunggu);
IK(servo8, servo7, servo9, kida, kancang, -5, 25, 65);      IK(servo2, servo1, servo3, kida, kancang, -5, 25, 65);      IK(servo14, servo13, servo15, suok, kancang, 5, 25, 65);
delay (tunggu);
}

void tagak(const unsigned int kancang, const unsigned int tunggu){
IK(servo8, servo7, servo9, kida, kancang, 0 ,25, 55);      IK(servo2, servo1, servo3, kida, kancang, 0, 25, 55);        IK(servo5, servo4, servo6, kida, kancang, 0, 25, 55);
delay(tunggu);
IK(servo16, servo17, servo18, suok, kancang, 0, 25, 55);   IK(servo11, servo10, servo12, suok, kancang, 0, 25, 55);     IK(servo14, servo13, servo15, suok, kancang, 0, 25, 55);
}

void getout(){
  kamuko(900, 10);
  kamuko(900, 10);
  kamuko(900, 10);
  }

void mailak(){
  kabalakang(900, 10);
  kabalakang(900, 10);
  kabalakang(900, 10);
  kabalakang(900, 10);
  kabalakang(900, 10);
  kabalakang(900, 10);
  putakasuok(900, 10);
  putakasuok(900, 10);
  putakasuok(900, 10);
  putakasuok(900, 10);
  putakasuok(900, 10);
  putakasuok(900, 10);
  }

void IK(int ID1, int ID2, int ID3, int latakkaki, int spd, float x, float y, float z){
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
     
  AX.setPosition (ID1, gamamove, spd);
  AX.setPosition (ID2, alphamove, spd);
  AX.setPosition (ID3, betamove, spd);
}

void bacoperintah(){
  logic1 = digitalRead(in1);
  logic2 = digitalRead(in2);
  logic3 = digitalRead(in3);
  logic4 = digitalRead(in4);
  logic5 = digitalRead(in5);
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
