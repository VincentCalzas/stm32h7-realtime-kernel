#include <stdint.h>
#include "programme_h.h"


int main(){
  gpio_init('I');
  gpio_mode('I', 15, 0);
  timer2_init(1);
  while(1){
    gpio_toggle('I',15);
    time_wait();
  }
  return 0;
}
