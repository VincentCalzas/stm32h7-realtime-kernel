# Mini noyau temps réel pour STM32H7

Ce projet implémente un mini-noyau temps réel préemptif pour microcontrôleur STM32H7, écrit en C. Il inclut la gestion des tâches, des sémaphores, des files FIFO, la gestion des délais, et une interface de communication série.

## Fonctionnalités

- **Gestion de tâches** : création, activation, suspension, réveil, terminaison.
- **Planification préemptive** basée sur les interruptions système (SysTick).
- **Synchronisation** : sémaphores, files FIFO.
- **Gestion des délais** : endormissement/réveil des tâches.
- **Support matériel** : abstraction pour GPIO, UART, RCC, etc.
- **Exemples de tests** dans le dossier `examples/`.

## Structure du projet

- `kernel/` : cœur du noyau (ordonnanceur, gestion des tâches, synchronisation, délais, etc.)
- `hwsupport/` : drivers matériels pour STM32H7 (GPIO, UART, etc.)
- `io/` : gestion des entrées/sorties (série, terminal)
- `config/` : fichiers de configuration OpenOCD et linker script
- `examples/` : programmes de test et d’exemple

## Compilation

Le projet utilise GCC ARM (`arm-none-eabi-gcc`). Pour compiler :

```sh
make
```

## Flash et débogage

Utilisez OpenOCD avec la configuration fournie dans `config/` :

```sh
openocd -f config/openocd.cfg
```

## Exécution d’un exemple

Pour lancer un exemple, modifiez le point d’entrée dans le linker ou le Makefile pour pointer vers le fichier souhaité dans `examples/`.


