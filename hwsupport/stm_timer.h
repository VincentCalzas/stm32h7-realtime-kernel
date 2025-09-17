#ifndef STM_TIMER_H_
#define STM_TIMER_H_

// Initialise le timer 2 avec une période donnée (en s)
void timer2_init(int nb_periode);
// Attend la fin d'une période du timer 2
void time_wait();
// Active l'interruption NVIC pour le timer 2
void init_nvic();
// Active l'interruption du timer 2
void init_dier();
// Fonction appelée lors d'une interruption du timer 2
void timer2_irq_handler();

#endif // STM_TIMER_H_
