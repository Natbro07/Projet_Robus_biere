#ifndef PINCE_H
#define PINCE_H

// --- Définition des broches (à ajuster selon ton branchement) ---
#define PIN_FERME   8
#define PIN_OUVRE   9
#define PIN_DETECT1 10
#define PIN_DETECT2 11

// --- Prototypes des fonctions ---
void init_pince(void);
void prendCan(void);
void relacheCan(void);

#endif // PINCE_H