# CHECKPOINT — Migration Windows native du RayTracer

**Date du checkpoint :** 28 novembre 2026  
**Projet :** RayTracer — Epitech  
**Objectif :** Migration multiplateforme Linux → Windows natif  
**État général :** Portabilité et compilation Windows largement réalisées. Le runtime Windows a commencé à être validé : les DLL de plugins sont chargées, les creators sont récupérés, les objets Light sont créés et leurs setters fonctionnent. Le programme atteint désormais le chargement du modèle OBJ, où une erreur d'ouverture de fichier est rencontrée.  
**Prochaine action :** Diagnostiquer l'ouverture de `objects/Akali Kda.obj` (existence réelle, chemin résolu, méthode d'ouverture), puis poursuivre les tests fonctionnels progressivement.

---

# 1. Contexte et objectif

Le RayTracer est un projet C++ Epitech initialement développé et utilisé sous Linux. La migration vise à le rendre compilable et exécutable nativement sous Windows, sans créer deux versions distinctes ni réécrire le moteur.

Principes :
- une base de code C++ commune ;
- C++17 ;
- architecture et fonctionnalités préservées ;
- différences OS isolées ;
- validation progressive, avec compilation et tests après chaque modification ;
- maintien du fonctionnement Linux et prévention des régressions ;
- ne pas confondre compilation réussie et fonctionnement complet au runtime.

Plateformes :
| Plateforme | Environnement |
|---|---|
| Linux | GCC, CMake, dépendances système |
| Windows | Visual Studio, MSVC, CMake, vcpkg |
| Windows target | x64 natif, sans WSL |
| Standard | C++17 |

---

# 2. Architecture du projet

Le projet est réparti en targets CMake, dont :
- `raytracer_math`
- `raytracer_core`
- `raytracer_primitives`
- `raytracer_lights`
- `raytracer_scene`
- `raytracer_bvh`
- `raytracer_error`
- `raytracer_factory`
- `raytracer_dynamic`
- `raytracer_objloader`
- `raytracer_parser`
- `raytracer_writer`
- `raytracer`

Les plugins dynamiques sont organisés par catégorie :
- `plugins/primitives`
- `plugins/lights`
- `plugins/scenes`

Les primitives, lumières et scènes concrètes sont chargées à l'exécution plutôt que toutes intégrées directement à l'exécutable.

---

# 3. Environnement et dépendances

## Linux
- GCC 13.3.0
- CMake 3.28.3
- C++17
- SFML 2.6.1
- libconfig++ 1.5

Configuration et exécution Linux validées avant et après les adaptations de migration mentionnées dans le checkpoint précédent. Aucun problème de régression Linux n'a été constaté au cours des validations rapportées.

## Windows
- Windows 10 x64
- Visual Studio Community 2026 — 18.10.2
- MSVC 19.51.36260
- Toolset 14.51.36231
- Windows SDK 10.0.26100.0
- CMake 4.2.1
- Git 2.52.0
- SFML 2.6.1
- libconfig 1.8.2
- vcpkg autonome dans `C:\\dev\\vcpkg`
- toolchain : `C:\\dev\\vcpkg\\scripts\\buildsystems\\vcpkg.cmake`
- triplet : `x64-windows`
- baseline vcpkg : `1460b31b08c42cc2e9ac2c79f45ec8707e2675e`

Le projet utilise vcpkg en Manifest Mode avec `vcpkg.json` et `vcpkg-configuration.json`.

Dossier de build Windows : `build-windows`.

Commande de compilation validée :
```powershell
cmake --build .\\build-windows --config Release --parallel
```

La configuration CMake native et la compilation complète sous MSVC x64 sont validées.

---

# 4. CMake et dépendances externes

Le projet utilise CMake (minimum 3.20) et C++17. La découverte des dépendances varie selon la plateforme :
- Linux : PkgConfig ;
- Windows : `find_package()` avec les packages CMake installés via vcpkg.

Deux targets d'interface centralisent les dépendances :
- `raytracer_sfml`
- `raytracer_libconfig`

Corrections CMake précédemment appliquées :
1. **ObjLoader** : ajout de la dépendance `raytracer_libconfig` à la target `raytracer_objloader`, pour propager les include directories de libconfig.
2. **Scene** : ajout de `raytracer_sfml` à `raytracer_scene` et correction de la propagation de SFML Audio, nécessaire notamment pour `SFML/Audio.hpp`.

Ces corrections ont permis de terminer la compilation Windows. Les dépendances sont découvertes et linkées correctement pendant la configuration/build. Leur fonctionnement runtime complet (DLL et ressources nécessaires) doit encore être vérifié.

Ne pas refaire la configuration vcpkg ou CMake sans raison concrète.

---

# 5. Portabilité OS et chemins

## 5.1 Chargement dynamique

La couche `Utils::Libso` encapsule le chargement des bibliothèques :
- Windows : `LoadLibraryA`, `GetProcAddress`, `FreeLibrary` ;
- Linux : `dlopen`, `dlsym`, `dlclose`.

La Factory utilise cette abstraction afin que le code métier ne dépende pas directement des APIs OS.

Les extensions recherchées sont :
- `.dll` sous Windows ;
- `.so` sous Linux.

La Factory localise les plugins à partir du dossier de l'exécutable, puis des catégories `plugins/lights`, `plugins/primitives`, et `plugins/scenes`.

## 5.2 Résolution des paths

Le projet s'appuie sur `std::filesystem` pour manipuler les chemins. Le Parser dispose d'une résolution (`resolvePath`) qui prend notamment en compte le contexte de configuration et des chemins alternatifs déjà implémentés.

Points qui restent à auditer/tester sous Windows :
- chemins absolus et relatifs ;
- chemins de config et ressources résolus par rapport à la configuration ;
- exécution depuis un répertoire courant différent ;
- espaces dans les noms ;
- caractères Unicode ;
- chemins des plugins et DLL dépendantes ;
- séparateurs `/` et `\\` ;
- OBJ et scènes secondaires.

Le fait que `std::filesystem` soit portable ne garantit pas que chaque chemin produit par la logique applicative soit correct.

---

# 6. Plugins et creators

## 6.1 Exports

Une abstraction d'export est utilisée via `src/Utils/Platform/Platform.hpp` et `RAYTRACER_PLUGIN_EXPORT`, afin de définir les exports selon la plateforme.

Les creators de plugins sont identifiés selon la convention `create_<plugin_name>`.

Plugins générés sous Windows (DLL) :
- Lumières : `AmbientLight`, `DirectionalLight`, `PointLight`
- Primitives : `Cone`, `Cylinder`, `Disk`, `DoubleCone`, `InfiniteCone`, `InfiniteCylinder`, `InfiniteDoubleCone`, `Plane`, `Sphere`, `Triangle`
- Scène : `Scene`

La compilation des DLL est validée. Leur chargement runtime a désormais été démontré pour les lumières utilisées dans la scène de test. L'export de tous les symboles reste à vérifier indépendamment si nécessaire.

## 6.2 Problème creators `unique_ptr` et correction pointeurs bruts

### Problème rencontré

Les plugins exportaient des creators retournant des pointeurs bruts, par exemple :
```cpp
extern "C" {
    Light::ILight *create_AmbientLight()
    {
        return new Light::AmbientLight();
    }
}
```

Mais les types attendus par les maps de la Factory étaient initialement des fonctions retournant `std::unique_ptr<T>` :
```cpp
std::unique_ptr<Light::ILight>(*)()
```

Cette différence de signature de fonction constitue un contrat binaire incohérent entre la Factory et les plugins. Le retour d'un type C++ non trivial comme `std::unique_ptr` à travers une frontière de module est également une interface ABI fragile et non adaptée à l'objectif d'interopérabilité des creators.

### Correction appliquée

L'objectif était de conserver les plugins et leur interface de création en pointeurs bruts, puis de reprendre la propriété côté code C++ de la Factory.

Les maps de creators ont été adaptées pour stocker :
```cpp
std::map<std::string, Primitive::IPrimitive *(*)()> _primitivesCreator;
std::map<std::string, Light::ILight *(*)()> _lightsCreator;
std::map<std::string, IScene *(*)()> _scenesCreator;
```

Les types de creators utilisés au chargement sont désormais correspondants :
```cpp
using func_t = Primitive::IPrimitive *(*)();
using func_t = Light::ILight *(*)();
using func_t = IScene *(*)();
```

La fonction générique `Factory::create()` a été ajustée pour :
1. retrouver le creator associé au nom ;
2. vérifier qu'il existe ;
3. appeler le creator ;
4. vérifier que le pointeur retourné n'est pas nul ;
5. encapsuler immédiatement le pointeur dans un `std::unique_ptr<T>`.

Conceptuellement :
```cpp
T *rawObject = creator();

if (!rawObject)
    throw Utils::Error(Utils::ErrorType::UNKNOWN);

return std::unique_ptr<T>(rawObject);
```

La map est également passée par référence constante au lieu d'être copiée à chaque création.

### Validation runtime obtenue

Avant cette correction, le lancement Windows s'arrêtait pendant l'initialisation de la lumière, autour du premier setter de `LightBuilder` (`setColor`). Après alignement des signatures des creators et encapsulation du pointeur brut côté Factory, ce crash a disparu.

Les logs du runtime confirment :
- Factory construite ;
- plugins lumières/primitives/scènes chargés ;
- creator `AmbientLight` appelé et pointeur obtenu non nul ;
- `setColor`, `setIntensity`, `setVector`, `setOrigin` exécutés ;
- même séquence validée pour `DirectionalLight` ;
- `initLights()` terminé ;
- `initPrimitives()` terminé.

**Cette correction est validée au runtime pour les lumières utilisées dans la scène de test.** Elle ne signifie pas encore que tous les creators (primitives, scènes, etc.) ont été testés individuellement.

---

# 7. Factory : état et audit restant

La Factory charge les plugins et enregistre les creators dans des maps. Ses méthodes publiques `createPrimitive`, `createLight`, `createScene` continuent de retourner des `std::unique_ptr`, ce qui permet de conserver une gestion RAII côté application.

La Factory et les plugins ont été compilés sous Windows et la création des lumières est maintenant validée en runtime.

## Risques restant à examiner

### A. Durée de vie des modules DLL
Les objets plugins possèdent potentiellement une vtable et des méthodes/destructeurs dont le code se trouve dans la DLL. La DLL doit donc rester chargée tant que les objets issus de celle-ci sont utilisés ou détruits.

Les Builders créent actuellement des Factory locales (par exemple `LightBuilder::build()` construit une Factory locale). Le Core possède également sa propre Factory. Sous Windows, `LoadLibrary`/`FreeLibrary` fonctionnent par comptage de références du module : le simple fait qu'une Factory locale soit détruite ne prouve pas que la DLL soit déchargée immédiatement si une autre référence de module subsiste. Il faut donc éviter de conclure à un bug sans tracer précisément les handles, mais la gestion de lifetime reste un audit important.

### B. Ownership des objets
Les creators retournent un pointeur brut. La Factory l'encapsule dans un `unique_ptr`, ce qui est attendu pour éviter les fuites. Vérifier que :
- chaque retour de creator est transféré une seule fois ;
- les objets ne sont pas supprimés manuellement en plus du `unique_ptr` ;
- les destructeurs virtuels des interfaces (`ILight`, `IPrimitive`, `IScene`) sont corrects ;
- le runtime MSVC est cohérent entre l'exécutable et les plugins.

### C. ABI / frontière plugin
L'utilisation de pointeurs bruts simplifie le retour de fonction au niveau ABI, mais l'interface reste une interface C++ (classes virtuelles, types C++, méthodes). Ce n'est pas une ABI universellement stable entre compilateurs ou versions. Exécutable et DLL doivent être construits avec un toolchain/configuration compatibles. Le `extern "C"` porte principalement sur le linkage et le nom du symbole ; il ne rend pas automatiquement tous les types C++ échangés ABI-indépendants.

---

# 8. Parser et scènes

Le Parser lit les fichiers de configuration via libconfig++ et initialise :
- caméra ;
- lumières ;
- primitives ;
- import OBJ ;
- scènes secondaires.

Les fichiers impliqués comprennent notamment `src/Utils/Parser/Parser.cpp` et `Parser.hpp`.

Le Parser Windows a été compilé. Le lancement runtime a validé les étapes `fillCamera`, `initLights` et `initPrimitives` sur la scène utilisée. Le Parser atteint désormais `initobj()` (chargement OBJ), puis échoue sur l'ouverture du fichier OBJ.

Le chargement de scènes secondaires n'a pas encore été validé au runtime Windows.

---

# 9. ObjLoader : problème actuellement rencontré

## Erreur observée

L'exécution de :
```powershell
.\\build-windows\\Release\\raytracer.exe .\\scenes\\otherscene.cfg "-SFML"
```

produit les logs suivants (résumé) :
```text
[DEBUG][Parser] Before initobj
[ERROR] Exception caught: Failed to open OBJ file:
C:\\Projects\\CAU\\Image_Processing\\RayTracer\\objects/Akali Kda.obj
```

Le programme passe auparavant :
- la construction du Core ;
- la construction de la Factory ;
- la création de la Scene ;
- la lecture de la config ;
- `fillCamera()` ;
- `initLights()` ;
- les setters de `AmbientLight` et `DirectionalLight` ;
- `initPrimitives()`.

Il échoue donc à l'étape d'import OBJ.

## Audit préliminaire — hypothèses, non confirmées

Le chemin affiché combine des séparateurs (`objects/Akali Kda.obj`), mais Windows accepte généralement les deux séparateurs. Ce mélange n'est pas à lui seul la preuve de l'erreur.

Les causes possibles à vérifier :
1. Le fichier n'existe pas exactement à l'emplacement construit.
2. Le nom, l'extension, les espaces ou la casse diffèrent.
3. La résolution du path (Parser, scène/config, ObjLoader) produit un emplacement incorrect.
4. Le flux de fichier (`std::ifstream` ou mécanisme équivalent) n'arrive pas à ouvrir le chemin.
5. Le chemin est converti ou transmis incorrectement entre `std::filesystem::path`, `std::string` et l'API d'ouverture, notamment si Unicode est impliqué.

## Vérifications demandées, pas encore effectuées/confirmées

Depuis la racine du projet PowerShell :
```powershell
Test-Path "C:\\Projects\\CAU\\Image_Processing\\RayTracer\\objects\\Akali Kda.obj"
Get-Item "C:\\Projects\\CAU\\Image_Processing\\RayTracer\\objects\\Akali Kda.obj"
Get-ChildItem .\\objects
```

Si le fichier existe, inspecter le code du loader et le chemin qui lui est transmis :
```powershell
Get-ChildItem .\\src -Recurse -Include *.cpp,*.hpp |
    Select-String -Pattern "Failed to open OBJ file"
```

Puis consulter `ObjLoader.cpp/.hpp` et le code Parser qui appelle l'import OBJ. Ne pas modifier les paths avant d'avoir établi si le fichier existe et où le chemin est construit.

---

# 10. CMake et erreurs de compilation corrigées précédemment

La compilation Windows complète a été atteinte après les corrections suivantes :

## 10.1 Creators retournant `std::unique_ptr`
Problème : MSVC signalait les erreurs C2526/C2562 sur les creators exportés.

Correction : les creators de plugins ont été adaptés pour retourner des pointeurs bruts (`T*`). La Factory a ensuite été adaptée à ce contrat, avec conversion en `std::unique_ptr` côté application.

État : compilation corrigée et création des lumières testée au runtime.

## 10.2 Include libconfig manquant dans ObjLoader
Erreur : `libconfig.h++` introuvable lors de la compilation d'ObjLoader.

Cause : propagation de la dépendance `raytracer_libconfig` absente de la target `raytracer_objloader`.

Correction : ajout de la dépendance CMake.

État : compilation corrigée.

## 10.3 Include SFML Audio manquant dans Scene
Erreur : `SFML/Audio.hpp` introuvable.

Cause : dépendance SFML Audio/target d'interface non propagée correctement à `raytracer_scene`.

Correction : linkage de `raytracer_scene` à `raytracer_sfml` et configuration de la dépendance Audio.

État : compilation corrigée.

---

# 11. Progression historique

| Étape | État |
|---|---|
| Audit architecture et portabilité | Terminé |
| Migration du build vers CMake | Terminé |
| Factorisation math/core/primitives/lights/scene/BVH | Terminé |
| Abstraction du chargement dynamique Linux/Windows | Adaptation et compilation terminées |
| Portabilité des chemins | Adaptations réalisées, tests Windows runtime encore incomplets |
| Parser et scènes secondaires | Adaptations et compilation réalisées ; runtime Windows partiel |
| ObjLoader | Compilation réalisée ; runtime Windows en diagnostic |
| CMake et dépendances externes | Configurés Linux/Windows |
| Environnement Windows natif | Configuré |
| Compilation complète MSVC x64 | Validée |
| DLL plugins générées | Validé |
| Chargement runtime des plugins | Validé pour la scène de test |
| Factory / creators Lights | Création et setters Lights validés |
| Primitives | `initPrimitives()` franchi, création/usage détaillé à tester |
| Chargement OBJ Windows | En échec sur `Akali Kda.obj` |
| Rendu final Windows | Pas encore validé |

---

# 12. État détaillé des plateformes

## Linux

| Fonctionnalité | État |
|---|---|
| CMake | Validé |
| Compilation | Validée |
| Exécution | Validée |
| Plugins dynamiques | Validés |
| Factory | Validée |
| Parser | Validé |
| Scènes secondaires | Validées |
| OBJ | Validé |
| BVH | Validé |
| SFML | Validée |
| libconfig++ | Validée |
| Régression suite aux changements | Aucune régression rapportée |

## Windows — MSVC x64

| Fonctionnalité | État |
|---|---|
| Environnement MSVC/SDK | Validé |
| vcpkg et dépendances | Installés et découverts |
| Configuration CMake | Validée |
| Compilation complète | Validée |
| Exécutable | Présent et lancé |
| DLL plugins générées | Validé |
| Chargement des plugins | Validé sur la scène de test |
| Factory creators Lights | Validé au runtime |
| Setters Lights | Validés au runtime |
| Parser / caméra | Étape franchie |
| `initLights()` | Validé |
| `initPrimitives()` | Étape franchie |
| OBJ | Échec d'ouverture de `Akali Kda.obj` |
| Scènes secondaires | À tester |
| BVH | Runtime à valider |
| Rendu final | Non validé |
| Distribution runtime | Non validée |

---

# 13. Roadmap restante

## Phase A — Diagnostiquer le fichier OBJ (priorité immédiate)
- [ ] Vérifier `Test-Path` pour le chemin exact.
- [ ] Vérifier le nom réel du fichier et le contenu du dossier `objects`.
- [ ] Si le fichier existe, inspecter le chemin construit par le Parser.
- [ ] Inspecter l'ouverture du fichier dans ObjLoader.
- [ ] Identifier si la cause est le fichier absent, path incorrect, conversion ou ouverture.
- [ ] Corriger de manière ciblée.
- [ ] Recompiler et relancer.
- [ ] Valider que `initobj()` passe.

## Phase B — Continuer le runtime Windows
- [ ] Parsing de la scène complet.
- [ ] Création et utilisation des primitives.
- [ ] Chargement OBJ.
- [ ] Scènes secondaires.
- [ ] BVH.
- [ ] Rendu SFML et/ou génération de fichier.
- [ ] Vérifier la destruction propre et l'absence de crash à la fermeture.

## Phase C — Audit runtime/architecture
- [ ] Tracer les durées de vie Factory, Libso, Builders et objets plugin.
- [ ] Vérifier que les DLL restent chargées tant que des objets les utilisent.
- [ ] Vérifier ownership et absence de double-delete/leaks.
- [ ] Vérifier les destructeurs virtuels.
- [ ] Vérifier les exports de toutes les DLL si nécessaire.
- [ ] Vérifier les dépendances runtime SFML/MSVC.

## Phase D — Tests de robustesse Windows
- [ ] Chemins relatifs et absolus.
- [ ] Répertoire de travail différent du dossier projet.
- [ ] Espaces dans les chemins.
- [ ] Unicode si nécessaire.
- [ ] Scènes secondaires.
- [ ] Résolution de DLL dépendantes.
- [ ] Test de lancement depuis un environnement propre.

## Phase E — Régression Linux et finalisation
- [ ] Recompiler Linux après les modifications runtime communes.
- [ ] Relancer une scène connue.
- [ ] Comparer les résultats de rendu lorsque pertinent.
- [ ] Vérifier les plugins.
- [ ] Documenter les fichiers runtime nécessaires à la distribution.
- [ ] Confirmer la migration multiplateforme.

---

# 14. Workflow de travail à conserver

Continuer de manière incrémentale :
1. Définir le problème précis.
2. Auditer les fichiers concernés avant modification.
3. Distinguer faits, hypothèses et causes confirmées.
4. Proposer une correction minimale.
5. Ne pas toucher les composants déjà validés sans raison.
6. Compiler.
7. Tester la fonctionnalité impactée.
8. Lire les logs.
9. Valider l'étape avant d'avancer.
10. Vérifier Linux si une modification commune peut provoquer une régression.

Pour les audits :
- privilégier des commandes PowerShell natives sous Windows ;
- scripts d'audit en lecture seule avant changements ;
- ne pas lancer de refonte globale ;
- ne pas refaire CMake/vcpkg sans problème concret.

---

# 15. Instructions de reprise

À la reprise, considérer comme acquis :
- CMake Linux/Windows est en place.
- Les dépendances sont configurées.
- vcpkg autonome est fonctionnel.
- La compilation complète Windows MSVC x64 est validée.
- Les DLL plugins sont générées.
- Le runtime Windows charge les plugins sur la scène test.
- La Factory a été corrigée pour utiliser les creators à pointeurs bruts (`T*`) et convertir immédiatement en `std::unique_ptr<T>` côté code C++.
- `AmbientLight` et `DirectionalLight` sont créées avec succès.
- Leurs setters passent.
- `initLights()` et `initPrimitives()` passent.
- Le programme échoue actuellement dans `initobj()` à l'ouverture de `objects/Akali Kda.obj`.

Ne pas reprendre les étapes de configuration ou compilation déjà terminées sauf si un nouveau problème les remet en cause.

**Action de reprise exacte :** demander/faire exécuter les vérifications PowerShell d'existence du fichier OBJ, puis inspecter `ObjLoader.cpp/.hpp` et la construction du path côté Parser si le fichier existe. Continuer ensuite la validation runtime Windows de façon séquentielle.

---

# 16. Conclusion du checkpoint

La migration Windows est passée de la préparation du système et de la compilation à la validation runtime.

La compilation complète native Windows est validée. Les plugins DLL sont chargés dans le processus et la création des lumières fonctionne désormais. Le crash précédemment observé autour de `setColor()` a disparu après l'alignement des signatures de creators de la Factory sur les pointeurs bruts retournés par les plugins.

Le programme traverse maintenant l'initialisation caméra, lumières et primitives et atteint l'import OBJ. Le problème actuel est une ouverture de fichier échouée sur :

`C:\\Projects\\CAU\\Image_Processing\\RayTracer\\objects/Akali Kda.obj`

La cause exacte n'est pas encore établie. Le prochain travail doit se concentrer sur l'existence du fichier, la résolution de son chemin et le code d'ouverture du loader OBJ, puis reprendre les tests runtime jusqu'au rendu complet.

**État final : compilation Windows validée, chargement et création des plugins Lights validés au runtime, import OBJ actuellement bloquant, rendu complet non encore validé.**
