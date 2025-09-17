.title "Mon programme"

.code 16            @ Jeu d'instructions ARM 32 bits
.syntax unified     @ Utiliser la syntaxe ARM unifiée

.global     _start  @ Point d'entrée du programme

.section .vectors, "ax", %progbits
    .long 0x00000FFC           @ Adresse de la pile
    .long _start               @ Adresse de démarrage
    .long _default_handler     @ Handler par défaut
    .long _interuption         @ Handler d'interruption Timer
    .fill 160                  @ Remplissage pour alignement
    .long _interuption         @ Handler d'interruption Timer

    .thumb_func
    _default_handler:
      b .                      @ Boucle infinie si handler non défini
.align 4

.text
.thumb_func
_start:     ldr     sp, =0x00000FFC      @ Initialisation du pointeur de pile
            ldr     r0, =begin_bss      @ Début de la section BSS
            ldr     r1, =fin_bss        @ Fin de la section BSS
            ldr     r6, =begin_data_RAM @ Début des données RAM
            ldr     r7, =fin_data_RAM   @ Fin des données RAM
            ldr     r8, =begin_data_FLASH @ Début des données FLASH
            mov     r2, #0              @ Initialisation à zéro
            b       1f                  @ Saut à l'étiquette 1
boucle_data:
            ldr     r9, [r8], #4        @ Copie des données FLASH vers RAM
            str     r9, [r6], #4        @ *(r6++) = r8
1:          cmp     r6, r7              @ r6 >= r7 ?
            blo     boucle_data         @ Saut si <
            b       2f                  @ Saut à l'étiquette 2
boucle_bss:
            str     r2, [r0], #4        @ Remplissage BSS à zéro
2:          cmp     r0, r1              @ r1 >= r0 ?
            blo     boucle_bss          @ Saut si <
            bl main                     @ Appel de la fonction main
            b .                         @ Boucle infinie à la fin
.end



