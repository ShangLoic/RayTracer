# README - Configuration de la Scène 3D (`scene.cfg`)

Ce fichier `scene.cfg` configure une scène 3D avec des caméras, des objets, des primitives géométriques et des lumières. Voici une explication détaillée de sa structure et de ses fonctionnalités.

---

## 📌 **Structure du Fichier**

Le fichier est divisé en plusieurs sections principales :

### 1. **`camera`**
Configure les paramètres de la caméra virtuelle :
- **`resolution`** : Définit la largeur (`width`) et la hauteur (`height`) de l'image rendue (ici, 1920x1080).
- **`origin`** : Position de la caméra dans l'espace 3D (`x`, `y`, `z`).
- **`vector`** : Direction vers laquelle la caméra pointe.
- **`fieldOfView`** : Angle de vue en degrés (ici, 72°).

---

### 2. **`objects`**
Charge des modèles 3D externes au format `.obj` :
- **`obj`** : Liste d'objets avec leur chemin d'accès (ex. : `"objects/mita.obj"`).

---

### 3. **`scenes`**  
Inclut d'autres fichiers de scène (`scene2.cfg`, `otherscene.cfg`) pour une organisation modulaire.

---

### 4. **`primitives`**  
Définit des formes géométriques de base avec leurs propriétés :

#### **`sphere`**
- **`origin`** : Centre de la sphère (`x`, `y`, `z`).
- **`r`** : Rayon.
- **`color`** : Couleur RGB (ex. : `{ r = 255; g = 64; b = 64; }` pour du rouge).

#### **`plane`**
- **`axis`** : Axe d'alignement (`"X"`, `"Y"`, ou `"Z"`).
- **`position`** : Position le long de l'axe.
- **`color`** : Couleur.

#### **`cone`**
- **`origin`** : Position de la base.
- **`r`** : Rayon de la base.
- **`h`** : Hauteur.
- **`transparency`** : Niveau de transparence (0 = opaque, 1 = invisible).

#### **`cylinder`**, **`doublecone`**
Similaires au `cone`, avec des spécificités géométriques.

#### **`triangle`**
- **`origin`** : Coordonnées des trois sommets (`x`, `y`, `z`).
- **`normal`** : Vecteur normal pour l'éclairage.

---

### 5. **`lights`**  
Configure les sources lumineuses :

#### **`ambientlight`**
- **`intensity`** : Force de la lumière ambiante (0 = éteinte, 1 = maximale).
- **`color`** : Couleur RGB.

#### **`directionallight`**
- **`direction`** : Vecteur de la lumière directionnelle.
- **`intensity`** : Force.

#### **`pointlight`**
- **`direction`** : Position de la lumière ponctuelle.
- **`intensity`** : Force.

---

## 🛠 **Utilisation**
1. **Chargement des objets** :  
   Placez les fichiers `.obj` dans le dossier `objects/` et référencez-les dans `objects`.

2. **Modularité** :  
   Utilisez `scenes` pour diviser une scène complexe en sous-fichiers.

3. **Réglages des lumières** :  
   Ajustez `intensity` et `color` pour l'ambiance souhaitée.

4. **Primitives** :  
   Ajoutez/modifiez des formes avec leurs paramètres géométriques et de couleur.

---

## 📝 **Notes**
- Les couleurs sont en RGB (`0-255`).
- Les coordonnées 3D suivent un repère classique (`x`, `y`, `z`).
- Les chemins de fichiers (ex. : `"objects/mita.obj"`) doivent être valides.