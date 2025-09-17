.title "Mon programme"

.code 16            @ Jeu d'instructions ARM 32 bits
.syntax unified     @ Utiliser la syntaxe ARM unifiée

.section .init, "ax", %progbits
.align 4


.global     _start  @ _start est un symbole global pour l'éditeur de liens
_start:     ldr     sp, =0x00000FFC
			ldr 	r0, =begin_bss
			ldr		r1, =fin_bss
			mov 	r2, #0
            b		2f
boucle_bss:
            str     r2, [r0], #4   @ *(r0++) = r2
2:          cmp     r0, r1        @ r1 >= r0 ?
            blo     boucle_bss         @ saut si <
            bl main
            b .
.end



