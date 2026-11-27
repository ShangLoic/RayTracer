# 🎨 Guide d'ajout d'une nouvelle primitive

## 📚 Structure existante

### Classe de base (`APrimitive.hpp`)
```cpp
class IPrimitive {
public:
    virtual DataHits hits(const Ray& ray) = 0;
    virtual Color getColor() const = 0;
    virtual float getTransparency() const = 0;
    // ... autres méthodes communes
};
```

### 🔸 Primitives existantes

| Type     | Caractéristiques             | Complexité |
| -------- | ---------------------------- | ---------- |
| Sphere   | Rayon unique, symétrique     | Simple     |
| Plane    | Surface infinie selon un axe | Simple     |
| Cylinder | Rayon + hauteur              | Moyenne    |
| Cone     | Rayon de base + hauteur      | Complexe   |


### NouvellePrimitive.hpp:

```cpp
#pragma once
#include "APrimitive.hpp"

namespace Primitive {
    class NouvellePrimitive : public IPrimitive {
    public:
        NouvellePrimitive(/* params spécifiques */);
        ~NouvellePrimitive() = default;
        
        DataHits hits(const RayTracer::Ray& ray) override;
        
        // Méthodes spécifiques
        void setSpecificParam(double value);
        
    private:
        // Données membres spécifiques
        double _specificParam;
    };
}

```

### NouvellePrimitive.cpp:

```cpp


#include "NouvellePrimitive.hpp"

Primitive::NouvellePrimitive::NouvellePrimitive(/* params */) {
    // Initialisation des paramètres
    setColor(WHITE);
    setTransparency(0.0f);
    _specificParam = /* valeur par défaut */;
}

DataHits Primitive::NouvellePrimitive::hits(const RayTracer::Ray& ray) {
    Math::Point3D intersection;
    Math::Vector3D normal;
    
    // 1. Calcul d'intersection
    double t = -1;
    // [Algorithme spécifique]
    
    // 2. Si intersection trouvée
    if (t > 0) {
        intersection = ray.getOrigin() + ray.getVector() * t;
        normal = /* calcul normale */;
        return std::make_tuple(t, intersection, normal);
    }
    
    return std::make_tuple(-1, intersection, normal);
}

// Factory pour l'intégration
extern "C" {
    std::unique_ptr<Primitive::NouvellePrimitive> create_NouvellePrimitive() {
        return std::make_unique<Primitive::NouvellePrimitive>();
    }
}

```

# 2. Exemple complet : Cube

# Cube.hpp:
```cpp

#pragma once
#include "APrimitive.hpp"

namespace Primitive {
    class Cube : public IPrimitive {
    public:
        Cube(Math::Point3D center, double size);
        ~Cube() = default;
        
        DataHits hits(const RayTracer::Ray& ray) override;
        
    private:
        double _size;
        Math::Point3D _minBound;
        Math::Point3D _maxBound;
    };
}
```
# Cube.cpp:
```cpp

#include "Cube.hpp"

Primitive::Cube::Cube(Math::Point3D center, double size) {
    _size = size;
    _minBound = center - Math::Vector3D(size/2, size/2, size/2);
    _maxBound = center + Math::Vector3D(size/2, size/2, size/2);
    setColor(WHITE);
}

DataHits Primitive::Cube::hits(const RayTracer::Ray& ray) {
    // Implémentation de l'algorithme SLAB
    double tMin = -INFINITY;
    double tMax = INFINITY;
    Math::Vector3D normal;
    
    for (int i = 0; i < 3; i++) {
        if (fabs(ray.getVector()[i]) < 1e-6) continue;
        
        double t1 = (_minBound[i] - ray.getOrigin()[i]) / ray.getVector()[i];
        double t2 = (_maxBound[i] - ray.getOrigin()[i]) / ray.getVector()[i];
        
        if (t1 > t2) std::swap(t1, t2);
        
        if (t1 > tMin) {
            tMin = t1;
            normal = Math::Vector3D();
            normal[i] = -1;
        }
        
        tMax = std::min(tMax, t2);
    }
    
    if (tMin > tMax || tMax < 0) 
        return std::make_tuple(-1, Math::Point3D(), Math::Vector3D());
        
    double t = tMin > 0 ? tMin : tMax;
    Math::Point3D intersection = ray.getOrigin() + ray.getVector() * t;
    
    return std::make_tuple(t, intersection, normal.normalize());
}
```

# 🔌 Intégration au système
## Fichier de configuration
```json

primitives: {
    cube: (
        {
            origin = { x=0, y=0, z=0 };
            size = 2.0;
            color = { r=255, g=0, b=0 };
        }
    )
}
```


### ✅ Bonnes pratiques

+ Utiliser des algorithmes optimisés pour les calculs d'intersection
+ Pré-calculer les valeurs constantes dans le constructeur
+ Gérer proprement les cas limites (rayon parallèle, etc.)
+ Documenter les équations mathématiques utilisées

### 💡 Idées de primitives

| Type    | Description                         | Algorithme recommandé |
| ------- | ----------------------------------- | --------------------- |
| Torus   | Forme de donut                      | Ray Marching          |
| Mesh    | Objet 3D à partir d’un fichier      | BVH                   |
| Fractal | Structure récursive                 | Distance Estimator    |
| CSG     | Opérations booléennes (Union, etc.) | Arbre CSG             |



## 🔍 Détails techniques clés

### Structure de retour `DataHits`
```cpp
using DataHits = std::tuple<
    double,         // distance (t)
    Math::Point3D,  // point d'intersection
    Math::Vector3D  // normale à la surface
>;
```