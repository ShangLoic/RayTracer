# 🧭 Guide — Ajout d’un nouveau type de lumière dans le Raytracer

## 📌 Structure actuelle du système d’éclairage

### 1. Fichier de base : `ALight.cpp`

Fournit les fonctionnalités communes :

- Getters/Setters pour :
  - `intensity` (`float`)
  - `color` (`Color`)
  - `origin` (`Point3D`)
  - `vector` (`Vector3D`)
- Méthode virtuelle `calculateColor()` à surcharger

### 2. Types de lumière existants

#### 🔹 `AmbientLight.cpp`
- Lumière ambiante omnidirectionnelle
- Sans position ni direction
- Couleur finale : `couleur * intensité`

#### 🔹 `PointLight.cpp`
- Source lumineuse ponctuelle
- Atténuation avec la distance
- Gestion avancée des ombres

#### 🔹 `DirectionalLight.cpp`
- Lumière directionnelle (type "soleil")
- Pas d’atténuation
- Vérification des ombres

---

## 🛠️ Étapes pour ajouter un nouveau type de lumière (ex. : Spotlight)

### 1. Création des fichiers

#### `NouvelleLight.hpp`

```cpp
#pragma once

#include "ALight.hpp"

namespace Light {

    class NouvelleLight : public ALight {
    public:
        NouvelleLight(float intensity, Color color, ...autres paramètres...);
        ~NouvelleLight() = default;

        Color calculateColor(
            const std::weak_ptr<Primitive::IPrimitive>& primitive,
            DataHits dataHit,
            std::vector<std::shared_ptr<Primitive::IPrimitive>> primitives
        ) override;

        // Méthodes spécifiques ici
    };
}
```

#### `NouvelleLight.cpp`

```cpp
#include "NouvelleLight.hpp"

// Constructeur
Light::NouvelleLight::NouvelleLight(float i, Color c, ...) {
    setIntensity(i);
    setColor(c);
    // Initialiser autres paramètres
}

// Calcul de l’éclairage
Color Light::NouvelleLight::calculateColor(...) {
    Math::Point3D P = std::get<1>(dataHit);              // Point d’intersection
    Math::Vector3D N = std::get<2>(dataHit).normalize(); // Normale

    // Direction de la lumière
    Math::Vector3D L = /* Calcul direction lumière */;

    // Éclairage de Lambert
    double dotNL = std::max(0.0, N.dot(L));

    // Gestion des ombres
    if (!primitives.empty()) {
        RayTracer::Ray shadowRay(P + N * EPSILON, L);
        // Vérification des intersections
    }

    // Couleur finale
    return Color(
        getColor().getRed() * getIntensity() * dotNL * autresFacteurs,
        getColor().getGreen() * getIntensity() * dotNL * autresFacteurs,
        getColor().getBlue() * getIntensity() * dotNL * autresFacteurs
    );
}
```

### 2. Fonctionnalités spécifiques (ex. : Spotlight)



#### 🔹 `🔧 Dans le constructeur :`

- setDirection(vector) — direction du cône
- setCutoffAngle(angle) — angle d’ouverture du cône
- setFalloff(value) — facteur d’atténuation

#### 🔹 `🔎 Dans calculateColor() :`

```cpp
double angle = acos(L.dot(-getDirection()));
if (angle > getCutoffAngle()) return BLACK;

double attenuation = pow(cos(angle), getFalloff());

```

### 3. Intégration au système

- Compiler en plugin dynamique (.so/.dll)
- Ajouter la lumière dans LightLoader.cpp
- Déclarer dans les fichiers .cfg :

```cpp
lights: {
    spotlight: (
        {
            intensity = 0.8;
            color = { r=255; g=200; b=100 };
            direction = { x=0; y=-1; z=-0.5 };
            cutoff = 30.0;   // en degrés
            falloff = 2.0;
        }
    );
}
```

### 🔄 Factory pour l'intégration dynamique

```cpp
extern "C" {
    std::unique_ptr<Light::NouvelleLight> create_NouvelleLight() {
        return std::make_unique<Light::NouvelleLight>();
    }
}
```
