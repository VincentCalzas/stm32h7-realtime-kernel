#include <stdint.h>
#include "programme_h.h"



void gpio_init(char port){
  volatile uint32_t* rcc_ahb4enr = (uint32_t*)(0x58024400 + 0x0E0);
  *rcc_ahb4enr = *rcc_ahb4enr | (1 << (port - 'A'));
  while((*rcc_ahb4enr & (1 << (port - 'A'))) == 0);
  int ADDR_PORT = (port - 'A') * 0x400 + 0x58020000;
  gpio_t* gpioPORT = (gpio_t*) ADDR_PORT;
  uint32_t toto = gpioPORT->GPIOx_MODER;
}

  /* Choisir le mode d'un bit d'un port GPIO
     Le bit est initialisé en entrée ou sortie en fonction de dir :
       - 0 : sortie
       - 1 : entrée
     Le port est identifié par une lettre de 'A' à 'K'
     Le bit par un numéro d'ordre de 0 à 15.
  */
void gpio_mode(char port, int bit, int dir){
  int OFFSET_PORT = port-'A';
  int ADDR_PORT = OFFSET_PORT * 0x400 + 0x58020000;
  gpio_t* gpioPORT = (gpio_t*) ADDR_PORT;

  uint32_t bits = gpioPORT->GPIOx_MODER;
  // Modification locale
  if (dir == 1){
	  bits = bits & ~(1 << bit*2);
  } else {
	  bits = bits | (1 << bit*2);
  }

  bits = bits & ~(1 << (bit*2+1));

  // Application des modifications au vrai registre
  gpioPORT->GPIOx_MODER = bits;
};


  /* Affecter un bit à un port configuré en sortie
     Le port est identifié par une lettre de 'A' à 'K'
     Le bit par un numéro d'ordre de 0 à 15.
   */
void gpio_set(char port, int n, int value){
  int OFFSET_PORT = port-'A';
  int ADDR_PORT = OFFSET_PORT * 0x400 + 0x58020000;
  gpio_t* gpioPORT = (gpio_t*) ADDR_PORT;
  if (value == 1){
	gpioPORT->GPIOx_ODR = gpioPORT->GPIOx_ODR | (1 << n);
  } else{
	  gpioPORT->GPIOx_ODR = gpioPORT->GPIOx_ODR & ~(1 << n);
  }


};

  /* Lire un bit d'un port configuré en entrée */
int gpio_get(char port, int bit){
  int OFFSET_PORT = port-'A';
  int ADDR_PORT = OFFSET_PORT * 0x400 + 0x58020000;
  gpio_t* gpioPORT = (gpio_t*) ADDR_PORT;
  return (gpioPORT->GPIOx_IDR & (1 << bit));
};

/* Inverser la valeur d'une sortie */
void gpio_toggle(char port, int bit){
  int OFFSET_PORT = port-'A';
  int ADDR_PORT = OFFSET_PORT * 0x400 + 0x58020000;
  gpio_t* gpioPORT = (gpio_t*) ADDR_PORT;
  gpioPORT->GPIOx_ODR = gpioPORT->GPIOx_ODR ^ (1 << bit); //00010000
};

void delay(int duree){
  for (int i = 0; i < duree;i++);
}

//periode en s
void timer2_init(int nb_periode){
  volatile uint32_t* rcc_apb1lenr = (uint32_t*)(0x58024400 + 0x0E8);
  *rcc_apb1lenr = *rcc_apb1lenr | 1;
  while((*rcc_apb1lenr & 1) == 0);
  
  volatile tim_t* tim2 = (tim_t*) (0x40000000);
  tim2->TIMx_PSC = 0;
  tim2->TIMx_ARR = PERIODE*nb_periode;
  tim2->TIMx_CNT = 0;
  tim2->TIMx_CR1 = tim2->TIMx_CR1 | 1;
  
}

void time_wait(){
  volatile tim_t* tim2 =  (tim_t*)(0x40000000);
  while((tim2->TIMx_SR & 1) == 0);
  tim2->TIMx_SR = tim2->TIMx_SR & ~(1);

}


void init_nvic(){
	irq_enable();
	volatile uint32_t* nvic_iser0 =  (uint32_t*)(0xE000E100);
	*nvic_iser0 = *nvic_iser0 | (1 << 28);
}

void init_dier(){
	volatile tim_t* tim2 =  (tim_t*)(0x40000000);
  tim2->TIMx_DIER = tim2->TIMx_DIER | 1;

}

void _interuption(){
	//Do something
	gpio_toggle('I', 15);
	time_wait();
}
