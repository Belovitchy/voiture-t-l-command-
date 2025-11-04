#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>  //To create PWM signals we need this lybrary

const uint64_t pipeIn = 0xE8E8F0F0E1LL;     //Remember that this code is the same as in the transmitter
RF24 radio(9, 10);  //CSN and CE pins

double angle_rad = PI/180.0;
double angle_deg = 180.0/PI;
double servo;
double x;
double y;
int vitesse = 5;
int sens = 7;
int frein = 2;
int fstop = 11;
Servo servo_servo;
int pinLed = 4;
int fs;



// The sizeof this struct should not exceed 32 bytes
struct Received_data {
  byte ch1;
  byte ch2;
  byte ch3;
  byte ch4;
  
};

Received_data received_data;

int ch1_value = 0;
int ch2_value = 0;
int ch3_value = 0;
int ch4_value = 0;



void reset_the_Data() 
{
  // 'safe' values to use when NO radio input is detected
  received_data.ch1 = 90;      //Throttle (channel 1) to 0
  received_data.ch2 = 127;
  received_data.ch3 = 0;
  received_data.ch4 = 0;
  
}

void setup()
{
  Serial.begin(115200);
  servo = 3;
  pinMode(servo,OUTPUT);
  pinMode(pinLed, OUTPUT);
  pinMode(fstop,OUTPUT);
  pinMode(vitesse,OUTPUT);
  pinMode(sens,OUTPUT);
  pinMode(frein,OUTPUT );
  pinMode(pinLed,OUTPUT );
  pinMode(fstop,OUTPUT );
      
    servo_servo.attach(servo); 
  //We reset the received values
  reset_the_Data();

  //Once again, begin and radio configuration
  radio.begin();
  radio.setAutoAck(false);
  radio.setPALevel(RF24_PA_MAX);
  radio.setChannel (120);
  radio.setDataRate(RF24_250KBPS);  
  radio.openReadingPipe(1,pipeIn);
  
  //We start the radio comunication
  radio.startListening();

}

 /**************************************************/

unsigned long lastRecvTime = 0;

//We create the function that will read the data each certain time
void receive_the_data()
{
  while ( radio.available() ) {
  radio.read(&received_data, sizeof(Received_data));
  lastRecvTime = millis(); //Here we receive the data
}
}

/**************************************************/

void loop()
{
  //Receive the radio data
  receive_the_data();

//////////This small if will reset the data if signal is lost for 1 sec.
/////////////////////////////////////////////////////////////////////////
  unsigned long now = millis();
  if ( now - lastRecvTime > 1000 ) {
    // signal lost?
    reset_the_Data();
    //Go up and change the initial values if you want depending on
    //your aplications. Put 0 for throttle in case of drones so it won't
    //fly away
  } 

  fs = received_data.ch3;
if (received_data.ch4) //on teste si etatAllumage est à 1
  {
    digitalWrite(pinLed, HIGH);//on allume la LED
  }
  else //sinon
  {
    digitalWrite(pinLed, LOW); //on éteint la LED
  }


if (fs==HIGH)//test si bouton appuyé
  {
    digitalWrite(fstop,HIGH); //led1 éteinte
    
  }
  if (fs==LOW)//test si bouton levé
  {
    
    digitalWrite(fstop,LOW); //led2 éteinte
  }



y = map(received_data.ch2, 0, 255, 0, 1024);

 
    
    if(((y) > (500)) && ((y) < (530))){
        digitalWrite(sens,0);
        digitalWrite(frein,0);
        analogWrite(vitesse,0);
    }else{
        if((y) < (500)){
            digitalWrite(sens,1);
            digitalWrite(frein,0);
            analogWrite(vitesse,((-0.51) * (y)) + (255));
        }else{
            digitalWrite(sens,0);
            digitalWrite(frein,0);
            analogWrite(vitesse,((0.49809) * (y)) - (255));
        }
    }
    servo_servo.write(received_data.ch1); // write to servo
    
 }    
