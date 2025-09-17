#include <stdint.h>
#include "programme_h.h"

int main(){
  gpio_init('I');
  gpio_mode('I', 15, 0);
  timer2_init(1);
  init_dier();
  init_nvic();
 
  while(1){
   wfi();
  }


  return 0;
}
