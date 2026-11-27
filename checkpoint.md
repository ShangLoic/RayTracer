# CHECKPOINT — Migration Windows du RayTracer

**Date du checkpoint :** 26 novembre 2026  
**Projet :** RayTracer — Epitech  
**Objectif :** Migration multiplateforme Linux → Windows natif  
**État général :** Migration Linux préparatoire largement avancée — compilation et exécution Linux validées après les dernières modifications CMake.  
**Prochaine phase :** Finalisation de la portabilité des dépendances CMake, préparation de l'environnement Windows, puis compilation et validation natives sous Windows.

---

# 1. Contexte et objectif du projet

## 1.1 Projet

Le projet est un RayTracer développé en C++ dans le cadre du cursus Epitech.

Il possède une architecture modulaire comprenant notamment :

- un moteur de raytracing ;
- une bibliothèque mathématique ;
- des primitives géométriques ;
- des sources lumineuses ;
- une gestion des scènes ;
- un système de plugins dynamiques ;
- un parser de fichiers de configuration ;
- un importeur de fichiers OBJ ;
- un BVH pour l'accélération des intersections ;
- un système de rendu graphique utilisant SFML.

Le projet a initialement été développé et utilisé sous Linux.

## 1.2 Objectif de la migration

L'objectif est de rendre le RayTracer compilable et exécutable nativement sous Windows, tout en conservant son fonctionnement actuel sous Linux.

Il ne s'agit pas de créer deux versions du projet, ni de réécrire le moteur pour Windows.

L'objectif est de conserver :

- une seule base de code C++ ;
- une seule architecture globale ;
- une logique métier commune ;
- les mêmes fonctionnalités de rendu ;
- le même fonctionnement des scènes et des plugins ;
- une configuration CMake commune, adaptée selon la plateforme lorsque cela est nécessaire.

### Plateformes ciblées

| Plateforme | Environnement |
|---|---|
| Linux | GCC, CMake, bibliothèques système |
| Windows | Visual Studio, MSVC, CMake |
| Standard C++ | C++17 |

La cible Windows est une compilation native, et non une compilation Linux exécutée via WSL.

## 1.3 Principes de migration

Les principes suivis pendant le travail sont :

1. **Préserver l'existant.** Chaque changement doit éviter les régressions Linux.
2. **Portabilité avant complexité.** Préférer les fonctionnalités standard du C++17 lorsqu'elles suffisent.
3. **Abstraction ciblée.** Isoler les différences OS plutôt que disperser les conditions de compilation dans tout le projet.
4. **Architecture conservée.** Les bibliothèques et plugins existants restent séparés.
5. **Validation progressive.** Une couche est modifiée, compilée, puis testée avant de passer à la suivante.
6. **Ne pas confondre compilation et validation fonctionnelle.** Un projet qui compile sous Linux n'est pas nécessairement compatible Windows.
7. **Ne pas dégrader Linux pour faciliter Windows.** Les deux plateformes doivent rester opérationnelles.

---

# 2. Architecture générale du projet

Le projet a été progressivement structuré autour de bibliothèques CMake séparées, au lieu de dépendre uniquement d'une compilation globale.

## 2.1 Vue d'ensemble

Architecture simplifiée :

    raytracer (executable)
    |
    +-- raytracer_math
    |
    +-- raytracer_core
    |     +-- Camera
    |     +-- Ray
    |     +-- Math
    |
    +-- raytracer_primitives
    |
    +-- raytracer_lights
    |
    +-- raytracer_scene
    |
    +-- raytracer_bvh
    |
    +-- raytracer_error
    |
    +-- raytracer_factory
    |
    +-- raytracer_dynamic
    |
    +-- raytracer_objloader
    |
    +-- raytracer_parser
    |
    +-- raytracer_writer

Des plugins dynamiques sont compilés séparément et chargés à l'exécution.

Cette séparation permet de mieux contrôler :

- les dépendances ;
- le linkage ;
- les responsabilités des composants ;
- la compilation des plugins ;
- les adaptations spécifiques à Windows.

## 2.2 Bibliothèques CMake

### `raytracer_math`

Bibliothèque mathématique statique.

Contient notamment :

- `AMath`
- `Color`
- `Matrix`
- `Point3D`
- `Rotation3D`
- `Vector3D`

Sources :

    src/Math/

Cette bibliothèque constitue une base utilisée par le moteur et les autres composants.

---

### `raytracer_core`

Bibliothèque statique contenant le cœur du raytracing.

Sources :

- `src/RayTracer/Camera.cpp`
- `src/RayTracer/Ray.cpp`

Dépendance principale :

    raytracer_math

---

### `raytracer_primitives`

Contient la logique de base des primitives géométriques.

Sources :

- `src/Primitives/APrimitive.cpp`
- `src/Primitives/PrimitiveBuilder/PrimitiveBuilder.cpp`

Dépend de :

    raytracer_core

Les primitives concrètes sont implémentées sous forme de plugins.

---

### `raytracer_lights`

Contient les abstractions et les mécanismes de construction des lumières.

Sources :

- `src/Light/ALight.cpp`
- `src/Light/LightBuilder/LightBuilder.cpp`

Dépend de :

    raytracer_core

Les lumières concrètes sont également extensibles via des plugins.

---

### `raytracer_scene`

Contient la gestion des scènes.

Source :

    src/Scene/Scene.cpp

Dépend de :

- `raytracer_primitives`
- `raytracer_lights`

---

### `raytracer_bvh`

Bibliothèque dédiée à l'accélération des intersections.

Le BVH (Bounding Volume Hierarchy) organise les objets dans une structure hiérarchique de volumes englobants afin de réduire le nombre d'intersections nécessaires lors du calcul des rayons.

Sources principales :

- `src/BVH/BVHNode/`
- `src/BVH/BoundingBox/`

---

### `raytracer_error`

Gestion des erreurs et exceptions propres au projet.

---

### `raytracer_factory`

Gestion de la création des objets/plugins et centralisation des mécanismes de construction.

La Factory permet notamment d'utiliser les créateurs exportés par les plugins dynamiques.

---

### `raytracer_dynamic`

Abstraction de chargement dynamique des bibliothèques.

Implémentation centrale :

    src/Utils/Libso/Libso.cpp

Cette bibliothèque isole les mécanismes propres au système d'exploitation.

---

### `raytracer_objloader`

Gestion de l'importation des fichiers OBJ.

L'objectif est de conserver une gestion portable des fichiers, chemins et objets importés, sans dépendance à des APIs POSIX spécifiques.

---

### `raytracer_parser`

Gestion de la configuration des scènes et des objets.

Source principal :

    src/Utils/Parser/Parser.cpp

Il utilise libconfig++ et interagit notamment avec :

- la Factory ;
- les Builders ;
- les plugins ;
- les scènes ;
- l'importation OBJ ;
- les scènes secondaires.

---

### `raytracer_writer`

Gestion de la sortie du RayTracer et de l'écriture des résultats.

---

# 3. Architecture des plugins

## 3.1 Principe

Les primitives, lumières et scènes sont extensibles à travers des plugins dynamiques.

Les plugins ne sont pas tous compilés directement dans l'exécutable principal.

Ils sont chargés à l'exécution par le système de chargement dynamique, puis leurs fonctions de création sont utilisées par la Factory.

Cela implique plusieurs contraintes importantes pour Windows :

- les plugins Linux sont des fichiers `.so` ;
- les plugins Windows seront des fichiers `.dll` ;
- les fonctions exportées doivent être accessibles depuis le programme principal ;
- les plugins doivent être compilés avec une ABI compatible avec le programme qui les charge ;
- les dépendances des DLL doivent être résolues au runtime ;
- les plugins doivent rester chargés tant que leurs objets utilisent du code provenant de ces modules.

## 3.2 Organisation des plugins

Les répertoires de sortie prévus par CMake sont :

    build/
    └── plugins/
        ├── primitives/
        ├── lights/
        └── scenes/

### Plugins de primitives

Exemples de plugins correspondant aux objets géométriques du projet.

Ils sont générés dans :

    ${PROJECT_BINARY_DIR}/plugins/primitives

### Plugins de lumières

Ils sont générés dans :

    ${PROJECT_BINARY_DIR}/plugins/lights

### Plugin de scène

Le plugin de scène est un cas particulier.

Le target :

    plugin_scene

est généré dans :

    ${PROJECT_BINARY_DIR}/plugins/scenes

Il embarque plusieurs sources du projet, notamment des composants de scène, primitives, lumières, Factory, Libso, ObjLoader et BVH.

Il possède donc un linkage plus large que les plugins classiques.

## 3.3 Génération des plugins dans CMake

Les plugins utilisent des targets de type :

    MODULE

Le helper CMake de création des plugins gère notamment :

- les include directories ;
- le linkage des bibliothèques nécessaires ;
- les répertoires de sortie ;
- les catégories de plugins ;
- la génération des modules dynamiques.

Les plugins classiques utilisent les bibliothèques nécessaires à leurs catégories, notamment :

- `raytracer_primitives`
- `raytracer_core`
- `raytracer_math`
- `raytracer_bvh`
- `raytracer_lights` lorsque nécessaire.

Le plugin scène possède un linkage particulier et embarque un ensemble plus large de sources.

Les noms de fichiers générés sont adaptés à la plateforme, sans préfixe Linux `lib` pour les plugins lorsque le CMake configure `PREFIX ""`.

---

# 4. Points techniques clés de la migration

# 4.1 Chargement dynamique des bibliothèques

C'est l'un des points les plus importants de la migration.

Linux utilise notamment :

- `dlopen`
- `dlsym`
- `dlclose`

Windows utilise :

- `LoadLibraryA`
- `GetProcAddress`
- `FreeLibrary`

Ces APIs remplissent des rôles équivalents, mais elles ne sont pas interchangeables.

La migration a donc isolé ces différences dans la couche de chargement dynamique.

## Architecture retenue

Le code appelant ne doit pas avoir besoin de connaître les détails de l'OS.

La couche `Libso` est chargée de gérer :

- l'ouverture d'une bibliothèque ;
- la récupération d'une fonction exportée ;
- la fermeture de la bibliothèque ;
- la sélection de l'API appropriée en fonction de la plateforme.

Schématiquement :

    Factory
      |
      v
    Libso
      |
      +-- Windows
      |     LoadLibraryA()
      |     GetProcAddress()
      |     FreeLibrary()
      |
      +-- Linux
            dlopen()
            dlsym()
            dlclose()

## Gestion des extensions

Les extensions sont sélectionnées selon la plateforme :

- Windows : `.dll`
- Linux : `.so`

La Factory cherche les plugins dans les répertoires correspondant à leur catégorie.

La recherche ne doit pas dépendre du répertoire de travail arbitraire de l'utilisateur.

Elle s'appuie sur une résolution liée à l'emplacement de l'exécutable et à la structure prévue des plugins.

## Point de vigilance : durée de vie des plugins

Un plugin dynamique contient du code exécuté par les objets qu'il crée.

Un objet créé par un plugin peut notamment posséder :

- une vtable pointant vers le module ;
- un destructeur défini dans le plugin ;
- des méthodes définies dans le plugin ;
- des références à des fonctions ou ressources du module.

Il est donc impératif que le plugin ne soit pas déchargé tant que ces objets existent.

Une éventuelle destruction prématurée de la `Libso` pourrait entraîner :

- un crash lors d'un appel virtuel ;
- un crash lors de la destruction de l'objet ;
- un comportement indéfini.

**Ce point constitue un risque architectural à vérifier explicitement**, notamment lors des tests Windows et de l'analyse des durées de vie Factory / Builders / objets produits.

---

# 4.2 Export des fonctions de création des plugins

Les plugins doivent exposer leurs fonctions de création au programme principal.

Une abstraction d'export a été mise en place :

    src/Utils/Platform/Platform.hpp

Elle contient notamment le mécanisme :

    RAYTRACER_PLUGIN_EXPORT

Ce mécanisme permet de différencier les attributs d'exportation selon la plateforme.

Sous Windows, l'export repose notamment sur :

    __declspec(dllexport)

Sous Linux, le comportement reste compatible avec la génération des plugins partagés.

Les fonctions de création des plugins sont exportées de manière à pouvoir être récupérées par la Factory.

## Contrat des creators

La Factory utilise les noms de fonctions de création correspondant aux plugins.

Le schéma est de type :

    create_<plugin_name>

Par exemple, la Factory recherche le symbole attendu pour le plugin chargé.

Les signatures des fonctions de création ont été harmonisées pendant la migration.

Les exports des creators ont été vérifiés sous Linux.

**Le mécanisme d'export Windows reste à valider sur des DLL natives.**

---

# 4.3 Factory

La Factory est responsable de la découverte, du chargement et de l'utilisation des plugins.

Son fonctionnement général :

1. Identifier les catégories de plugins.
2. Localiser les répertoires des plugins.
3. Parcourir les modules disponibles.
4. Filtrer les fichiers selon leur extension.
5. Charger les modules.
6. Récupérer les fonctions creators exportées.
7. Enregistrer les creators.
8. Permettre la création des objets à partir de leur type.

Elle ne doit pas dépendre directement d'une API spécifique à Linux.

Le chargement effectif est délégué à la couche `Libso`.

Les modifications de cette architecture ont été compilées et testées sous Linux.

---

# 4.4 Gestion des chemins et du filesystem

Les chemins sont un point sensible entre Linux et Windows.

Différences classiques :

Linux :

    /home/user/project/scenes/example.cfg

Windows :

    C:\Users\user\project\scenes\example.cfg

Les chemins ne doivent pas être manipulés avec des concaténations supposant uniquement `/`.

Le projet utilise les outils standard C++17, notamment :

    std::filesystem

Cette abstraction permet de manipuler :

- chemins ;
- répertoires ;
- fichiers ;
- extensions ;
- chemins absolus ;
- chemins relatifs ;
- existence des fichiers.

## Résolution des chemins

La migration a notamment pris en compte :

- les chemins de scènes ;
- les scènes secondaires ;
- les fichiers OBJ ;
- les chemins relatifs aux fichiers de configuration ;
- l'exécution depuis un autre répertoire ;
- la résolution des ressources par rapport au projet ou à l'exécutable.

Un travail a été effectué sur la résolution des chemins du Parser, notamment via :

    Utils::Parser::resolvePath(...)

Les scénarios de chemins externes et de scènes secondaires ont été testés sous Linux.

## Point de vigilance Windows

Il reste à vérifier :

- les chemins contenant des espaces ;
- les chemins avec des caractères Unicode ;
- les chemins absolus Windows ;
- les chemins relatifs ;
- les chemins avec séparateurs mélangés ;
- le comportement lorsque le RayTracer est exécuté depuis un répertoire différent de celui du projet ;
- les chemins des plugins et des DLL.

La compatibilité avec `std::filesystem` ne garantit pas à elle seule que tous les chemins utilisés dans le projet sont corrects.

---

# 4.5 Parser et scènes secondaires

Le Parser utilise libconfig++ pour lire les configurations.

Le projet doit conserver les fonctionnalités existantes :

- chargement de la configuration principale ;
- création des primitives ;
- création des lumières ;
- création des scènes ;
- chargement des modèles OBJ ;
- chargement de scènes secondaires ;
- résolution des chemins des ressources.

Les mécanismes de chargement des scènes secondaires ont été examinés et adaptés.

Les fonctions concernées comprennent notamment :

    initOtherScene(...)
    fillOtherScene(...)

Les fichiers de configuration et les scènes externes doivent continuer à être accessibles quel que soit le système.

Les fonctionnalités de parsing et de chargement ont été testées sous Linux après les adaptations.

---

# 4.6 Importation OBJ

L'OBJ Loader a été inclus dans le travail de portabilité.

Points concernés :

- lecture de fichiers ;
- gestion des chemins ;
- ouverture des fichiers ;
- parsing des données géométriques ;
- utilisation des primitives et composants mathématiques.

La compatibilité Linux a été conservée.

L'import OBJ sous Windows reste à tester dans l'environnement natif.

---

# 4.7 SFML

SFML est utilisée pour les fonctionnalités graphiques et audio du projet.

Version actuellement utilisée et identifiée sous Linux :

    SFML 2.6.1

Composants détectés :

- Graphics
- Window
- System

Le projet utilise notamment les headers :

- Audio
- Graphics
- Window
- System

SFML fournit les fonctionnalités de fenêtre, de rendu et de système utilisées par le projet.

La migration ne vise pas à remplacer SFML, mais à garantir que la dépendance peut être installée, découverte, liée et exécutée sous Windows.

---

# 4.8 libconfig++

La bibliothèque libconfig++ est utilisée par le Parser pour les fichiers de configuration.

Version actuellement détectée sous Linux :

    libconfig++ 1.5

Le projet utilise notamment :

    #include <libconfig.h++>

Elle doit être disponible sous Windows avec :

- ses headers ;
- ses bibliothèques ;
- une configuration CMake compatible ;
- un linkage compatible avec MSVC.

La compilation Linux actuelle confirme que le linkage libconfig++ est toujours fonctionnel après les modifications CMake.

---

# 5. Historique des étapes de migration

Les étapes ci-dessous représentent le travail réalisé au cours des différentes sessions.

Les validations mentionnées correspondent aux validations Linux effectuées pendant la migration, sauf mention contraire.

## Étape 1 — Analyse initiale de l'architecture

**Statut : TERMINÉ**

Analyse de la structure originale du projet.

Identification des éléments à rendre portables :

- Makefile ;
- compilation ;
- linkage ;
- bibliothèques ;
- plugins ;
- chargement dynamique ;
- paths ;
- Parser ;
- dépendances OS.

Définition de l'objectif : Windows natif tout en préservant Linux.

---

## Étape 2 — Migration vers CMake

**Statut : TERMINÉ — VALIDÉ SOUS LINUX**

Mise en place de CMake comme système de build principal.

Configuration initiale validée avec :

- CMake 3.28.3 ;
- GCC 13.3.0 ;
- C++17.

Le projet a été progressivement séparé en bibliothèques et targets.

La compilation du projet via CMake a été validée sous Linux.

---

## Étape 3 — Factorisation de la bibliothèque mathématique

**Statut : TERMINÉ — VALIDÉ**

Création de la bibliothèque :

    raytracer_math

Elle contient les composants mathématiques du projet.

Cette séparation permet d'éviter la duplication des sources et de structurer les dépendances du moteur.

---

## Étape 4 — Factorisation du cœur RayTracer

**Statut : TERMINÉ — VALIDÉ**

Création de :

    raytracer_core

Sources :

- Camera
- Ray

Dépendance :

    raytracer_math

Compilation et linkage validés.

---

## Étape 5 — Factorisation des primitives

**Statut : TERMINÉ — VALIDÉ**

Création de :

    raytracer_primitives

Intégration de :

- APrimitive ;
- PrimitiveBuilder.

Dépendance sur le cœur RayTracer.

---

## Étape 6 — Factorisation des lumières

**Statut : TERMINÉ — VALIDÉ**

Création de :

    raytracer_lights

Intégration de :

- ALight ;
- LightBuilder.

Dépendance sur le cœur.

---

## Étape 7 — Factorisation de la scène

**Statut : TERMINÉ — VALIDÉ**

Création de :

    raytracer_scene

Dépendance sur :

- primitives ;
- lights.

---

## Étape 8 — Factorisation BVH et autres composants

**Statut : TERMINÉ — VALIDÉ**

Organisation des composants BVH et des autres bibliothèques du projet.

Les targets nécessaires à la compilation globale ont été structurés dans CMake.

---

## Étape 9 — Chargement dynamique Linux / Windows

**Statut : TERMINÉ CÔTÉ CODE — VALIDÉ SOUS LINUX**

Mise en place de la séparation des APIs dynamiques.

Linux :

    dlopen
    dlsym
    dlclose

Windows :

    LoadLibraryA
    GetProcAddress
    FreeLibrary

La logique est isolée dans `Libso`.

Compilation et fonctionnement Linux validés.

Le chargement dynamique Windows n'a pas encore été testé nativement.

---

## Étape 10 — Factory et creators des plugins

**Statut : TERMINÉ — VALIDÉ SOUS LINUX**

Adaptation du système de Factory.

Travail effectué sur :

- découverte des plugins ;
- chargement des modules ;
- récupération des creators ;
- signatures des creators ;
- compatibilité des exports ;
- correspondance des noms de symboles.

Les creators exportés ont été vérifiés sous Linux.

---

## Étape 11 — Export des plugins

**Statut : TERMINÉ CÔTÉ CODE — VALIDÉ SOUS LINUX**

Création / adaptation de l'abstraction d'export :

    RAYTRACER_PLUGIN_EXPORT

Fichier associé :

    src/Utils/Platform/Platform.hpp

Les exports des creators ont été audités et le mécanisme Linux est fonctionnel.

L'export natif Windows doit encore être vérifié sur les DLL générées.

---

## Étape 12 — CMake et targets des plugins

**Statut : TERMINÉ — VALIDÉ SOUS LINUX**

Les plugins ont été intégrés dans le système de build CMake.

Le système gère :

- la génération des targets dynamiques ;
- les dépendances ;
- les répertoires de sortie ;
- les catégories de plugins ;
- les propriétés des modules.

Les répertoires prévus sont :

    plugins/primitives
    plugins/lights
    plugins/scenes

Les plugins sont compilés et fonctionnels sous Linux.

---

## Étape 13 — Portabilité des chemins

**Statut : TERMINÉ CÔTÉ ADAPTATIONS — VALIDÉ SOUS LINUX**

Travail sur :

- `std::filesystem` ;
- chemins absolus et relatifs ;
- résolution des fichiers ;
- chemins de scènes ;
- scènes secondaires ;
- OBJ ;
- exécution depuis des répertoires externes.

Les scénarios de chemins ont été vérifiés sous Linux.

---

## Étape 14 — Parser et scènes secondaires

**Statut : TERMINÉ CÔTÉ ADAPTATIONS — VALIDÉ SOUS LINUX**

Audit et adaptation du Parser.

Les scénarios liés aux scènes secondaires ont été examinés et validés.

Les fonctions de chargement de scènes secondaires restent opérationnelles.

---

## Étape 15 — Audit des dépendances et APIs système

**Statut : TERMINÉ — AUDIT RÉALISÉ**

Audit des usages de :

- APIs POSIX ;
- appels système ;
- chargement de fichiers ;
- `dlopen` ;
- chemins ;
- fichiers ;
- dépendances C++ ;
- SFML ;
- libconfig++.

Les APIs non portables identifiées ont été prises en compte dans la migration.

L'objectif était de réduire les dépendances directes aux mécanismes Linux et d'isoler les différences dans les couches appropriées.

---

## Étape 16 — Portabilité du CMake et des dépendances externes

**STATUT : PARTIELLEMENT TERMINÉ — LINUX VALIDÉ, WINDOWS EN ATTENTE**

Cette étape vise à éliminer la dépendance exclusive à la découverte des packages Linux via PkgConfig, afin de préparer la configuration native sous Windows.

Dépendances identifiées :

| Dépendance | Version Linux | Utilisation |
|---|---|---|
| SFML | 2.6.1 | Graphique, fenêtre, système |
| libconfig++ | 1.5 | Parsing des configurations |

### Travail réalisé

Le CMake a été adapté pour différencier la découverte des dépendances selon la plateforme.

- Sous Linux, les dépendances sont toujours découvertes via PkgConfig.
- Sous Windows, une branche dédiée utilise `find_package()`.
- Des targets d'interface ont été créées pour abstraire les dépendances :
  - `raytracer_sfml`
  - `raytracer_libconfig`
- Les targets du projet ne doivent plus dépendre directement des targets `PkgConfig::SFML` ou `PkgConfig::LIBCONFIG`.
- Le linkage des dépendances a été uniformisé via les targets d'interface.

### Targets modifiées

Les targets suivantes ont été adaptées pour utiliser les abstractions de dépendances :

- `raytracer_parser` → `raytracer_libconfig`
- `plugin_scene` → `raytracer_libconfig` et `raytracer_sfml`
- `raytracer` → `raytracer_libconfig`

### Validation

Après ces modifications :

- [x] Configuration CMake Linux.
- [x] Compilation complète Linux.
- [x] Exécution du RayTracer sous Linux.
- [x] Absence de régression constatée.

### État restant

La branche Windows du CMake n'a pas encore été testée nativement.

Il reste à vérifier :

- les packages CMake réellement disponibles sous Windows ;
- les noms des targets exportées par SFML ;
- les targets libconfig++ ;
- la compatibilité des versions installées ;
- le linkage MSVC ;
- la résolution des DLL au runtime.

Cette étape est donc validée côté Linux, mais reste incomplète pour Windows.

---

# 6. État actuel du projet

## 6.1 Ce qui fonctionne actuellement

Sous Linux :

- [x] Projet configuré avec CMake.
- [x] C++17.
- [x] Compilation du projet.
- [x] Architecture de bibliothèques séparées.
- [x] Linkage des composants.
- [x] Plugins dynamiques.
- [x] Chargement dynamique via `Libso`.
- [x] Factory fonctionnelle.
- [x] Creators des plugins.
- [x] Export des creators.
- [x] Résolution des plugins.
- [x] Résolution des chemins.
- [x] Parser.
- [x] Scènes secondaires.
- [x] Import OBJ.
- [x] BVH.
- [x] SFML.
- [x] libconfig++.
- [x] Abstraction des dépendances externes via des targets CMake d'interface.
- [x] Séparation de la découverte des dépendances selon la plateforme.
- [x] Linkage Linux via les targets d'abstraction.
- [x] Compilation après les dernières modifications CMake.
- [x] Exécution après les dernières modifications CMake.

## 6.2 Ce qui n'a pas encore été validé

Sous Windows natif :

- [ ] Installation des dépendances.
- [ ] Configuration CMake avec MSVC.
- [ ] Compilation de toutes les bibliothèques.
- [ ] Compilation des plugins.
- [ ] Génération des DLL.
- [ ] Export des creators.
- [ ] Chargement des plugins par `LoadLibraryA`.
- [ ] Récupération des symboles par `GetProcAddress`.
- [ ] Résolution des DLL dépendantes.
- [ ] Exécution du programme.
- [ ] Chargement d'une scène.
- [ ] Chargement des primitives.
- [ ] Chargement des lumières.
- [ ] Chargement des scènes secondaires.
- [ ] Import OBJ.
- [ ] Rendu complet.
- [ ] Vérification des fichiers générés.
- [ ] Absence de régression Linux après validation Windows.

---

# 7. Environnement Linux actuel

Environnement utilisé pour la migration :

| Outil | Version |
|---|---|
| GCC | 13.3.0 |
| CMake | 3.28.3 |
| C++ | C++17 |
| SFML | 2.6.1 |
| libconfig++ | 1.5 |

Dépendances découvertes via PkgConfig :

    sfml-graphics
    sfml-window
    sfml-system
    libconfig++

Les bibliothèques sont actuellement installées sur le système Linux.

Le cache CMake Linux contient des chemins locaux, par exemple :

    /usr/include
    /usr/lib/x86_64-linux-gnu

Ces chemins sont spécifiques à l'environnement Linux et ne doivent pas être réutilisés comme configuration Windows.

---

# 8. État du CMake

## 8.1 Paramètres globaux

Le projet utilise :

    cmake_minimum_required(VERSION 3.20)

    project(RayTracer
        VERSION 1.0
        LANGUAGES CXX
    )

    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)

    set(CMAKE_POSITION_INDEPENDENT_CODE ON)

Le projet nécessite donc le C++17.

Le Position Independent Code est activé globalement.

## 8.2 Dépendances

La découverte des dépendances externes est désormais différenciée selon la plateforme.

### Linux

Les dépendances sont découvertes via PkgConfig :

- SFML : `sfml-graphics`, `sfml-window`, `sfml-system`
- libconfig++ : `libconfig++`

Les targets importées par PkgConfig sont encapsulées dans des targets d'interface CMake.

### Windows

La branche Windows utilise une découverte via `find_package()`.

Les targets et packages actuellement prévus sont :

- SFML : `find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)`
- libconfig++ : `find_package(libconfig++ CONFIG REQUIRED)`

Les noms de targets utilisés dans cette branche restent à vérifier dans un environnement Windows réel.

### Abstraction des dépendances

Deux targets d'interface ont été créées :

```cmake
raytracer_sfml
raytracer_libconfig
```

Elles centralisent le linkage des dépendances externes.

Les targets internes du projet doivent utiliser ces abstractions plutôt que référencer directement les targets propres à un système de découverte de dépendances.

### Validation actuelle

- [x] Configuration CMake Linux.
- [x] Découverte Linux des dépendances.
- [x] Linkage via les targets d'interface.
- [x] Compilation Linux.
- [x] Exécution Linux.

### Validation restante

- [ ] Vérifier les targets CMake SFML sous Windows.
- [ ] Vérifier la target libconfig++ sous Windows.
- [ ] Configurer CMake sous Windows.
- [ ] Valider le linkage avec MSVC.
- [ ] Valider la résolution des dépendances dynamiques au runtime.

## 8.3 Targets CMake

Les targets principales sont :

    raytracer_math
    raytracer_core
    raytracer_primitives
    raytracer_lights
    raytracer_scene
    raytracer_bvh
    raytracer_error
    raytracer_factory
    raytracer_dynamic
    raytracer_objloader
    raytracer_parser
    raytracer_writer
    raytracer

Des targets supplémentaires existent pour les plugins.

L'architecture est déjà séparée et ne doit pas être refactorisée inutilement dans la prochaine étape.

---

# 9. Risques et points de vigilance

## 9.1 ABI et compilateur

GCC et MSVC ne partagent pas nécessairement la même ABI.

Même si les bibliothèques compilent, il faut éviter de mélanger :

- plugins compilés avec des compilateurs incompatibles ;
- DLL compilées avec des configurations différentes ;
- conventions d'export/import incorrectes ;
- runtimes C++ incompatibles.

Les plugins doivent être compilés dans un environnement cohérent avec le RayTracer.

---

## 9.2 Export des symboles

Les creators doivent être visibles dans les DLL.

Il faudra vérifier les exports avec un outil Windows tel que :

    dumpbin /EXPORTS plugin.dll

Puis confirmer que les noms exportés correspondent exactement aux noms recherchés par la Factory.

---

## 9.3 Résolution des DLL

Le chargement du plugin principal ne garantit pas que ses dépendances sont trouvées.

Une DLL de plugin peut dépendre de :

- SFML ;
- runtime MSVC ;
- autres DLL ;
- composants internes.

Windows doit pouvoir résoudre ces dépendances au moment du chargement.

---

## 9.4 Durée de vie des objets/plugins

La Factory et la Libso doivent conserver les modules chargés suffisamment longtemps.

Ne pas décharger un plugin alors que des objets issus de celui-ci sont encore utilisés.

C'est un point important à vérifier dans la gestion des destructions et des ownerships.

---

## 9.5 Configuration CMake

Les targets CMake importées varient selon :

- la version du package ;
- le gestionnaire de packages ;
- la configuration de compilation ;
- la version de SFML ;
- le package libconfig++.

Il ne faut pas supposer que le nom d'une target Linux sera identique sur Windows.

---

## 9.6 SFML

La version actuelle Linux est SFML 2.6.1.

Il faudra éviter de migrer accidentellement vers SFML 3 durant cette phase, car cela pourrait introduire des changements d'API indépendants de la migration Windows.

La priorité est la portabilité, pas la mise à jour des dépendances.

---

## 9.7 Fichiers générés

Les dossiers `build/`, les fichiers CMakeCache et les binaires générés sont propres à l'environnement de compilation.

Ils ne doivent pas être considérés comme des artefacts portables entre Linux et Windows.

Les anciens `.so` présents dans les dossiers de build ne sont pas des plugins Windows.

Il faut éviter de réutiliser un dossier de build Linux pour une configuration Windows.

---

# 10. Workflow de travail à conserver

Le workflow utilisé pendant la migration est volontairement progressif.

## 10.1 Audit

Lorsqu'une nouvelle couche doit être examinée :

1. Identifier précisément les fichiers concernés.
2. Créer un script d'audit en lecture seule.
3. Le script doit fonctionner avec `/bin/sh`.
4. Éviter les fonctionnalités exclusivement Bash.
5. Produire un fichier de rapport.
6. L'utilisateur exécute le script.
7. L'utilisateur transmet le rapport.
8. Analyser les données réelles avant de proposer une modification.

## 10.2 Modification

Après l'audit :

1. Proposer des modifications ciblées.
2. Ne pas réécrire des composants déjà validés.
3. Éviter les changements non nécessaires.
4. Préserver les fonctionnalités Linux.
5. Expliquer les changements et leur raison.

## 10.3 Validation

Après modification :

1. Reconfigurer CMake si nécessaire.
2. Compiler.
3. Corriger les éventuelles erreurs.
4. Tester les fonctionnalités impactées.
5. Vérifier les régressions.
6. Confirmer l'étape avant de poursuivre.

## 10.4 Commandes Linux habituelles

Configuration :

    cmake -S . -B build

Compilation :

    cmake --build build -j$(nproc)

Exécution :

    ./build/raytracer

Selon les arguments et la configuration du projet, l'exécution peut nécessiter un fichier de scène.

Il faut conserver la procédure réelle d'exécution du projet et ne pas inventer de nouveaux arguments.

---

# 11. Prochaine étape : finaliser les dépendances Windows

## Objectif

Faire en sorte que CMake puisse configurer le projet sur Windows en utilisant MSVC et des dépendances compatibles Windows.

Les dépendances à traiter :

- SFML 2.6.x ;
- libconfig++.

## 11.1 Choix recommandé : vcpkg

vcpkg est envisagé pour gérer les dépendances C++ sous Windows.

Il permet de centraliser :

- installation ;
- versions ;
- ports ;
- intégration CMake ;
- linkage ;
- architecture cible.

La migration doit cependant vérifier les targets réellement exportées par les packages installés.

## 11.2 Étapes de la prochaine phase

### Phase A — Vérification du CMake actuel

Examiner le bloc Dependencies actuellement modifié.

Vérifier :

- le branchement Linux/Windows ;
- la découverte SFML ;
- la découverte libconfig++ ;
- les targets créées ;
- les interfaces de linkage.

Ne pas refaire l'intégralité de l'audit CMake : les informations précédentes sont déjà disponibles.

### Phase B — Définir l'environnement Windows

Installer ou préparer :

- Visual Studio ;
- MSVC ;
- CMake ;
- vcpkg.

Déterminer :

- architecture (x64) ;
- mode de linkage ;
- versions de SFML et libconfig++ ;
- configuration Debug/Release.

### Phase C — Installation des dépendances

Installer les packages compatibles avec le projet.

Vérifier :

- les headers ;
- les bibliothèques ;
- les targets CMake ;
- les versions ;
- les dépendances transitives.

### Phase D — Configuration CMake native

Utiliser le toolchain vcpkg avec CMake sous Windows.

Le CMake doit parvenir à :

- détecter MSVC ;
- détecter SFML ;
- détecter libconfig++ ;
- configurer les targets ;
- générer le projet Visual Studio.

### Phase E — Compilation

Compiler :

- les bibliothèques ;
- l'exécutable ;
- les plugins.

Corriger les erreurs spécifiques à MSVC sans remettre en cause inutilement l'architecture.

### Phase F — Tests dynamiques

Tester :

- la génération des DLL ;
- leur présence dans les bons dossiers ;
- l'export des creators ;
- leur chargement ;
- la résolution des dépendances.

### Phase G — Validation fonctionnelle

Exécuter le RayTracer sur Windows.

Tester progressivement :

1. lancement ;
2. parsing d'une scène ;
3. chargement des plugins ;
4. primitives ;
5. lumières ;
6. BVH ;
7. OBJ ;
8. scènes secondaires ;
9. rendu complet ;
10. génération du résultat.

---

# 12. Roadmap complète restante

## Phase 1 — Portabilité du code

**Statut : MAJORITAIREMENT TERMINÉE**

- [x] C++17.
- [x] APIs dynamiques isolées.
- [x] Paths.
- [x] Filesystem.
- [x] Factory.
- [x] Creators.
- [x] Exports.
- [x] Plugins.
- [x] Parser.
- [x] OBJ.
- [x] Scènes secondaires.
- [x] CMake.
- [x] Compilation Linux.
- [x] Exécution Linux.

## Phase 2 — Portabilité du système de build

**Statut : AVANCÉE — VALIDÉE SOUS LINUX**

- [x] Architecture CMake.
- [x] Bibliothèques.
- [x] Plugins.
- [x] Dépendances Linux.
- [x] Séparation de la découverte des dépendances selon la plateforme.
- [x] Abstraction des dépendances via targets d'interface.
- [x] Suppression du linkage direct PkgConfig dans les targets concernées.
- [x] Compilation Linux après modifications.
- [x] Exécution Linux après modifications.
- [ ] Validation des targets Windows.
- [ ] Validation CMake Windows.
- [ ] Validation MSVC.

## Phase 3 — Préparation Windows

**Statut : NON COMMENCÉ / À FINALISER**

- [ ] Visual Studio.
- [ ] MSVC.
- [ ] vcpkg.
- [ ] SFML Windows.
- [ ] libconfig++ Windows.
- [ ] Toolchain CMake.
- [ ] Configuration x64.

## Phase 4 — Compilation Windows

**STATUT : NON COMMENCÉ**

- [ ] Configuration CMake.
- [ ] Compilation des libraries.
- [ ] Compilation de l'exécutable.
- [ ] Compilation des plugins.
- [ ] Résolution des erreurs MSVC.

## Phase 5 — Tests Windows

**STATUT : NON COMMENCÉ**

- [ ] Chargement des DLL.
- [ ] Export des symboles.
- [ ] Factory.
- [ ] Primitives.
- [ ] Lumières.
- [ ] Scènes.
- [ ] Parser.
- [ ] OBJ.
- [ ] Paths.
- [ ] Rendu.

## Phase 6 — Validation finale

**STATUT : NON COMMENCÉ**

- [ ] Exécution Windows complète.
- [ ] Comparaison du comportement Linux / Windows.
- [ ] Régression Linux.
- [ ] Vérification des dépendances distribuées.
- [ ] Vérification des plugins.
- [ ] Vérification des fichiers générés.
- [ ] Migration validée.

---

# 13. Informations importantes pour la reprise

Une nouvelle session doit considérer les informations suivantes comme acquises :

- Le projet est déjà largement adapté au fonctionnement multiplateforme côté code.
- CMake a remplacé le système de compilation initial comme système de build central.
- L'architecture en libraries est en place.
- Les plugins sont conservés.
- Le chargement dynamique est abstrait.
- Les extensions Linux ont été testées.
- La gestion des chemins a été adaptée.
- Le Parser et les scènes secondaires ont été examinés.
- OBJ a été pris en compte.
- Le système d'export des creators a été adapté.
- Les dernières modifications CMake ont été faites.
- Linux compile et exécute toujours correctement après ces modifications.
- Aucun test natif Windows n'a encore été effectué.
- Les dépendances externes sont désormais encapsulées dans deux targets CMake d'interface :
  `raytracer_sfml` et `raytracer_libconfig`.
- Les targets internes concernées ont été adaptées pour utiliser ces abstractions.
- Les références directes aux targets PkgConfig ont été retirées des targets concernées.
- La configuration, la compilation et l'exécution Linux ont été revalidées après cette dernière modification.
- Le CMake est désormais mieux préparé à accueillir une configuration native Windows.
- Les noms des targets CMake Windows restent toutefois à vérifier avec les packages réellement installés.

**Ne pas refaire ces étapes sans raison concrète.**

Les futures modifications doivent se concentrer sur les problèmes encore non validés, principalement l'environnement Windows, les dépendances, MSVC, les DLL et le runtime.

---

# 14. Instruction de reprise pour la prochaine conversation

La prochaine session doit reprendre à la préparation de l'environnement Windows et à la validation des dépendances CMake natives.

Elle doit :

1. Lire ce checkpoint.
2. Considérer la portabilité du code comme largement réalisée.
3. Ne pas refaire les audits précédemment terminés sans raison concrète.
4. Considérer le CMake comme restructuré pour différencier la découverte des dépendances Linux et Windows.
5. Considérer les targets d'interface `raytracer_sfml` et `raytracer_libconfig` comme déjà créées.
6. Considérer la compilation et l'exécution Linux comme validées après les dernières modifications.
7. Ne pas considérer la branche Windows CMake comme validée.
8. Préparer l'environnement Windows natif avec Visual Studio, MSVC et vcpkg.
9. Vérifier les packages et les targets CMake réellement exportées par les dépendances Windows.
10. Configurer le projet sous Windows.
11. Corriger les erreurs de configuration ou de compilation spécifiques à Windows de manière ciblée.
12. Valider progressivement le linkage, les plugins, les DLL et le fonctionnement du RayTracer.
13. Maintenir Linux fonctionnel après chaque changement pouvant provoquer une régression.

Le travail doit continuer de manière progressive : audit ciblé si nécessaire, modification précise, compilation, validation, puis passage à la couche suivante.

---

# 15. État final du checkpoint

**La migration est avancée, mais la compatibilité Windows native n'est pas encore validée.**

Le travail de portabilité du code, de structuration des bibliothèques et d'adaptation du système de build est largement réalisé.

Les dernières modifications CMake ont permis d'abstraire le linkage des dépendances externes et de mieux séparer leur découverte selon la plateforme. La compilation et l'exécution Linux ont été revalidées après ces modifications, sans régression constatée.

Le projet dispose désormais d'une base suffisamment structurée pour passer à la préparation de l'environnement Windows natif.

Les principaux défis restants sont :

- la préparation de l'environnement MSVC ;
- l'installation et la configuration des dépendances Windows ;
- la validation des targets CMake ;
- la première configuration et compilation native ;
- la génération et le chargement des DLL ;
- la résolution des dépendances au runtime ;
- les tests fonctionnels complets sous Windows.

**Prochaine action recommandée : préparer l'environnement Windows natif, puis vérifier les packages et les targets CMake réellement disponibles avant de lancer la première configuration Windows.**

Fin du checkpoint — 27 novembre 2026.