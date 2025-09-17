// Fonction principale du programme
// Initialise le timer, les interruptions et le GPIO
// Boucle infinie : met à jour le mode du GPIO sur le port I, pin 15
#include <stdint.h>
#include "programme_h.h"


int main(){
    // Initialisation du timer 2 avec une période de 1
    timer2_init(1);
    // Configuration des registres d'interruption
    init_dier();
    // Initialisation du contrôleur d'interruptions NVIC
    init_nvic();
    // Initialisation du port GPIO I
    gpio_init('I');
    
    // Boucle principale
    while(1){
        // Met le pin 15 du port I en mode 0 (ex: sortie)
        gpio_mode('I', 15, 0);
    }

    return 0;
}
