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
#define VITESSE_ROBOT 0.2
#define DISTANCE_SUP_CANNETTE 0.07
#define DISTANCE_RECULE_CANETTE -0.07
#define DISTANCE_PRENDRE_CANETTE -0.12
#define DISTANCE_DROP_CANETTE 0.05
#define DISTANCE_CANETTE 20
#define NB_ECHANTILLON_CANETTE 15
#define ANGLE_ECHANTILLON_CANETTE 2
#define ANGLE_AJUSTEMENT_CAN 2
#define ANGLE_AJUSTEMENT_CAN_DROITE 8
#define DISTANCE_OUVREUR_CANETTE 0.22
#define TEMPS_ATTENTE_OUVREUR 8000
#define DISTANCE_PINCE_CAPTEUR 0.11


float tabDistanceCanette[NB_ECHANTILLON_CANETTE][2];
cmdEsp commandeEsp = AUCUNE_COMMANDE;
volatile int compteurAvance2s = 0;

/**
 * @brief Se rend à la canette demandée, la prend et commence à chercher une ligne
 * 
 */
void avancerACannette(cmdEsp cmd);
/**
 * @brief Reviens à l'ouvreur de canette et ramène la canette
 * 
 */
void revenirALouvreur(cmdEsp cmd);
/**
 * @brief Trouve la canette la plus proche
 * @param distanceCanette Tableau contenant les distances des canettes
 * @return L'angle de la canette la plus proche
 */
int getAngleCanette(float *distanceCanette);
/**
 * @brief Fait tourner le robot pour trouver la canette puis prend la canette
 */
void trouverCanette();
/**
 * @brief Vérifie si la valeur actuelle est dans une plage de tolérance par rapport à l'ancienne valeur
 * @param val La valeur actuelle à vérifier
 * @param ancienVal L'ancienne valeur à comparer
 * @return true si la valeur est dans la plage de tolérance, false sinon
 */
bool verifierVariation(float val, float ancienVal);
/**
 * @brief Apporte la canette à l'ouvreur puis la ramène au début
 */
void deposerCanette();
/**
 * @brief Apporte la canette à l'ouvreur puis la ramène au début
 */
void revenirAuDebut(cmdEsp cmd);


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

  delay(1000);
  relacheCan();
}
void loop() 
{
  commandeEsp = lireCommandeSansFil();
  Serial.println(distanceCapteur());
  if((commandeEsp >= DEMANDE_COCA_COLA) && (commandeEsp <= DEMANDE_PEACE_TEA))
  {
      ENCODER_Reset(LEFT);
      ENCODER_Reset(RIGHT);
      avancerACannette(commandeEsp);
      revenirALouvreur(commandeEsp);
  }
  else if(commandeEsp >= DEMANDE_COCA_COLA_OUVERTURE && commandeEsp <= DEMANDE_PEACE_TEA_OUVERTURE)
  {
    ENCODER_Reset(LEFT);
    ENCODER_Reset(RIGHT);
    avancerACannette(commandeEsp);
    revenirAuDebut(commandeEsp);
  }
 

  commandeEsp = AUCUNE_COMMANDE;

}
/** 
 * @brief Se rend à la canette demandée, la prend et commence à chercher une ligne
 * 
 */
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
    case DEMANDE_COCA_COLA_OUVERTURE:
      tourner_deg(90,VITESSE_ROBOT);
      break;
    case DEMANDE_MINUTE_MAID:
    case DEMANDE_MINUTE_MAID_OUVERTURE:
      tourner_deg(-90,VITESSE_ROBOT);
      break;
    case DEMANDE_PEACE_TEA:
    case DEMANDE_PEACE_TEA_OUVERTURE:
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
 
  tourner_deg(165,VITESSE_ROBOT);
 

  trouverCanette();
  tourner_deg(40,VITESSE_ROBOT);
  switch(cmd)
  {
    case DEMANDE_COCA_COLA:
    case DEMANDE_COCA_COLA_OUVERTURE:
      avance_m(0.12,VITESSE_ROBOT);
      while(!voitLigne(PIN_CENTRE)&&!voitLigne(PIN_GAUCHE)&&!voitLigne(PIN_DROITE)) //il se rend jusqu'à une ligne
      {
        avance_droit(VITESSE_ROBOT);
      }
      break;
    case DEMANDE_MINUTE_MAID:
    case DEMANDE_MINUTE_MAID_OUVERTURE:
      avance_m(DISTANCE_SUP_CANNETTE*1.5,VITESSE_ROBOT);
      tourner_deg(-90,VITESSE_ROBOT);
      avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);

      while(!voitLigne(PIN_CENTRE)&&!voitLigne(PIN_GAUCHE)&&!voitLigne(PIN_DROITE)) //il se rend jusqu'à une ligne
      {
        avance_droit(VITESSE_ROBOT);
      }
      break;  
    case DEMANDE_PEACE_TEA:
    case DEMANDE_PEACE_TEA_OUVERTURE:
      avance_m(DISTANCE_SUP_CANNETTE*1.3,VITESSE_ROBOT);
      tourner_deg(-60,VITESSE_ROBOT);
      while(!voitLigne(PIN_CENTRE)&&!voitLigne(PIN_GAUCHE)&&!voitLigne(PIN_DROITE)) //il se rend jusqu'à une ligne
      {
        avance_droit(VITESSE_ROBOT);
      }
      break;
    
    default:
      break;
  }

  
}
/** 
 * @brief Apporte la canette à l'ouvreur puis la ramène au début
 * 
*/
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

  tourner_deg(-80,0.1);
  while(!voitLigne(PIN_GAUCHE)) //il recule jusqu'à la ligne
  {
    tourne(-0.1,0.1);
  }
  arret();
  compteurAvance2s = 0;
  compteurAvance2s = 0;
  arret();
  avance_m(-DISTANCE_OUVREUR_CANETTE,VITESSE_ROBOT,true);
  delay(TEMPS_ATTENTE_OUVREUR); //attendre que la canette soit ouverte
  avance_m(DISTANCE_OUVREUR_CANETTE,VITESSE_ROBOT);
  tourner_deg(45,VITESSE_ROBOT);

  while(!voitLigne(PIN_CENTRE)&&!voitLigne(PIN_GAUCHE)&&!voitLigne(PIN_DROITE)) //il se rend jusqu'à une ligne
  {
    avance_droit(VITESSE_ROBOT);
  }
  while(!vois3Lignes())
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  arret();
  deposerCanette();
}
/** 
 * @brief ramène la canette au début
 * 
 */
void revenirAuDebut(cmdEsp cmd)
{
  while(!vois3Lignes()) //il se rend jusqu'à l'ouvreur de canette
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  arret();
  avance_m(DISTANCE_SUP_CANNETTE,VITESSE_ROBOT);

  switch (cmd)
  {
    case DEMANDE_COCA_COLA_OUVERTURE:
      tourner_deg(-90,VITESSE_ROBOT);
      break;
    case DEMANDE_MINUTE_MAID_OUVERTURE:
      tourner_deg(90,VITESSE_ROBOT);
      break;  
    case DEMANDE_PEACE_TEA_OUVERTURE:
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
  while(!vois3Lignes()) //il se rend jusqu'à l'ouvreur de canette
  {
    suiveurLigne(VITESSE_ROBOT);
  }
  arret();
  deposerCanette();
}
/** 
 * @brief dépose la canette une fois rendu à la ligne d'arrivé
 * 
 */
void deposerCanette()
{
  tourner_deg(-90,VITESSE_ROBOT);
  avance_m(-DISTANCE_DROP_CANETTE,VITESSE_ROBOT);
  relacheCan();
  avance_m(DISTANCE_DROP_CANETTE,VITESSE_ROBOT);
  tourner_deg(-450,VITESSE_ROBOT);
}
/** 
 * @brief renvoie la valeur de l'angle la plus basse dans la tableau tabDistanceCanette
 * @param distanceCanette Pointeur vers la distance de la canette, permet d'avoir la distance de la canette
 * @return L'angle de la canette
 */
int getAngleCanette(float *distanceCanette)
{
  float bonneDistance = 1000; 
  int angle = 0;
  for(int i = 0; i<NB_ECHANTILLON_CANETTE;i++)
  {
    if(tabDistanceCanette[i][0] < bonneDistance)
    {
      bonneDistance = tabDistanceCanette[i][0];
      angle = (tabDistanceCanette[i][1] + 1)*ANGLE_ECHANTILLON_CANETTE;
      *distanceCanette = bonneDistance;
    }
  }
  return angle;
}
/**
 * @brief Fait tourner le robot pour trouver la canette puis prend la canette
 */
void trouverCanette()
{
  for(int i = 0; i<NB_ECHANTILLON_CANETTE;i++)
  {
   tabDistanceCanette[i][0] = 0;
   tabDistanceCanette[i][1] = 0;
  }
 for(int i = 0; i<NB_ECHANTILLON_CANETTE;i++)
  {
    tourner_deg(ANGLE_ECHANTILLON_CANETTE,VITESSE_ROBOT);
    tabDistanceCanette[i][0] = distanceCapteur();
    tabDistanceCanette[i][1] = i;
    Serial.println("D:"+String(tabDistanceCanette[i][0]));
  }
  float distanceCanette = 0;
  int angleCan = getAngleCanette(&distanceCanette);
 
  tourner_deg(-((NB_ECHANTILLON_CANETTE*ANGLE_ECHANTILLON_CANETTE)-angleCan-ANGLE_AJUSTEMENT_CAN),VITESSE_ROBOT);

  while((distanceCapteur() > DISTANCE_PINCE_CAPTEUR*100))
  {
    ENCODER_Reset(LEFT);
    ENCODER_Reset(RIGHT);
    recule_droit(VITESSE_ROBOT/2);
  }
  avance_m(-0.075,VITESSE_ROBOT);

  arret();
  prendCan();
}
/**
 * @brief Vérifie si la valeur actuelle est dans une plage de tolérance par rapport à l'ancienne valeur
 * @param val La valeur actuelle à vérifier
 * @param ancienVal L'ancienne valeur à comparer
 * @return true si la valeur est dans la plage de tolérance, false sinon
 */
bool verifierVariation(float val, float ancienVal)
{
  const float tolerance = 4.0;
  if((val < (ancienVal - tolerance))|| (val > (ancienVal + tolerance)))
  {
    return false; // La valeur est en dehors de la plage de tolérance
  }
  return true; // La valeur est dans la plage de tolérance
}
