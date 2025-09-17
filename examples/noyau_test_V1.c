/* NOYAUTEST.C */
/*--------------------------------------------------------------------------*
 *			      Programme de tests			    *
 *--------------------------------------------------------------------------*/

 /*
 * Exemple noyau_test_V1.c
 * Teste la création et l'activation de plusieurs tâches simples avec le noyau préemptif.
 * Chaque tâche affiche périodiquement un message différent, démontrant le fonctionnement de la planification et du multitâche.
 * La tâche D termine le programme après 50 itérations.
 */

#include "kernel/noyau_prio.h"
#include "hwsupport/stm32h7xx.h"
#include "io/serialio.h"
#include "kernel/delay.h"
/*
 ** Test du noyau preemptif.
 */

TACHE tacheA(void*);
TACHE tacheB(void*);
TACHE tacheC(void*);
TACHE tacheD(void*);

TACHE tacheA(void*)
{
    puts("------> EXEC tache A");
    active(cree(tacheB,1,0));
    active(cree(tacheC,1,0));
    active(cree(tacheD,1,0));
    while (1);
    fin_tache();
}

TACHE tacheB(void*)
{
    int i = 0;
    puts("------> DEBUT tache B");
    while (1) {
        delay(10);
        printf("======> Dans tache B %d\n", i);
        i++;
    }
}

TACHE tacheC(void*)
{
    int i = 0;
    puts("------> DEBUT tache C");
    while (1) {
    	delay(30);
        printf("======> Dans tache C %d\n", i);
        i++;
    }
}

TACHE tacheD(void*)
{
    int i = 0;
    puts("------> DEBUT tache D");
    while (1) {
    	delay(20);
        printf("======> Dans tache D %d\n", i++);
        if (i == 50) {
            noyau_exit();
        }
    }
}

int main(void)
{
    usart_init(115200);
    puts("Test noyau");
    puts("Noyau preemptif");
    start(tacheA);
    return (0);
}

