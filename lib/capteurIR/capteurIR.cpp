/*
* @fichier capteurIR.cpp
* @auteur Leopold & Kilian
* @résumé Implementation de la fonction detectant la distance etre le robot et le rack de canette 
* @détails Il utilise le initTimer3 pour faire une moyenne
* @détails Exemple utilisation 
        float distanceVoulue = 10;
        if(distanceRack(distanceVoulue) == 1)
        {
            Serial.println("arrêt");
        }     
*/
#include "capteurIR.h"

volatile int compteurCapteur = 0;
float sum = 0;
int nbreEchantillon = 0;
float tabDistance[10];

void initCapteurIR()
{
  initTimer2();
  pinMode(sensor1, INPUT);
  for(int i = 0; i < 10; i++)
  {
    tabDistance[i] = 0;
  }
}

/*
* @résumé 
* @param distance a partir de laquelle on veut un arret du robot
* @details Cette fonction lis la distance entre le robot et le rack de canettes
* @details Utilise le timer3 pour fair ela moyenne de la distance lu par le capteur
* @return true si la distance est atteinte et le robot doit s'arreter, false sinon.
*/

bool distanceRack(float distanceVoulue)
{
  float distance = 0; 
  int nbreAttendue = 10;
  if(compteurCapteur >=  10)
  {
    compteurCapteur = 0;
    float volts1 = analogRead(sensor1)*0.0048828125;
    //float volts2  =analogRead(sensor2)*0.0048828125;
    //float volts = volts1 + volts2;
    sum = sum + volts1;
    nbreEchantillon++;
  }
  if(nbreEchantillon >= nbreAttendue)
  {
    float moy = (sum / nbreAttendue);
    distance = 30*pow(moy, -1.173);
    nbreEchantillon = 0;
    sum = 0;
    //Serial.print("Distance:");
    //Serial.println(distance);

    if(distance <= distanceVoulue)
    {
      return true;  //arrêt nécessaire
    }
  }
  return false; //Avance
}

float distanceCapteur()
{
  float distance = 0; 
  int nbreAttendue = 10;
//  if(compteurCapteur >=  10)
//  {
    compteurCapteur = 0;
    float volts1 = analogRead(sensor1)*0.0048828125;
    //float volts2  =analogRead(sensor2)*0.0048828125;
    //float volts = volts1 + volts2;
    
    //nbreEchantillon++;
    tabDistance[nbreEchantillon++] = volts1;
   // float moy = 0;
  /*  for(int i = 0; i < nbreAttendue; i++)
    {
      moy += tabDistance[i];
    }*/
  //  moy = moy / nbreAttendue;
    distance = 30*pow(volts1, -1.173);
 /*   if(nbreEchantillon >= nbreAttendue)
    {
      nbreEchantillon = 0;
    }*/
   
//  }

  
  return distance;
}
