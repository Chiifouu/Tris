===================================================================================
                README - Projet Algo-Struct : Recherche de triplets 
===================================================================================

MERABET
Chifaa



Sujet 3 : Triplets connectés.

-----------------------------------------------------------------------------------

FICHIERS UTILISÉS :

- projet.c
- liste.c
- liste.h
- test.c
- test.h
- fct.c

------------------------------------------------------------------------------------


COMPILATION ET EXÉCUTION :

1. Compilation du programme principale :
    gcc projet.c liste.c -o projet
    ./projet

    Le programme :
   - détecte les triplets d'ordinateurs,
   - affiche ceux qui comportent une lettre aléatoire,
   - Contient un mini-jeu de devinette du plus sociable.


2. Compilations des tests :
    gcc test.c fct.c -o test
    ./test

    Les tests valident les fonctions :
    - areConnected()
    - findUniqueCompunters()
    - le début du main(), avec triplets.



Librairie utilisée : Listes chaînées qui stock dynamiquement des triplets trouvés.






