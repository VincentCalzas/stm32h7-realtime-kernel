/*----------------------------------------------------------------------------*
 * fichier : sem.c                                                            *
 * gestion des semaphores pour le mini-noyau temps reel                       *
 *----------------------------------------------------------------------------*/

#include "sem.h"
#include "fifo.h"
#include "noyau.h"
#include "io/serialio.h"

/*----------------------------------------------------------------------------*
 * declaration des structures                                                 *
 *----------------------------------------------------------------------------*/

/*
 * structure definissant un semaphore
 */
typedef struct {
    FIFO file;
    int8_t valeur;
} SEMAPHORE;

/*----------------------------------------------------------------------------*
 * variables globales internes                                                *
 *----------------------------------------------------------------------------*/

/*
 * variable stockant tous les semaphores du systeme
 */
SEMAPHORE _sem[MAX_SEM];

/*----------------------------------------------------------------------------*
 * definition des fonctions                                                   *
 *----------------------------------------------------------------------------*/

/*
 * /!!!!\ NOTE IMPORTANTE /!!!!\
 * pour faire les verifications de file, on pourra utiliser la variable de
 * file fifo_taille et la mettre a -1 dans le cas ou la file n'est pas
 * utilisee
 */

/*
 * initialise les sempaphore du systeme
 * entre  : sans
 * sortie : sans
 * description : initialise l'ensemble des semaphores du systeme
 */
void s_init(void)
{
	 for (int i = 0; i < MAX_SEM; i++) {
	        _sem[i].file.fifo_taille = -1;
	        _sem[i].valeur = 0;
	    }
}

/*
 * cree un semaphore
 * entre  : valeur du semaphore a creer
 * sortie : numero du semaphore cree
 * description : cree un semaphore
 *               en cas d'erreur, le noyau doit etre arrete
 */
uint8_t s_cree(int8_t valeur)
{
	for(int i = 0; i<MAX_SEM; i++){
		if(_sem[i].file.fifo_taille == -1){
			_sem[i].valeur = valeur;
			fifo_init(&_sem[i].file);
			return i;
		}
	}
	printf("Error, no semaphore is available, they are all used");
	noyau_exit();
	return -1;
}

/*
 * ferme un semaphore pour qu'il puisse etre reutilise
 * entre  : numero du semaphore a fermer
 * sortie : sans
 * description : ferme un semaphore
 *               en cas d'erreur, le noyau doit etre arrete
 */
void s_close(uint8_t n)
{
	if (n >= MAX_SEM || _sem[n].file.fifo_taille == -1) {
			printf("Error, no semaphore is available, they are all used");
			noyau_exit();
	  }

	    _sem[n].file.fifo_taille = -1;
	    _sem[n].valeur = 0;
	}

	/*
 * tente de prendre le semaphore dont le numero est passe en parametre
 * entre  : numero du semaphore a prendre
 * sortie : sans
 * description : prend le semaphore
 *               si echec, la tache doit etre suspendue
 *               en cas d'erreur, le noyau doit etre arrete
 */


void s_wait(uint8_t n)
{
	if (n >= MAX_SEM || _sem[n].file.fifo_taille == -1) {
		printf("Error, no semaphore is available, they are all used");
			noyau_exit();
	    }

	    _sem[n].valeur--;

	    if (_sem[n].valeur < 0) {
	        uint8_t pid = noyau_get_tc();

	        if (_sem[n].file.fifo_taille >= TAILLE_FIFO) {
	        	printf("Error, no semaphore is available, they are all used");
	        	noyau_exit();
	        }

	        if (fifo_ajoute(&_sem[n].file, pid) != -1) {
	        	printf("Error, no semaphore is available, they are all used");
	        	noyau_exit();
	        }

	        dort();
	    }

}

/*
 * libere un semaphore
 * entre  : numero du semaphore a liberer
 * sortie : sans
 * description : libere un semaphore
 *               si des taches sont en attentes, la premiere doit etre reveillee
 *               en cas d'erreur, le noyau doit etre arrete
 */
void s_signal(uint8_t n)
{
	 if (n >= MAX_SEM || _sem[n].file.fifo_taille == -1) {
		 printf("Error, no semaphore is available, they are all used");
     	noyau_exit();
	}

	_sem[n].valeur++;

	if (_sem[n].valeur <= 0) {
		uint8_t pid;
		if (fifo_retire(&_sem[n].file, &pid) != -1) {
			printf("Error, no semaphore is available, they are all used");
        	noyau_exit();
		}

		reveille(pid);
	}
}





