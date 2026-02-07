SUPÉMON WORLD CLI

Projet : 1CDEV - SUPINFO World CLI Gaming

Langage : C

Auteur : [EVRADE]

Date : Janvier 2026

 Description
Supémon World est une reprise en Console (CLI) du célèbre jeu Pokémon. Ce projet a pour but de développer un jeu de rôle (RPG) en langage C en respectant des contraintes techniques strictes (gestion mémoire, fichiers, algorithmes).

Le jeu permet de créer un personnage, choisir un partenaire, combattre des monstres sauvages, gérer son inventaire, acheter/vendre des objets et sauvegarder sa progression.

 Installation & Compilation
Prérequis
Un compilateur C (GCC recommandé).
Un terminal.
Compilation
Ouvrez votre terminal dans le dossier contenant les fichiers sources et exécutez la commande suivante :

gcc main.c game.c init.c combat.c save.c -o supemon -lm
Note : L'option -lm est nécessaire pour lier la librairie mathématique utilisée dans certains calculs.

Exécution
Linux / macOS :
bash

./supemon
Windows :
bash

supemon.exe
🎮 Guide Utilisateur
Début du jeu
Nouvelle Partie : Entrez votre nom et choisissez l'un des 3 starters (Supmander, Supasaur, Supirtle).
Charger Partie : Charge la dernière sauvegarde depuis le fichier save.sup.
Menu Hub (Ville)
Une fois en jeu, vous avez accès aux options suivantes :

Aller dans le sauvage : Lance un combat aléatoire.
Boutique : Acheter (Potions, Super Potions, Rare Candys) ou vendre des objets.
Centre Supémon : Soigne toute votre équipe gratuitement.
Quitter : Sauvegarde automatiquement et quitte le jeu.
Guide de Combat
Le combat fonctionne au tour par tour.

Actions disponibles :

Attaquer : Utilise l'attaque principale pour infliger des dégâts.
Changer de Supémon : Permuter avec un autre Supémon de l'équipe (passe le tour).
Utiliser Objet : Utiliser une potion de l'inventaire (passe le tour).
Fuir : Tenter de s'enfuir du combat.
Capturer : Tenter de capturer l'ennemi avec une SupémonBall (ne fonctionne pas si l'ennemi est en bonne santé).
Documentation Technique

Architecture du Projet
Le projet est divisé en modules pour assurer une séparation des responsabilités :

structures.h : Définition des structures de données (Player, Supemon, Move, Item).
init.c : Fonctions de création et d'initialisation des entités (starters, ennemis, objets).
game.c : Logique de l'interface utilisateur (menus, hub, gestion des flux).
combat.c : Moteur de combat (calculs de dégâts, IA, gestion des tours).
save.c : Gestion de la persistance des données (fichiers binaires).
Structures de Données
Supémon
La structure Supemon gère les statistiques de manière complexe :

Base Stats (base_hp, base_attack, etc.) : Référence pour le calcul de niveau et le rétablissement après combat.
Current Stats (hp, attack, etc.) : Valeurs modifiées en temps réel (dégâts subis, buffs/debuffs).
L'utilisation de float pour les statistiques permet de gérer les pourcentages précis avant arrondi.
Algorithmes Implémentés
1. Arrondi Aléatoire (Random Rounding)
Conformément au sujet, le résultat d'une division de dégâts n'est pas arrondi à l'entier le plus proche.

Règle : 50% de chance d'arrondir au supérieur, 50% à l'inférieur.
Fonction : random_round().
2. Calcul des Dégâts
Dégâts = Launcher_Attack x Move_Damage / Target_Defense

3. Esquive et Précision
Chance de réussite = Launcher_Accuracy / (Launcher_Accuracy + Target_Evasion) + 0.1

4. Capture
Chance de capture = (Enemy_MaxHP - Enemy_HP) / Enemy_MaxHP - 0.5

Note : Si le résultat est négatif, la capture est impossible (ennemi trop fort).
5. Niveaux et XP
XP requis pour niveau 2 : 500.
XP requis pour niveaux suivants : +1000 par niveau.
Level Up : Toutes les statistiques (HP, Atk, Def, Eva, Acc, Spd) sont augmentées de 30% avec la gestion de l'arrondi aléatoire.
Persistance (Sauvegarde)
Méthode : Fichiers Binaires (fwrite, fread).

Pour simplifier l'écriture et la lecture, nous sauvegardons directement la structure Player complète dans un fichier binaire (save.sup). Cela garantit la sauvegarde de toutes les données (nom, équipe, inventaire, argent, XP) en une seule opération, assurant une cohérence des données.

 Contenu
Supémons Implémentés (3 starters)
Supmander : Type Feu. Équilibré. Capacités : Scratch, Grawl.
Supasaur : Type Plante. Haute esquive. Capacités : Pound, Foliage.
Supirtle : Type Eau. Haute défense. Capacités : Pound, Shell.
Objets Implémentés (3)
Potion : Restaure 5 HP (100 Coins).
Super Potion : Restaure 10 HP (300 Coins).
Rare Candy : Ajoute un niveau à un Supémon (700 Coins).
