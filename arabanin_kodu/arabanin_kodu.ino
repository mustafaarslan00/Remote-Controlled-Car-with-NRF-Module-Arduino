#include <RF24.h>
#include <RF24_config.h>
#include <nRF24L01.h>
#include <printf.h>

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define CE_PIN   9
#define CSN_PIN 10
const uint64_t pipeOut = 0xE8E8F0F0E1LL;
RF24 radio(CE_PIN, CSN_PIN); 
int data[2];
const int Motor1_Sol = 4;//direksiyon motoru
const int Motor1_Sag = 2;
const int Motor1_PWM = 3;

const int Motor2_Ileri = 7;//ileri geri motorları
const int Motor2_Geri = 6;
const int Motor2_PWM = 5; 
void setup()   
{
   pinMode(Motor1_Sol,OUTPUT);
  pinMode(Motor1_Sag,OUTPUT);
  pinMode(Motor1_PWM,OUTPUT);
  pinMode(Motor2_Ileri,OUTPUT);
  pinMode(Motor2_Geri,OUTPUT);
  pinMode(Motor2_PWM,OUTPUT);
  Serial.begin(9600);
  radio.begin();
  radio.openReadingPipe(1,pipeOut);
  radio.startListening();
}


void loop() {
  if ( radio.available() ) //sinyal algılarsa
  {
    int y = data[1];
    int x = data[0];
    radio.read(&data, sizeof(data) ); 
    if(y >= 400 && y <= 600) { //kapalı
      digitalWrite(Motor1_Sol,LOW);
      digitalWrite(Motor1_Sag,LOW);
      analogWrite(Motor1_PWM,0);
      digitalWrite(Motor2_Ileri,LOW);
      digitalWrite(Motor2_Geri,LOW);
      analogWrite(Motor2_PWM,0);
    }
    if(y >= 0 && y <= 450) { //ileri gitme
      digitalWrite(Motor2_Ileri,HIGH);
      digitalWrite(Motor2_Geri,LOW);
      analogWrite(Motor2_PWM,255);
    }
    if(y >= 800 && y <= 1023) { //geri gitme
      digitalWrite(Motor2_Ileri,LOW);
      digitalWrite(Motor2_Geri,HIGH);
      analogWrite(Motor2_PWM,255);
    }
    if(x >= 0 && x <= 450) { //sağa dönme
      digitalWrite(Motor1_Sol,LOW);
      digitalWrite(Motor1_Sag,HIGH);
      analogWrite(Motor1_PWM,255);
    }
    if(x >= 600 && x <= 1023) { //sola dönme
      digitalWrite(Motor1_Sol,HIGH);
      digitalWrite(Motor1_Sag,LOW);
      analogWrite(Motor1_PWM,255);
    }
    if((y >= 0 && y <= 450) && (x >= 0 && x <= 450)) { //ileri giderken sağa dönme
      digitalWrite(Motor1_Sol,LOW);
      digitalWrite(Motor1_Sag,HIGH);
      analogWrite(Motor1_PWM,255);
      digitalWrite(Motor2_Ileri,HIGH);
      digitalWrite(Motor2_Geri,LOW);
      analogWrite(Motor2_PWM,255);
    }
    if((y >= 0 && y <= 450) && (x >= 600 && x <= 1023)) { //ileri giderken sola dönme
      digitalWrite(Motor1_Sol,HIGH);
      digitalWrite(Motor1_Sag,LOW);
      analogWrite(Motor1_PWM,255);
      digitalWrite(Motor2_Ileri,HIGH);
      digitalWrite(Motor2_Geri,LOW);
      analogWrite(Motor2_PWM,255);
    }
    if((y >= 800 && y <= 1023) && (x >= 0 && x <= 450)) { //geri giderken sağa dönme
      digitalWrite(Motor1_Sol,LOW);
      digitalWrite(Motor1_Sag,HIGH);
      analogWrite(Motor1_PWM,255);
      digitalWrite(Motor2_Ileri,LOW);
      digitalWrite(Motor2_Geri,HIGH);
      analogWrite(Motor2_PWM,255);
    }
    if((y >= 800 && y <= 1023) && (x >= 600 && x <= 1023)) { //geri giderken sola dönme
      digitalWrite(Motor1_Sol,HIGH);
      digitalWrite(Motor1_Sag,LOW);
      analogWrite(Motor1_PWM,255);
      digitalWrite(Motor2_Ileri,LOW);
      digitalWrite(Motor2_Geri,HIGH);
      analogWrite(Motor2_PWM,255);
    }
  }
}
