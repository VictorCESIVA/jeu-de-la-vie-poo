#include "Rendu3D.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace {

struct Point3D {
    float x;
    float y;
    float z;
};

struct VoxelTrie {
    int x;
    int y;
    int z;
    float profondeur;
};

struct FaceCube {
    Point3D normale;
    Point3D coins[4];
    float luminosite;
};

const float DEMI_VOXEL = 0.43f;

const FaceCube FACES_CUBE[6] = {
    {{1, 0, 0}, {{DEMI_VOXEL, -DEMI_VOXEL, -DEMI_VOXEL}, {DEMI_VOXEL, DEMI_VOXEL, -DEMI_VOXEL},
                 {DEMI_VOXEL, DEMI_VOXEL, DEMI_VOXEL}, {DEMI_VOXEL, -DEMI_VOXEL, DEMI_VOXEL}}, 0.74f},
    {{-1, 0, 0}, {{-DEMI_VOXEL, -DEMI_VOXEL, DEMI_VOXEL}, {-DEMI_VOXEL, DEMI_VOXEL, DEMI_VOXEL},
                  {-DEMI_VOXEL, DEMI_VOXEL, -DEMI_VOXEL}, {-DEMI_VOXEL, -DEMI_VOXEL, -DEMI_VOXEL}}, 0.70f},
    {{0, 1, 0}, {{-DEMI_VOXEL, DEMI_VOXEL, DEMI_VOXEL}, {DEMI_VOXEL, DEMI_VOXEL, DEMI_VOXEL},
                 {DEMI_VOXEL, DEMI_VOXEL, -DEMI_VOXEL}, {-DEMI_VOXEL, DEMI_VOXEL, -DEMI_VOXEL}}, 1.00f},
    {{0, -1, 0}, {{-DEMI_VOXEL, -DEMI_VOXEL, -DEMI_VOXEL}, {DEMI_VOXEL, -DEMI_VOXEL, -DEMI_VOXEL},
                  {DEMI_VOXEL, -DEMI_VOXEL, DEMI_VOXEL}, {-DEMI_VOXEL, -DEMI_VOXEL, DEMI_VOXEL}}, 0.52f},
    {{0, 0, 1}, {{-DEMI_VOXEL, -DEMI_VOXEL, DEMI_VOXEL}, {DEMI_VOXEL, -DEMI_VOXEL, DEMI_VOXEL},
                 {DEMI_VOXEL, DEMI_VOXEL, DEMI_VOXEL}, {-DEMI_VOXEL, DEMI_VOXEL, DEMI_VOXEL}}, 0.86f},
    {{0, 0, -1}, {{DEMI_VOXEL, -DEMI_VOXEL, -DEMI_VOXEL}, {-DEMI_VOXEL, -DEMI_VOXEL, -DEMI_VOXEL},
                  {-DEMI_VOXEL, DEMI_VOXEL, -DEMI_VOXEL}, {DEMI_VOXEL, DEMI_VOXEL, -DEMI_VOXEL}}, 0.64f}
};

Point3D tournerPoint(Point3D p, float cosY, float sinY, float cosX, float sinX) {
    const float x1 = p.x * cosY + p.z * sinY;
    const float z1 = -p.x * sinY + p.z * cosY;
    const float y2 = p.y * cosX - z1 * sinX;
    const float z2 = p.y * sinX + z1 * cosX;
    return {x1, y2, z2};
}

sf::Vector2f projeter(Point3D p, float distance, float focale, float cx, float cy) {
    const float denom = std::max(1.0f, distance - p.z);
    const float echelle = focale / denom;
    return sf::Vector2f(cx + p.x * echelle, cy - p.y * echelle);
}

sf::Color couleurVoxel(int y, int taille, float luminosite) {
    const float t = (taille > 1) ? static_cast<float>(y) / static_cast<float>(taille - 1) : 0.5f;
    const float r = (24.0f + 42.0f * t) * luminosite;
    const float g = (195.0f + 35.0f * t) * luminosite;
    const float b = (135.0f + 75.0f * t) * luminosite;
    return sf::Color(
        static_cast<sf::Uint8>(std::min(255.0f, r)),
        static_cast<sf::Uint8>(std::min(255.0f, g)),
        static_cast<sf::Uint8>(std::min(255.0f, b)));
}

void ajouterCadreCube(sf::VertexArray& aretes, float demi, sf::Color couleur,
                      float cosY, float sinY, float cosX, float sinX,
                      float distance, float focale, float cx, float cy) {
    const Point3D sommets[8] = {
        {-demi, -demi, -demi}, {demi, -demi, -demi}, {demi, demi, -demi}, {-demi, demi, -demi},
        {-demi, -demi, demi},  {demi, -demi, demi},  {demi, demi, demi},  {-demi, demi, demi}};
    const int paires[12][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}};

    sf::Vector2f projetes[8];
    for (int i = 0; i < 8; ++i) {
        projetes[i] = projeter(tournerPoint(sommets[i], cosY, sinY, cosX, sinX),
                               distance, focale, cx, cy);
    }

    for (const auto& paire : paires) {
        aretes.append(sf::Vertex(projetes[paire[0]], couleur));
        aretes.append(sf::Vertex(projetes[paire[1]], couleur));
    }
}

}  // namespace

void Rendu3D::tourner(float deltaX, float deltaY) {
    rotationAuto_ = false;
    angleY_ += deltaX * 0.008f;
    angleX_ = std::max(-1.35f, std::min(1.35f, angleX_ + deltaY * 0.008f));
}

void Rendu3D::zoomer(float deltaMolette) {
    distance_ = std::max(12.0f, std::min(45.0f, distance_ - deltaMolette * 1.5f));
}

void Rendu3D::basculerRotationAuto() {
    rotationAuto_ = !rotationAuto_;
}

bool Rendu3D::rotationAuto() const {
    return rotationAuto_;
}

void Rendu3D::mettreAJour(float dtSecondes) {
    if (rotationAuto_) {
        angleY_ += 0.35f * dtSecondes;
    }
}

void Rendu3D::afficher(sf::RenderWindow& fenetre, const Grille3D& grille,
                       const sf::FloatRect& zone) const {
    const float cosY = std::cos(angleY_);
    const float sinY = std::sin(angleY_);
    const float cosX = std::cos(angleX_);
    const float sinX = std::sin(angleX_);

    const float cx = zone.left + zone.width / 2.0f;
    const float cy = zone.top + zone.height / 2.0f;
    const float focale = std::min(zone.width, zone.height) * 0.95f;
    const int taille = grille.taille();
    const float demi = static_cast<float>(taille) * 0.5f;

    sf::VertexArray cadre(sf::Lines);
    const sf::Color couleurCadre = grille.estTorique() ? sf::Color(56, 189, 248)
                                                       : sf::Color(71, 85, 105);
    ajouterCadreCube(cadre, demi, couleurCadre, cosY, sinY, cosX, sinX,
                     distance_, focale, cx, cy);
    fenetre.draw(cadre);

    std::vector<VoxelTrie> voxels;
    for (int z = 0; z < taille; ++z) {
        for (int y = 0; y < taille; ++y) {
            for (int x = 0; x < taille; ++x) {
                if (!grille.estVivante(x, y, z)) {
                    continue;
                }
                const Point3D centre{static_cast<float>(x) + 0.5f - demi,
                                     static_cast<float>(y) + 0.5f - demi,
                                     static_cast<float>(z) + 0.5f - demi};
                const Point3D rot = tournerPoint(centre, cosY, sinY, cosX, sinX);
                voxels.push_back({x, y, z, rot.z});
            }
        }
    }

    // Algorithme du peintre : on dessine du plus éloigné au plus proche de la caméra.
    std::sort(voxels.begin(), voxels.end(),
              [](const VoxelTrie& a, const VoxelTrie& b) {
                  return a.profondeur < b.profondeur;
              });

    sf::VertexArray faces(sf::Quads);
    sf::VertexArray aretes(sf::Lines);
    const sf::Color couleurArete(15, 23, 42, 180);

    // Dessin voxel par voxel (du plus loin au plus proche) pour que les faces avant
    // masquent correctement les arêtes des voxels situés derrière.
    for (const VoxelTrie& v : voxels) {
        faces.clear();
        aretes.clear();

        const Point3D base{static_cast<float>(v.x) + 0.5f - demi,
                           static_cast<float>(v.y) + 0.5f - demi,
                           static_cast<float>(v.z) + 0.5f - demi};
        const Point3D centreRot = tournerPoint(base, cosY, sinY, cosX, sinX);
        const Point3D versCamera{-centreRot.x, -centreRot.y, distance_ - centreRot.z};

        for (const FaceCube& f : FACES_CUBE) {
            const Point3D normRot = tournerPoint(f.normale, cosY, sinY, cosX, sinX);
            const float produit = normRot.x * versCamera.x +
                                  normRot.y * versCamera.y +
                                  normRot.z * versCamera.z;
            if (produit <= 0.0f) {
                continue;
            }

            const sf::Color couleur = couleurVoxel(v.y, taille, f.luminosite);
            sf::Vector2f pts[4];
            for (int i = 0; i < 4; ++i) {
                const Point3D sommet{base.x + f.coins[i].x,
                                     base.y + f.coins[i].y,
                                     base.z + f.coins[i].z};
                pts[i] = projeter(tournerPoint(sommet, cosY, sinY, cosX, sinX),
                                  distance_, focale, cx, cy);
                faces.append(sf::Vertex(pts[i], couleur));
            }
            for (int i = 0; i < 4; ++i) {
                aretes.append(sf::Vertex(pts[i], couleurArete));
                aretes.append(sf::Vertex(pts[(i + 1) % 4], couleurArete));
            }
        }

        fenetre.draw(faces);
        fenetre.draw(aretes);
    }
}
