#include <stdint.h>

// Attente active (non bloquante, version MI11-Projet_1)
void delay_busy(int duree) {
    for (int i = 0; i < duree; i++);
}
