
#ifndef SuiveurLigne_h
#define SuiveurLigne_h

#include <LibRobus.h>

static const uint8_t PIN_GAUCHE = A4;
static const uint8_t PIN_CENTRE = A5;
static const uint8_t PIN_DROITE = A6;

#define SEUIL_LIGNE 300
#define PRECISION 1.1
static const bool LIGNE_VALEUR_HAUTE = true;

// Vitesse max globale
static const float VITESSE_MAX = 0.25; 
static const float k_sync2 = 0.002;

// Réglages pour des virages plus secs
static const float VIRAGE_BASE   = 0.90; // Virage initial plus agressif (était 0.22)
static const float SCALE         = 0.10; // Montée en puissance plus rapide (était 0.02)
static const float VIRAGE_MAX    = 1000; // Autorise une forte correction (était 0.50)

void init_suiveurLigne();

bool voitLigne(uint8_t pin); // RETOURNE TRUE SI IL Y A UNE LIGNE SOUS LA PIN

void avance_ligne(float v_left, float v_right); // FAIS AVANCER LE ROBOT SANS CORRECTION

bool suiveurLigne(float vitesse); // RETURN TRUE QUAND LA FONCTION EST APPELÉ

void suivreLigneDistance(float distance_m, float vitesse);

void suiveurAfficherCapteurs(); // AFFICHE LES VALEURS DES PINS ANALOGUE DES CAPTEURS

bool vois3Lignes(); // RETOURNE TRUE SI LES 3 CAPTEURS VOIENT UNE LIGNE

#endif
