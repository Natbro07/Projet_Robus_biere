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
#define VITESSE_ROBOT 0.3
#define DISTANCE_SUP_CANNETTE 0.07
#define DISTANCE_RECULE_CANETTE -0.07
#define DISTANCE_CANETTE 20
#define NB_ECHANTILLON_CANETTE 30
#define ANGLE_AJUSTEMENT_CAN 5
float tabDistanceCanette[NB_ECHANTILLON_CANETTE][2];

cmdEsp commandeEsp = AUCUNE_COMMANDE;
void avancerACannette(cmdEsp cmd);
void revenirALouvreur(cmdEsp cmd);
int getAngleCanette();


void setup() 
{
  init_suiveurLigne();
  BoardInit();
  initWirelessCommand();
  initCapteurIR();
  Serial.begin(9600);
  Serial.println("Initialisation du robot bière");
  UCSR2B &= ~(1 << TXEN2);  // RX2 seulement, la pin 16 n'est plus à 5V
}
void loop() 
{
  commandeEsp = lireCommandeSansFil();
//  Serial.println(distanceCapteur());
// suiveurAfficherCapteurs();
// delay(50);
  switch (commandeEsp) 
  {
    case DEMANDE_COCA_COLA:
      avancerACannette(commandeEsp);
      break;

    case DEMANDE_MINUTE_MAID:
      avancerACannette(commandeEsp);
      break;
    case DEMANDE_PEACE_TEA:
      avancerACannette(commandeEsp);
      break;
    case DEMANDE_OUVRIR:
      Serial.println("Demande d'ouverture reçue");
      break;
    case DEMANDE_COCA_COLA_OUVERTURE:
      Serial.println("Demande d'ouverture de Coca-Cola reçue");
      break;
    case DEMANDE_MINUTE_MAID_OUVERTURE:
      Serial.println("Demande d'ouverture de Minute Maid reçue");
      break;
    case DEMANDE_PEACE_TEA_OUVERTURE:
      Serial.println("Demande d'ouverture de Peace Tea reçue");
      // Ajouter les actions correspondantes plus tard.
      break;

    case AUCUNE_COMMANDE:
    default:
      
      break;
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
  /*while(!voitLigne(PIN_CENTRE))//il se rend jusqu'à la canette
  {
    tourner_deg(1,VITESSE_ROBOT,false);
  }*/
  for(int i = 0; i<NB_ECHANTILLON_CANETTE;i++)
  {
    tourner_deg(1,VITESSE_ROBOT);
   
    tabDistanceCanette[i][0] = distanceCapteur();
    tabDistanceCanette[i][1] = i;
    Serial.print("a"+String(i)+":"+"d");
    Serial.println(tabDistanceCanette[i][0]);
     // arret();
    //  break;
    

    
  
  }
  delay(1000);
  tourner_deg(-(NB_ECHANTILLON_CANETTE-getAngleCanette()-ANGLE_AJUSTEMENT_CAN),VITESSE_ROBOT);
  delay(1000);
  avance_m(DISTANCE_RECULE_CANETTE,VITESSE_ROBOT);
  
}
void revenirALouvreur(cmdEsp cmd)
{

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