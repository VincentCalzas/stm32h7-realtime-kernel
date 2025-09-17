## Présentation
Ce projet, nommé **stm32h7-base**, est une base de développement pour microcontrôleur STM32H7. Il inclut des exemples d’utilisation des interruptions, de la gestion GPIO, et de la configuration de timers.

## Installation rapide
1. Cloner le dépôt :
   ```sh
   git clone https://github.com/VincentCalzas/stm32h7-base.git
   ```
2. Compiler le projet :
   ```sh
   cd stm32h7-base/src
   arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -o main.elf main.c programme_c.c programme.S
   ```
3. Flasher sur la carte :
   ```sh
   cd ..
   openocd -f config/openocd.cfg -c "program src/main.elf verify reset exit"
   ```

## Structure du dépôt
- `src/` : fichiers principaux du projet (main.c, programme_c.c, programme_h.h, programme.S)
- `config/` : fichiers de configuration et scripts pour le debug et le flash (`stm32.x`, `stm32h7.x`, `stm32h747i-disco.cfg`, `stm32h7x.cfg`, etc.)
- `archive/FLASH_Interruption` et `archive/RAM` : anciens exemples archivés
- `mem_helper.tcl`, `openocd.cfg`, `stlink-dap.cfg`, etc. : autres scripts utiles

## Matériel utilisé
- Carte STM32H7xx (ex : STM32H747I-DISCO)
- ST-Link V2 ou équivalent

## Fonctionnalités principales
- Initialisation des timers et interruptions
- Gestion des GPIO
- Exemples d’utilisation mémoire RAM/FLASH (voir archive)
