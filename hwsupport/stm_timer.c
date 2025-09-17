#include <stdint.h>
#include "stm_rcc.h"

#define PERIODE 64000000

typedef struct __attribute__((packed, aligned(4))) tim_tag {
    volatile uint32_t TIMx_CR1;
    volatile uint32_t reserved1[2];
    volatile uint32_t TIMx_DIER;
    volatile uint32_t TIMx_SR;
    volatile uint32_t reserved2[4];
    volatile uint32_t TIMx_CNT;
    volatile uint32_t TIMx_PSC;
    volatile uint32_t TIMx_ARR;
} tim_t;

// Initialise le timer 2 avec une période donnée (en s)
void timer2_init(int nb_periode) {
    RCC->apb1lenr |= 1;
    while ((RCC->apb1lenr & 1) == 0);
    volatile tim_t* tim2 = (tim_t*) (0x40000000);
    tim2->TIMx_PSC = 0;
    tim2->TIMx_ARR = PERIODE * nb_periode;
    tim2->TIMx_CNT = 0;
    tim2->TIMx_CR1 |= 1;
}

// Attend la fin d'une période du timer 2
void time_wait() {
    volatile tim_t* tim2 =  (tim_t*)(0x40000000);
    while ((tim2->TIMx_SR & 1) == 0);
    tim2->TIMx_SR &= ~(1);
}

// Active l'interruption NVIC pour le timer 2
void init_nvic() {
    __asm volatile ("cpsie i\n":::);
    volatile uint32_t* nvic_iser0 =  (uint32_t*)(0xE000E100);
    *nvic_iser0 |= (1 << 28);
}

// Active l'interruption du timer 2
void init_dier() {
    volatile tim_t* tim2 =  (tim_t*)(0x40000000);
    tim2->TIMx_DIER |= 1;
}

// Fonction appelée lors d'une interruption du timer 2
void timer2_irq_handler() {
    // Exemple : inverser un GPIO ici
    // gpio_toggle_letter('I', 15);
    time_wait();
}
