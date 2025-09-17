.title "Mon programme"

.code 16            @ Jeu d'instructions ARM 32 bits
.syntax unified     @ Utiliser la syntaxe ARM unifiée

.global     _start  @ _start est un symbole global pour l'éditeur de liens

.section .vectors, "ax", %progbits
	.long 0x00000FFC
	.long _start
	.long _default_handler
	.long _interuption
	.fill 160
	.long _interuption

	.thumb_func
	_default_handler:
	  b .
.align 4

.text
.thumb_func
_start:     ldr     sp, =0x00000FFC
			ldr 	r0, =begin_bss
			ldr		r1, =fin_bss
			ldr 	r6, =begin_data_RAM
			ldr		r7, =fin_data_RAM
			ldr		r8, =begin_data_FLASH
			mov 	r2, #0
			b		1f
boucle_data:
			ldr		r9, [r8], #4
            str     r9, [r6], #4   @ *(r6++) = r8
1:          cmp     r6, r7        @ r6 >= r7 ?
            blo     boucle_data         @ saut si <
            b		2f
boucle_bss:
            str     r2, [r0], #4   @ *(r0++) = r2
2:          cmp     r0, r1        @ r1 >= r0 ?
            blo     boucle_bss         @ saut si <
            bl main
            b .
.end



