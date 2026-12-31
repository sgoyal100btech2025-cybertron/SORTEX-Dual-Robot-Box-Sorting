// EXPERIMENTAL: simulator calibration required. R2 pin map unverified.
const float START_X=-875,START_Y=25,START_HEADING=0;
#include <Wire.h>
#include <Servo.h>
const int FL_PWM=4,FL_IN1=22,FL_IN2=23,FR_PWM=5,FR_IN1=24,FR_IN2=25;
const int RL_PWM=6,RL_IN1=26,RL_IN2=27,RR_PWM=7,RR_IN1=28,RR_IN2=29;
const int FL_ENC_A=2,FL_ENC_B=30,FR_ENC_A=3,FR_ENC_B=31;
const int RL_ENC_A=18,RL_ENC_B=32,RR_ENC_A=19,RR_ENC_B=33;
const int TRIG=34,ECHO=35,VIS_CS=53,VIS_CLK=52,VIS_DATA=50,CLAW_IR=37;
const int LIFT_SERVO=9,ROLL_SERVO=10,GRIP_SERVO=11;
volatile long ticksFL=0,ticksFR=0,ticksRL=0,ticksRR=0;
Servo lift,roll,grip;
byte image[12][16][3];
enum Colour{UNKNOWN,RED,BLUE,BLACK,PLAIN};
float gyroOffset=0,robotX=START_X,robotY=START_Y,heading=START_HEADING;
void motor(int pwm,int a,int b,int s){s=constrain(s,-255,255);digitalWrite(a,s>0?HIGH:LOW);digitalWrite(b,s<0?HIGH:LOW);analogWrite(pwm,abs(s));}
void drive(int l,int r){motor(FL_PWM,FL_IN1,FL_IN2,l);motor(RL_PWM,RL_IN1,RL_IN2,l);motor(FR_PWM,FR_IN1,FR_IN2,r);motor(RR_PWM,RR_IN1,RR_IN2,r);}
void stopRobot(){drive(0,0);}
void forward(int s){drive(s,s);}
void backward(int s){drive(-s,-s);}
void turnLeft(int s){drive(-s,s);}
void turnRight(int s){drive(s,-s);}
void onTickFL(){ticksFL+=digitalRead(FL_ENC_B)==LOW?1:-1;}
void onTickFR(){ticksFR+=digitalRead(FR_ENC_B)==LOW?1:-1;}
void onTickRL(){ticksRL+=digitalRead(RL_ENC_B)==LOW?1:-1;}
void onTickRR(){ticksRR+=digitalRead(RR_ENC_B)==LOW?1:-1;}
void resetEncoder(){noInterrupts();ticksFL=ticksFR=ticksRL=ticksRR=0;interrupts();}
float averageDistance(){noInterrupts();long a=ticksFL,b=ticksFR,c=ticksRL,d=ticksRR;interrupts();return (labs(a)+labs(b)+labs(c)+labs(d))*0.25f*0.873f;}
int readProximity(){digitalWrite(TRIG,LOW);delayMicroseconds(2);digitalWrite(TRIG,HIGH);delayMicroseconds(10);digitalWrite(TRIG,LOW);unsigned long t=pulseIn(ECHO,HIGH,25000);return t?int(t*0.343f/2):1000;}
byte cameraByte(){byte v=0;for(int i=0;i<8;i++){digitalWrite(VIS_CLK,HIGH);v=(v<<1)|(digitalRead(VIS_DATA)?1:0);digitalWrite(VIS_CLK,LOW);}return v;}
void readVision(){digitalWrite(VIS_CS,LOW);digitalWrite(VIS_CLK,LOW);for(int y=0;y<12;y++)for(int x=0;x<16;x++)for(int k=0;k<3;k++)image[y][x][k]=cameraByte();digitalWrite(VIS_CS,HIGH);}
Colour identifyColour(){long r=0,g=0,b=0;for(int y=4;y<=7;y++)for(int x=5;x<=10;x++){r+=image[y][x][0];g+=image[y][x][1];b+=image[y][x][2];}float R=r/24.0f,G=g/24.0f,B=b/24.0f;Serial.print("RGB ");Serial.print(R);Serial.print(',');Serial.print(G);Serial.print(',');Serial.println(B);if(R<35&&G<35&&B<35)return BLACK;if(R>G*1.35&&R>B*1.35)return RED;if(B>R*1.35&&B>G*1.15)return BLUE;if(R>100&&G>100&&B>100)return PLAIN;return UNKNOWN;}
bool boxDetected(){return digitalRead(CLAW_IR)==LOW;}
void openClaw(){grip.write(0);delay(250);}
void closeClaw(){grip.write(180);delay(300);}
void liftBox(){lift.write(180);delay(500);}
void lowerBox(){lift.write(0);delay(500);}
bool pickBox(){openClaw();lowerBox();closeClaw();if(!boxDetected()){openClaw();return false;}liftBox();return true;}
void releaseBox(){lowerBox();openClaw();}
float gyroRaw(){Wire.beginTransmission(0x68);Wire.write(0x47);if(Wire.endTransmission(false)!=0)return 0;Wire.requestFrom(0x68,2);if(Wire.available()<2)return 0;int16_t v=(int16_t)((Wire.read()<<8)|Wire.read());return v/131.0f;}
void calibrateGyro(){float s=0;for(int i=0;i<150;i++){s+=gyroRaw();delay(5);}gyroOffset=s/150;}
float norm(float a){while(a>180)a-=360;while(a<=-180)a+=360;return a;}
bool face(float target){float angle=norm(target-heading);if(fabs(angle)<2)return true;float done=0;unsigned long start=millis(),last=start;if(angle>0)turnLeft(75);else turnRight(75);while(done<fabs(angle)){unsigned long now=millis();done+=fabs(gyroRaw()-gyroOffset)*(now-last)/1000.0f;last=now;if(now-start>4000){stopRobot();return false;}delay(5);}stopRobot();heading=norm(heading+angle);return true;}
bool moveDistance(float mm){if(mm<=0)return false;resetEncoder();forward(110);unsigned long start=millis();bool ok=true;while(averageDistance()<mm){if(millis()-start>8500){ok=false;break;}int d=readProximity();if(d>0&&d<75){ok=false;break;}delay(10);}stopRobot();float travelled=averageDistance();robotX+=cos(heading*PI/180)*travelled;robotY+=sin(heading*PI/180)*travelled;Serial.print("Travelled ");Serial.println(travelled);return ok&&travelled>=mm-3;}
bool moveTo(float x,float y){float dx=x-robotX,dy=y-robotY;float d=sqrt(dx*dx+dy*dy);if(d<8)return true;return face(atan2(dy,dx)*180/PI)&&moveDistance(d);}
Colour scanBox(int &angle){for(int a=0;a<=180;a+=30){roll.write(a);delay(350);readVision();Colour c=identifyColour();if(c==RED||c==BLUE||c==BLACK){angle=a;return c;}}angle=-1;return UNKNOWN;}
void setup(){Serial.begin(115200);Serial2.begin(115200);int p[]={FL_PWM,FL_IN1,FL_IN2,FR_PWM,FR_IN1,FR_IN2,RL_PWM,RL_IN1,RL_IN2,RR_PWM,RR_IN1,RR_IN2};for(int i=0;i<12;i++)pinMode(p[i],OUTPUT);int e[]={FL_ENC_A,FL_ENC_B,FR_ENC_A,FR_ENC_B,RL_ENC_A,RL_ENC_B,RR_ENC_A,RR_ENC_B};for(int i=0;i<8;i++)pinMode(e[i],INPUT_PULLUP);attachInterrupt(digitalPinToInterrupt(FL_ENC_A),onTickFL,RISING);attachInterrupt(digitalPinToInterrupt(FR_ENC_A),onTickFR,RISING);attachInterrupt(digitalPinToInterrupt(RL_ENC_A),onTickRL,RISING);attachInterrupt(digitalPinToInterrupt(RR_ENC_A),onTickRR,RISING);pinMode(TRIG,OUTPUT);pinMode(ECHO,INPUT);pinMode(VIS_CS,OUTPUT);pinMode(VIS_CLK,OUTPUT);pinMode(VIS_DATA,INPUT);digitalWrite(VIS_CS,HIGH);digitalWrite(VIS_CLK,LOW);pinMode(CLAW_IR,INPUT);lift.attach(LIFT_SERVO);roll.attach(ROLL_SERVO);grip.attach(GRIP_SERVO);lift.write(180);roll.write(90);grip.write(0);Wire.begin();Wire.beginTransmission(0x68);Wire.write(0x6B);Wire.write(0);Wire.endTransmission();delay(100);calibrateGyro();stopRobot();Serial.println("Robot ready");}
const float bx[7]={-975,-875,-775,-675,-875,-775,-675};
const float by[7]={425,425,425,425,-425,-425,-425};
void loop(){static bool done=false;if(done){stopRobot();return;}done=true;for(int i=0;i<7;i++){Serial.print("R1 box ");Serial.println(i+1);if(!moveTo(-700,0)||!moveTo(bx[i],by[i]>0?220:-220)||!face(by[i]>0?90:-90)||!pickBox()){Serial.println("R1 approach/pickup failed");break;}int angle=-1;Colour c=scanBox(angle);if(c==BLACK){releaseBox();continue;}if(c!=RED&&c!=BLUE){Serial.println("Unknown colour");break;}if(!moveTo(-350,0)||!moveTo(-205,0)||!face(0)){Serial.println("Transfer route failed");break;}roll.write(angle);delay(350);releaseBox();resetEncoder();backward(70);delay(300);stopRobot();robotX-=averageDistance();Serial2.println("BOX_ready");Serial.println("R1 transfer released");}stopRobot();}
