/*
Projet: Robot bière
Equipe: les 17 neurones - P17
Auteurs: Charles-Antoine Gagnon, Olivier Grant, Kilian Renard-Angebault, Mathys Pelletier, Maxime Bélanger, Natthan Poulin et Mathieu Goulet
Date: 17 novembre 2026
*/

#include "WirelessCommand.h"
#include <LibRobus.h>
#include "SuiveurLigne.h"
#include "Mouvement.h"
#include "capteurIR.h"
#include "Pince.h"
#define VITESSE_ROBOT 0.3
#define DISTANCE_SUP_CANNETTE 0.07
#define DISTANCE_RECULE_CANETTE -0.07
#define DISTANCE_PRENDRE_CANETTE -0.12
#define DISTANCE_DROP_CANETTE 0.13
#define DISTANCE_CANETTE 20
#define NB_ECHANTILLON_CANETTE 30
#define ANGLE_ECHANTILLON_CANETTE 1
#define ANGLE_AJUSTEMENT_CAN 8
#define DISTANCE_OUVREUR_CANETTE -0.14
#define TEMPS_ATTENTE_OUVREUR 8000


float tabDistanceCanette[NB_ECHANTILLON_CANETTE][2];
cmdEsp commandeEsp = AUCUNE_COMMANDE;
volatile int compteurAvance2s = 0;


void avancerACannette(cmdEsp cmd);
void revenirALouvreur(cmdEsp cmd);
int getAngleCanette();


void setup() 
{
  init_suiveurLigne();
  init_pince();
  BoardInit();
  initWirelessCommand();
  initCapteurIR();
  Serial.begin(9600);
  Serial.println("Initialisation du robot bière");
  UCSR2B &= ~(1 << TXEN2);  // RX2 seulement, la pin 16 n'est plus à 5V
  relacheCan();
}
void loop() 
{
  commandeEsp = lireCommandeSansFil();
  
  if((commandeEsp >= DEMANDE_COCA_COLA) && (commandeEsp <= DEMANDE_PEACE_TEA))
  {
      avancerACannette(commandeEsp);
      revenirALouvreur(commandeEsp);
  }
  commandeEsp = AUCUNE_COMMANDE;

}
void avancerACannette(cmdEsp cmd)
{
  while(!vois3Lignes()) //il se rend jusqu'à l'ouvreur de canette
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  arret();
  avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);
  tourner_deg(90,VITESSE_ROBOT);

  while(!vois3Lignes())//il se rend jusqu'à l'intersection des 3 canettes
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  arret();
  avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);
  arret();
  switch(cmd)
  {
    case DEMANDE_COCA_COLA:
      tourner_deg(90,VITESSE_ROBOT);
      break;
    case DEMANDE_MINUTE_MAID:
      tourner_deg(-90,VITESSE_ROBOT);
      break;
    case DEMANDE_PEACE_TEA:
      break;
    default:
      break;        
  }
  while(!vois3Lignes())//il arrête à la canette
  {
    suiveurLigne(VITESSE_ROBOT);
  }
 
  arret();
  avance_m(DISTANCE_RECULE_CANETTE,VITESSE_ROBOT);
  tourner_deg(170,VITESSE_ROBOT);

  for(int i = 0; i<NB_ECHANTILLON_CANETTE;i++)
  {
    tourner_deg(ANGLE_ECHANTILLON_CANETTE,VITESSE_ROBOT);
   
    tabDistanceCanette[i][0] = distanceCapteur();
    tabDistanceCanette[i][1] = i;
 
     // arret();
    //  break;
    

    
  
  }
  
  tourner_deg(-((NB_ECHANTILLON_CANETTE*ANGLE_ECHANTILLON_CANETTE)-getAngleCanette()-ANGLE_AJUSTEMENT_CAN),VITESSE_ROBOT);

  avance_m(DISTANCE_PRENDRE_CANETTE,VITESSE_ROBOT);
  prendCan();
  tourner_deg(40,VITESSE_ROBOT);
  switch(cmd)
  {
    case DEMANDE_COCA_COLA:
      avance_m(0.12,VITESSE_ROBOT);
      while(!voitLigne(PIN_CENTRE)&&!voitLigne(PIN_GAUCHE)&&!voitLigne(PIN_DROITE)) //il se rend jusqu'à une ligne
      {
        avance_droit(VITESSE_ROBOT);
      }
      break;
    case DEMANDE_MINUTE_MAID:
      avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);
      tourner_deg(-40,VITESSE_ROBOT);
      while(!voitLigne(PIN_CENTRE)&&!voitLigne(PIN_GAUCHE)&&!voitLigne(PIN_DROITE)) //il se rend jusqu'à une ligne
      {
        avance_droit(VITESSE_ROBOT);
      }
      break;  
    case DEMANDE_PEACE_TEA:
      avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);
      tourner_deg(-40,VITESSE_ROBOT);
      while(!voitLigne(PIN_CENTRE)&&!voitLigne(PIN_GAUCHE)&&!voitLigne(PIN_DROITE)) //il se rend jusqu'à une ligne
      {
        avance_droit(VITESSE_ROBOT);
      }
      break;
    
    default:
      break;
  }

 // avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);
  
}
void revenirALouvreur(cmdEsp cmd)
{
  while(!vois3Lignes()) //il se rend jusqu'à l'ouvreur de canette
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  arret();
  avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);

  switch (cmd)
  {
    case DEMANDE_COCA_COLA:
      tourner_deg(-90,VITESSE_ROBOT);
      break;
    case DEMANDE_MINUTE_MAID:
      tourner_deg(90,VITESSE_ROBOT);
      break;  
    case DEMANDE_PEACE_TEA:
      
      break;
    
    default:
      break;
  }
  while(!vois3Lignes()) //il se rend jusqu'à l'ouvreur de canette
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  arret();
  avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);

  tourner_deg(-90,VITESSE_ROBOT);
  compteurAvance2s = 0;
  while(compteurAvance2s <= 50) //il s'éloigne de l'ouvreur de canette pour etre droit
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  while(1) //il recule jusqu'à la ligne
  {
    suiveurLigne(VITESSE_ROBOT);
    if(voitLigne(PIN_CENTRE)&&!voitLigne(PIN_GAUCHE)&&!voitLigne(PIN_DROITE))
    {
      break;
    }
  }
  compteurAvance2s = 0;
  arret();
  while(!vois3Lignes())
  {
    avance_droit(-VITESSE_ROBOT);
  }
  arret();
  avance_m(DISTANCE_OUVREUR_CANETTE,VITESSE_ROBOT);
  delay(TEMPS_ATTENTE_OUVREUR); //attendre que la canette soit ouverte
  while(!vois3Lignes())
  {
    avance_droit(VITESSE_ROBOT);
  }
  avance_m(0.10,VITESSE_ROBOT);
  while(!vois3Lignes())
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  arret();
  tourner_deg(-90,VITESSE_ROBOT);
  avance_m(-DISTANCE_DROP_CANETTE,VITESSE_ROBOT);
  relacheCan();
  avance_m(DISTANCE_DROP_CANETTE,VITESSE_ROBOT);
  tourner_deg(-450,VITESSE_ROBOT);
  



}
int getAngleCanette()
{
  float bonneDistance = 1000; 
  int angle = 0;
  for(int i = 0; i<NB_ECHANTILLON_CANETTE;i++)
  {
    if(tabDistanceCanette[i][0] <= bonneDistance)
    {
      bonneDistance = tabDistanceCanette[i][0];
      angle = tabDistanceCanette[i][1];
    }
  }
  return angle;
}

