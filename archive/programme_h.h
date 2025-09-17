#include <stdint.h>

// Structure des registres GPIO
// GPIOx_MODER : configuration des modes
// GPIOx_IDR : registre d'entrée
// GPIOx_ODR : registre de sortie
typedef struct __attribute__((packed, aligned(4))) periph_tag {
    volatile uint32_t GPIOx_MODER;
    volatile uint32_t reserved1[3];
    volatile uint32_t GPIOx_IDR;
    volatile uint32_t GPIOx_ODR;
} gpio_t;

// Structure des registres Timer
// TIMx_CR1 : configuration
// TIMx_DIER : registre d'interruption
// TIMx_SR : registre de statut
// TIMx_CNT : compteur
// TIMx_PSC : prescaler
// TIMx_ARR : auto-reload
typedef struct __attribute__((packed, aligned(4))) periph_tag {
    volatile uint32_t TIMx_CR1;
    volatile uint32_t reserved1[2];
    volatile uint32_t TIMx_DIER;
    volatile uint32_t TIMx_SR;
    volatile uint32_t reserved2[4];
    volatile uint32_t TIMx_CNT;
    volatile uint32_t TIMx_PSC;
    volatile uint32_t TIMx_ARR;
} tim_t;

// Désactive les interruptions globales
#define irq_disable() asm volatile("cpsid i\n":::)
// Active les interruptions globales
#define irq_enable() asm volatile("cpsie i\n":::)

// Période de base pour le timer
#define PERIODE 64000000

// Prototypes des fonctions GPIO et Timer
void gpio_init(char port); // Initialise le port GPIO
void gpio_mode(char port, int bit, int dir); // Configure le mode d'un bit GPIO
int gpio_get(char port, int bit); // Lit la valeur d'un bit GPIO
void gpio_toggle(char port, int bit); // Inverse la valeur d'un bit GPIO
void delay(int duree); // Attente active
void init_nvic(); // Initialise l'interruption NVIC
void init_dier(); // Initialise l'interruption du timer
void _interuption(); // Fonction d'interruption
void timer2_init(int nb_periode); // Initialise le timer 2
void time_wait(); // Attend la fin d'une période du timer
