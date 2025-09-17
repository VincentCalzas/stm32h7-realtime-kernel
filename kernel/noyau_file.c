/*----------------------------------------------------------------------------*
 * fichier : noyau_file.c                                                     *
 * gestion de la file d'attente des taches pretes et actives                  *
 * la file est rangee dans un tableau. ce fichier definit toutes              *
 * les primitives de base                                                     *
 *----------------------------------------------------------------------------*/

#include <stdint.h>
#include "kernel/noyau_file.h"

// recuperation du bon fichier selon l'architecture pour la fonction printf
#include "io/serialio.h"

/*----------------------------------------------------------------------------*
 * variables communes a toutes les procedures                                 *
 *----------------------------------------------------------------------------*/

/*
 * tableau qui stocke les taches
 * indice = numero de tache
 * valeur = tache suivante
 */
static uint16_t _file[MAX_TACHES];

/*
 * index de queue
 * valeur de l'index de la tache en cours d'execution
 * pointe sur la prochaine tache a activer
 */
static uint16_t _queue;

/*----------------------------------------------------------------------------*
 * fonctions de gestion de la file                                            *
 *----------------------------------------------------------------------------*/

/*
 * initialise la file
 * entre  : sans
 * sortie : sans
 * description : la queue est initialisee à une valeur de tache impossible
 */
void file_init(void) {
	for (int i = 0; i < MAX_TACHES;i++) _file[i] = MAX_TACHES;
    _queue = F_VIDE;
}

/*
 * ajoute une tache dans la file
 * entre  : n numero de la tache a ajouter
 * sortie : sans
 * description : ajoute la tache n en fin de file
 */
void file_ajoute(uint16_t n) {
    // file pleine
	if ((_file[n] != MAX_TACHES) || (n >= MAX_TACHES)){
    	return;
    }

    if (_queue == F_VIDE){
    	_queue = n;
    	_file[_queue] = n;
    } else {

		uint16_t debut = _file[_queue];
		_file[_queue] = n;
		_queue = n;
		_file[_queue] = debut;

    }
}


/*
 * retire une tache de la file
 * entre  : t numero de la tache a retirer
 * sortie : sans
 * description : retire la tache t de la file. L'ordre de la file n'est pas
                 modifie
 */
void file_retire(uint16_t t) {
	//si 0 élément
	if (_queue == F_VIDE){
		return;
	}

	//si un élément
	if (t == _file[t]){
		_file[t] = MAX_TACHES;
		_queue = MAX_TACHES;
		return;
	}

	uint16_t suiv = _file[t];

	uint16_t pred = MAX_TACHES;
	for (int i = 0; i < MAX_TACHES;i++){
		if (_file[i] == t) pred = i;
	}

	_file[t] = MAX_TACHES;

	_file[pred] = suiv;

	//si on retire la queue
	if (t == _queue) _queue = pred;
}

/*
 * recherche la tache suivante a executer
 * entre  : sans
 * sortie : numero de la tache a activer
 * description : queue pointe sur la tache suivante
 */
uint16_t file_suivant(void) {
    _queue = _file[_queue];
    return _queue;
}

/*
 * affiche la queue, donc la derniere tache
 * entre  : sans
 * sortie : sans
 * description : affiche la valeur de queue
 */
void file_affiche_queue() {
    printf("_queue = %d\n", _queue);
}

/*
 * affiche la file
 * entre  : sans
 * sortie : sans
 * description : affiche les valeurs de la file
 */
void file_affiche() {
    int i;

    printf("Tache   | ");
    for (i = 0; i < MAX_TACHES; i++) {
        printf("%03d | ", i);
    }

    printf("\nSuivant | ");
    for (i = 0; i < MAX_TACHES; i++) {
        printf("%03d | ", _file[i]);
    }
    printf("\n");
}
