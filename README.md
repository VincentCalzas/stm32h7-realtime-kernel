# STM32H7 Real-Time Mini Kernel

Ce projet propose un mini-noyau temps réel préemptif pour microcontrôleur STM32H7. Il met en œuvre la gestion de tâches, la synchronisation (sémaphores, files FIFO), la gestion multitâche et la synchronisation inter-tâches

## Fonctionnalités principales

- Planification préemptive de tâches
- Synchronisation par sémaphores et files FIFO
- Exemples de producteur/consommateur
- Gestion bas niveau GPIO, UART, Timer

## Structure du projet

- `src/` : sources principales du noyau et HAL
- `kernel/` : modules du noyau (ordonnanceur, synchronisation, files)
- `hwsupport/` : drivers STM32H7xx (GPIO, UART, Timer)
- `examples/` : exemples d’utilisation multitâche
- `config/` : scripts et fichiers de configuration (OpenOCD, linker)
- `archive/` : anciens exemples ou versions legacy

## Compilation

```sh
make
```

## Flash sur la carte

```sh
openocd -f config/openocd.cfg -c "program build/main.elf verify reset exit"
```
