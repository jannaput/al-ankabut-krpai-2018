#include <Arduino.h>

const float AXPOS_PER_DEG = 512.0f/180.0f;
const float mirana = 7.65f;
const float luna = 10.0f;

float kakiPos[4][2] = {{4.25f, 4.25f}, {4.25f, 4.25f}, {4.25f, 4.25f}, {4.25f, 4.25f}};

float statKakiPos[4][2] = {{4.25f, 4.25f}, {-4.25f, 4.25f}, {4.25f, -4.25f}, {-4.25f, -4.25f}};
float dinKakiPos[4][2] = {{4.25f, 4.25f}, {-4.25f, 4.25f}, {4.25f, -4.25f}, {-4.25f, -4.25f}};
float rotKakiPos[4][2];
float statKakiEA[4][3] = { 0 };
float dinKakiEA[4][3] = { 0 };
float joinDeg[4][3] = {0};
float joinDegVal[4][3] = {0};
float lastJoinDegVal[4][3] = {{612, 412, 412}, {412, 612, 612}, {612, 412, 412}, {412, 612, 612}};

float leherDeg = 0.0f;

int stat = IDL;

void ik(const int &k, const float &x, const float &y, const float &z){
  float ax, ay, az;
  if(k==2 || k==4){ax=-x;}
  else{ax=x;}
  ay=y;
  az=z;
  
  float rxy;
  float rxyz;
  rxy = sqrt(ax*ax+ay*ay);
  rxyz = sqrt(rxy*rxy+az*az);
  
  joinDeg[k][0] = 90.0f + (atan(ay/ax)*180.0f/PI);
      
  float btemp;
  btemp = 90.0f - (acos(rxy/rxyz)*180.0f/PI);
  float btemp2;
  btemp2 = acos((mirana*mirana+rxyz*rxyz-luna*luna)/(2.0f*mirana*rxyz))*180.0f/PI;
  joinDeg[k][1] = btemp+btemp2;
  
  joinDeg[k][2] = acos((mirana*mirana+luna*luna-rxyz*rxyz)/(2*mirana*luna))*180.0f/PI;

  if(k==0){
    joinDegVal[k][0] = 768-(joinDeg[k][0]*AXPOS_PER_DEG);
    joinDegVal[k][1] = 768-(joinDeg[k][1]*AXPOS_PER_DEG);
    joinDegVal[k][2] = 256+(joinDeg[k][2]*AXPOS_PER_DEG);
  }else if(k==1){
    joinDegVal[k][0] = 768-(joinDeg[k][0]*AXPOS_PER_DEG);
    joinDegVal[k][1] = 256+(joinDeg[k][1]*AXPOS_PER_DEG);
    joinDegVal[k][2] = 768-(joinDeg[k][2]*AXPOS_PER_DEG);
  }else if(k==2){
    joinDegVal[k][0] = 256+(joinDeg[k][0]*AXPOS_PER_DEG);
    joinDegVal[k][1] = 768-(joinDeg[k][1]*AXPOS_PER_DEG);
    joinDegVal[k][2] = 256+(joinDeg[k][2]*AXPOS_PER_DEG);
  }else if(k==3){
    joinDegVal[k][0] = 768-(joinDeg[k][0]*AXPOS_PER_DEG);
    joinDegVal[k][1] = 256+(joinDeg[k][1]*AXPOS_PER_DEG);
    joinDegVal[k][2] = 768-(joinDeg[k][2]*AXPOS_PER_DEG);
  }
}

void setStatKakiEA(const int &hadap, const float &l, const float &x1, const float &y1, const float &z1,
  const float &x2, const float &y2, const float &z2,
  const float &x3, const float &y3, const float &z3,
  const float &x4, const float &y4, const float &z4){
  if (hadap == 1){
    if (l==0.0f){
      statKakiEA[0][0] = x1;  statKakiEA[0][1] = y1;  statKakiEA[0][2] = z1;
      statKakiEA[1][0] = x2;  statKakiEA[1][1] = y2;  statKakiEA[1][2] = z2;
      statKakiEA[2][0] = x3;  statKakiEA[2][1] = y3;  statKakiEA[2][2] = z3;
      statKakiEA[3][0] = x4;  statKakiEA[3][1] = y4;  statKakiEA[3][2] = z4;
    }
    else if (l==-90.0f){
      statKakiEA[0][0] = x2;  statKakiEA[0][1] = y2;  statKakiEA[0][2] = z2;
      statKakiEA[1][0] = x4;  statKakiEA[1][1] = y4;  statKakiEA[1][2] = z4;
      statKakiEA[2][0] = x1;  statKakiEA[2][1] = y1;  statKakiEA[2][2] = z1;
      statKakiEA[3][0] = x3;  statKakiEA[3][1] = y3;  statKakiEA[3][2] = z3;
    }
    else if (l==90.0f){
      statKakiEA[0][0] = x3;  statKakiEA[0][1] = y3;  statKakiEA[0][2] = z3;
      statKakiEA[1][0] = x1;  statKakiEA[1][1] = y1;  statKakiEA[1][2] = z1;
      statKakiEA[2][0] = x4;  statKakiEA[2][1] = y4;  statKakiEA[2][2] = z4;
      statKakiEA[3][0] = x2;  statKakiEA[3][1] = y2;  statKakiEA[3][2] = z2;
    }
  }
  else{
    if (l == 0.0f){
      statKakiEA[0][0] = x4;  statKakiEA[0][1] = y4;  statKakiEA[0][2] = z4;
      statKakiEA[1][0] = x3;  statKakiEA[1][1] = y3;  statKakiEA[1][2] = z3;
      statKakiEA[2][0] = x2;  statKakiEA[2][1] = y2;  statKakiEA[2][2] = z2;
      statKakiEA[3][0] = x1;  statKakiEA[3][1] = y1;  statKakiEA[3][2] = z1;
    }
    else if (l == -90.0f){
      statKakiEA[0][0] = x3;  statKakiEA[0][1] = y3;  statKakiEA[0][2] = z3;
      statKakiEA[1][0] = x1;  statKakiEA[1][1] = y1;  statKakiEA[1][2] = z1;
      statKakiEA[2][0] = x4;  statKakiEA[2][1] = y4;  statKakiEA[2][2] = z4;
      statKakiEA[3][0] = x2;  statKakiEA[3][1] = y2;  statKakiEA[3][2] = z2;
    }
    else if (l == 90.0f){
      statKakiEA[0][0] = x2;  statKakiEA[0][1] = y2;  statKakiEA[0][2] = z2;
      statKakiEA[1][0] = x4;  statKakiEA[1][1] = y4;  statKakiEA[1][2] = z4;
      statKakiEA[2][0] = x1;  statKakiEA[2][1] = y1;  statKakiEA[2][2] = z1;
      statKakiEA[3][0] = x3;  statKakiEA[3][1] = y3;  statKakiEA[3][2] = z3;
    }
  }

  for (int c = 0; c < 4; c++){
    float x = statKakiPos[c][0];
    float y = statKakiPos[c][1];
    rotKakiPos[c][0] = x*cos(-l*3.14159265359 / 180.0) - y*sin(-l*3.14159265359 / 180.0);
    rotKakiPos[c][1] = x*sin(-l*3.14159265359 / 180.0) + y*cos(-l*3.14159265359 / 180.0);
  }

  for (int c = 0; c < 4; c++){
    if (hadap == 1){
      float x = statKakiEA[c][0] - rotKakiPos[c][0];
      float y = statKakiEA[c][1] - rotKakiPos[c][1];
      dinKakiEA[c][0] = x*cos(l*3.14159265359 / 180.0) - y*sin(l*3.14159265359 / 180.0);
      dinKakiEA[c][1] = x*sin(l*3.14159265359 / 180.0) + y*cos(l*3.14159265359 / 180.0);
      dinKakiEA[c][2] = statKakiEA[c][2];
    }
    else{
      float x = statKakiEA[c][0] - rotKakiPos[3-c][0];
      float y = statKakiEA[c][1] - rotKakiPos[3-c][1];
      dinKakiEA[c][0] = x*cos((180.0+l)*3.14159265359 / 180.0) - y*sin((180.0+l)*3.14159265359 / 180.0);
      dinKakiEA[c][1] = x*sin((180.0+l)*3.14159265359 / 180.0) + y*cos((180.0+l)*3.14159265359 / 180.0);
      dinKakiEA[c][2] = statKakiEA[c][2];
    }
  }

  for(int c=0; c<4; c++){   
    ik(c, dinKakiEA[c][0], dinKakiEA[c][1], dinKakiEA[c][2]); 
  }
}


