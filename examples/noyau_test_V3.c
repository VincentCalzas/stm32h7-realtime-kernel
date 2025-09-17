/* NOYAUTEST.C */
/*--------------------------------------------------------------------------*
 *			      Programme de tests			    *
 *--------------------------------------------------------------------------*/
/*
 * Exemple noyau_test_V3.c
 * Teste la synchronisation entre tâches producteur/consommateur avec sémaphores et FIFO.
 * Plusieurs tâches producteurs et consommateurs échangent des données via une file protégée par sémaphores.
 */

#include "kernel/noyau_prio.h"
#include "kernel/fifo.h"
#include "hwsupport/stm32h7xx.h"
#include "io/serialio.h"
#include "kernel/sem.h"

typedef struct {
    FIFO file;
    int8_t valeur;
} SEMAPHORE;

/*
 ** Test du noyau preemptif.
 */

FIFO fifo;

int idTacheConsumer1;
int idTacheConsumer2;
int idTacheProductor1;
int idTacheProductor2;

int8_t semConsumer;
int8_t semProductor;
int8_t semFifo;

TACHE tacheLauncher(void);
TACHE tacheConsumer(void);
TACHE tacheProductor(void);

// avec sémaphore
TACHE tacheConsumer(void)
{
    puts("------> DEBUT tache Consumer");
    uint8_t recieved = 0;
    while (1) {
        // Attente du signal du producteur pour commencer à consommer
        s_wait(semConsumer);  // Attendre que le producteur ait produit
        s_wait(semFifo);
        fifo_retire(&fifo, &recieved);
        s_signal(semFifo);
        s_signal(semProductor);
        printf("======> Dans tache Consumer %d\n", recieved);
    }
}

// sans sémaphore
//TACHE tacheConsumer(void)
//{
//    puts("------> DEBUT tache B");
//    uint8_t recieved = 0;
//    while (1) {
//    	reveille(idTacheProductor);
//    	dort();
//    	fifo_retire(&fifo, &recieved);
//        printf("======> Dans tache consumer %d\n", recieved);
//    }
//}

TACHE tacheLauncher(void)
{
    puts("------> DEBUT tache Launcher");
    fifo_init(&fifo);

    idTacheConsumer1 = cree(tacheConsumer, 1, NULL);
    idTacheConsumer2 = cree(tacheConsumer, 2, NULL);
    idTacheProductor1 = cree(tacheProductor, 3, NULL);
    idTacheProductor2 = cree(tacheProductor, 4, NULL);
    active(idTacheConsumer1);
    active(idTacheConsumer2);
    active(idTacheProductor1);
    active(idTacheProductor2);
}

// avec sémaphore
TACHE tacheProductor(void)
{
    puts("------> DEBUT tache Productor");

    uint8_t sending = 1;
    while (1) {

    	s_wait(semProductor);  // Attendre que le consomateur ait libéré des slots
    	s_wait(semFifo);
    	// Le producteur produit des données et envoie un signal au consommateur
        fifo_ajoute(&fifo, sending);
        s_signal(semFifo);
        printf("======> SEND from productor %d\n", sending);

        // Signaler au consommateur que de nouvelles données sont disponibles
        s_signal(semConsumer);  // Signal au consommateur que des données sont prêtes

        // Simuler un délai entre les productions
        sending++;
        if (sending > 5) sending = 1;
    }
    fin_tache();
}
void init_semaphores(){
	s_init();
	semProductor = s_cree(0);
	semConsumer = s_cree(TAILLE_FIFO);
	semFifo = s_cree(1);
}
// sans sémaphore
//TACHE tacheProductor(void)
//{
//    puts("------> EXEC tache A");
//    fifo_init(&fifo);
//    idTacheConsumer= cree(tacheConsumer);
//    active(idTacheConsumer);
//    uint8_t sending = 1;
//    while(1){
//    	reveille(idTacheConsumer);
//    	dort();
//    	fifo_ajoute(&fifo, sending);
//    	printf("======> SEND from productor %d\n", sending);
//    }
//    fin_tache();
//}


int main(void)
{
	init_semaphores();
    usart_init(115200);
    puts("Test noyau");
    puts("Noyau préemptif avec sémaphores");

    start(tacheLauncher);
    return (0);
}
