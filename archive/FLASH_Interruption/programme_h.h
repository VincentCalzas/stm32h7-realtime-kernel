#include <stdint.h>

#define PERIODE 64000000

#define irq_disable() asm volatile("cpsid i\n":::)

#define irq_enable() asm volatile("cpsie i\n":::)

typedef struct __attribute__((packed, aligned(4))) periph_tag {
  volatile uint32_t GPIOx_MODER;
  volatile uint32_t reserved1[3];
  volatile uint32_t	GPIOx_IDR ;
  volatile uint32_t	GPIOx_ODR;
} gpio_t;

typedef struct __attribute__((packed, aligned(4))) periph_tag {
  volatile uint32_t TIMx_CR1;
  volatile uint32_t reserved1[2];
  volatile uint32_t TIMx_DIER ;
  volatile uint32_t TIMx_SR;
  volatile uint32_t reserved2[4];
  volatile uint32_t TIMx_CNT;
  volatile uint32_t TIMx_PSC;
  volatile uint32_t TIMx_ARR;
} tim_t;


void gpio_init(char port);
void gpio_mode(char port, int bit, int dir);
int gpio_get(char port, int bit);
void gpio_toggle(char port, int bit);
void delay(int duree);
void init_nvic();
void init_dier();
void _interuption();

void timer2_init(int nb_periode);
void time_wait();
