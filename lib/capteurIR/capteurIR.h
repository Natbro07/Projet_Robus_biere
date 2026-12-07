/*
* @fichier capteurIR.h
* @auteur Leoppold & Kilian
* @résumé Déclaration des fonctions pour le capteur IR 
*/
#include <stdio.h>
#include <Arduino.h>
#include "timer2.h"

// Define model and input pin:
#define sensor1 A0 
#define sensor2 A1 

//fonction 
bool distanceRack(float distanceVoulue);
float distanceCapteur();
void initCapteurIR();