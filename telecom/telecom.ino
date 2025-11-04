#include <SPI.h>
#include <nRF24L01.h> //Remember to isntall this bibrry: http://www.electronoobs.com/engarduino_NRF24_lib.php
#include <RF24.h>

const uint64_t my_radio_pipe = 0xE8E8F0F0E1LL; //Remember that this code should be the same for the receiver

RF24 radio(9, 10);  //Set CE and CSN pins


int pinBouton;
boolean etatAllumage;
int cfstop;
int f;

// The sizeof this struct should not exceed 32 bytes
struct Data_to_be_sent {
  byte ch1;
  byte ch2;
  byte ch3;
  byte ch4;
  
};

//Create a variable with the structure above and name it sent_data
Data_to_be_sent sent_data;


void setup()
{
  etatAllumage=0;
  pinMode(pinBouton, INPUT); 

  cfstop = 2;
  pinMode(cfstop, INPUT);
  pinBouton = 4;
  
  Serial.begin(115200);


  
  radio.begin();
  radio.setAutoAck(false);
  radio.setPALevel(RF24_PA_MAX);
  radio.setChannel (120);
  radio.setDataRate(RF24_250KBPS);
  radio.openWritingPipe(my_radio_pipe);

  //Reset each channel value
  sent_data.ch1 = 90;
  sent_data.ch2 = 127;
  sent_data.ch3 = 0;
  sent_data.ch4 = 0;
  
}

void loop()
{
boolean etatPinBouton = digitalRead(pinBouton);

  if (etatPinBouton)//si bouton appuyé (donc le pin indique 0 car il est en mode INPUT_PULLUP)
  {
    if (etatAllumage) //si etatAllumage à 1
    {
      etatAllumage=0; //on le passe à 0
    }
    else //sinon
    {
      etatAllumage=1; //on le passe à 1
    }
//  delay(200);
  }
  /*If your channel is reversed, just swap 0 to 255 by 255 to 0 below
  EXAMPLE:
  Normal:    data.ch1 = map( analogRead(A0), 0, 1024, 0, 255);
  Reversed:  data.ch1 = map( analogRead(A0), 0, 1024, 255, 0);  */
  
  sent_data.ch1 = map( analogRead(A0), 0, 1024, 0, 180);
  sent_data.ch2 = map( analogRead(A1), 0, 1024, 0, 255);
  sent_data.ch3 = digitalRead(cfstop);
  sent_data.ch4 = etatAllumage;
  

  radio.write(&sent_data, sizeof(Data_to_be_sent));
}
