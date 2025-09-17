#include "stm_gpio.h"
#include "stm_utils.h"
#include "stm_timer.h"

int main(void) {
    // Exemple d'utilisation des fonctions intégrées
    gpio_init_letter('I');
    gpio_mode_letter('I', 15, 0); // sortie
    timer2_init(1);
    init_dier();
    init_nvic();

    while (1) {
        gpio_toggle_letter('I', 15);
        time_wait();
        delay_busy(1000000); // Attente active
    }
    return 0;
}
