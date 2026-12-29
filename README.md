# Simulation d'un rond-point

Projet de système d'exploitation, en C avec des threads POSIX. Chaque véhicule et chaque
piéton est un thread. Un garde-fou détecte et résout l'interblocage et la famine.

## Installer les outils (Ubuntu ou WSL)

    sudo apt install build-essential valgrind

## Compiler et lancer

    make            # compile
    make run        # compile et lance (Ctrl+C pour arrêter)
    make tsan       # vérifie les erreurs entre threads
    make valgrind   # vérifie la mémoire
    make clean      # supprime les fichiers compilés
