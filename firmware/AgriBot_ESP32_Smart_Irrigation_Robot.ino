/*
 AgriBot ESP32 Smart Irrigation Robot (Starter)
 NOTE:
 Replace Blynk credentials before uploading.
*/

#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "AgriBot"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[]="YOUR_WIFI";
char pass[]="YOUR_PASSWORD";

// Motor pins
const int IN1=27,IN2=26,IN3=25,IN4=33;
// Pump relay
const int PUMP=18;
// Soil
const int SOIL=34;
// Ultrasonic
const int TRIG=5,ECHO=19;

BlynkTimer timer;

enum Mode {MANUAL=0,AUTO_IRRIGATION=1,OBSTACLE=2};
volatile int mode=MANUAL;

void stopMotors(){
 digitalWrite(IN1,0);digitalWrite(IN2,0);
 digitalWrite(IN3,0);digitalWrite(IN4,0);
}
void forward(){
 digitalWrite(IN1,1);digitalWrite(IN2,0);
 digitalWrite(IN3,1);digitalWrite(IN4,0);
}
void backward(){
 digitalWrite(IN1,0);digitalWrite(IN2,1);
 digitalWrite(IN3,0);digitalWrite(IN4,1);
}
void left(){
 digitalWrite(IN1,0);digitalWrite(IN2,1);
 digitalWrite(IN3,1);digitalWrite(IN4,0);
}
void right(){
 digitalWrite(IN1,1);digitalWrite(IN2,0);
 digitalWrite(IN3,0);digitalWrite(IN4,1);
}

long distanceCM(){
 digitalWrite(TRIG,LOW); delayMicroseconds(2);
 digitalWrite(TRIG,HIGH); delayMicroseconds(10);
 digitalWrite(TRIG,LOW);
 long d=pulseIn(ECHO,HIGH,30000);
 if(d==0) return 999;
 return d/58;
}

int moisturePercent(){
 int raw=analogRead(SOIL);
 int pct=map(raw,4095,1800,0,100);
 return constrain(pct,0,100);
}

void autoTask(){
 int m=moisturePercent();
 Blynk.virtualWrite(V7,m);
 if(mode==AUTO_IRRIGATION){
   if(m<35){
      stopMotors();
      digitalWrite(PUMP,HIGH);
      delay(5000);
      digitalWrite(PUMP,LOW);
   }
 }
 if(mode==OBSTACLE){
    long d=distanceCM();
    Blynk.virtualWrite(V8,d);
    if(d<20){
      stopMotors();
      delay(200);
      right();
      delay(500);
    }else{
      forward();
    }
 }
}

BLYNK_WRITE(V0){ if(mode==MANUAL){ if(param.asInt()) forward(); else stopMotors();}}
BLYNK_WRITE(V1){ if(mode==MANUAL){ if(param.asInt()) backward(); else stopMotors();}}
BLYNK_WRITE(V2){ if(mode==MANUAL){ if(param.asInt()) left(); else stopMotors();}}
BLYNK_WRITE(V3){ if(mode==MANUAL){ if(param.asInt()) right(); else stopMotors();}}
BLYNK_WRITE(V4){ digitalWrite(PUMP,param.asInt());}
BLYNK_WRITE(V10){
 mode=(Mode)param.asInt();
 stopMotors();
}

void setup(){
 Serial.begin(115200);
 pinMode(IN1,OUTPUT); pinMode(IN2,OUTPUT);
 pinMode(IN3,OUTPUT); pinMode(IN4,OUTPUT);
 pinMode(PUMP,OUTPUT);
 pinMode(TRIG,OUTPUT);
 pinMode(ECHO,INPUT);
 digitalWrite(PUMP,LOW);
 stopMotors();

 Blynk.begin(BLYNK_AUTH_TOKEN,ssid,pass);
 timer.setInterval(1000L,autoTask);
}

void loop(){
 Blynk.run();
 timer.run();
}
