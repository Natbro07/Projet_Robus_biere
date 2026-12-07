#include "LibRobus.h"
#include "Pince.h"
#include "timer2.h"

volatile int compteurPince = 0;

void init_pince(){
    pinMode(PIN_FERME, OUTPUT);
    pinMode(PIN_OUVRE, OUTPUT);
    pinMode(PIN_DETECT1, INPUT);
    pinMode(PIN_DETECT2, INPUT);
}

static void ouvre(void){
    digitalWrite(PIN_FERME, LOW);
    digitalWrite(PIN_OUVRE, HIGH);
}

static void ferme(void){
    digitalWrite(PIN_FERME, HIGH);
    digitalWrite(PIN_OUVRE, LOW);    
}

static void stop(void){
    digitalWrite(PIN_FERME, LOW);
    digitalWrite(PIN_OUVRE, LOW);    
}

void prendCan(void){
    compteurPince = 0; 
    while(((digitalRead(PIN_DETECT1) == HIGH)||(digitalRead(PIN_DETECT2) == HIGH))&&(compteurPince <= 125)){
        ferme();
    }
    delay(250);
    stop();
}

void relacheCan(void){
    while((digitalRead(PIN_DETECT1) == LOW)||(digitalRead(PIN_DETECT2) == LOW)){
        ouvre();
    }
    delay(1000);
    stop();
}