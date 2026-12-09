#include "Grille3D.h"

#include <algorithm>
#include <random>
#include <stdexcept>

Grille3D::Grille3D(int taille) : taille_(taille) {
    if (taille_ <= 0) {
        throw std::invalid_argument("La taille de la grille 3D doit être positive.");
    }

    const std::size_t total = static_cast<std::size_t>(taille_) *
                              static_cast<std::size_t>(taille_) *
                              static_cast<std::size_t>(taille_);
    cellules_.assign(total, 0);
    initiale_.assign(total, 0);
    chargerDemo();
}

std::size_t Grille3D::indice(int x, int y, int z) const {
    const std::size_t t = static_cast<std::size_t>(taille_);
    return (static_cast<std::size_t>(z) * t + static_cast<std::size_t>(y)) * t +
           static_cast<std::size_t>(x);
}

void Grille3D::verifierCoordonnees(int x, int y, int z) const {
    if (x < 0 || x >= taille_ || y < 0 || y >= taille_ || z < 0 || z >= taille_) {
        throw std::out_of_range("Cellule hors de la grille 3D.");
    }
}

int Grille3D::taille() const {
    return taille_;
}

int Grille3D::iteration() const {
    return iteration_;
}

bool Grille3D::estStable() const {
    return stable_;
}

bool Grille3D::estTorique() const {
    return torique_;
}

bool Grille3D::estVivante(int x, int y, int z) const {
    verifierCoordonnees(x, y, z);
    return cellules_[indice(x, y, z)] != 0;
}

void Grille3D::modifierCellule(int x, int y, int z, bool vivante) {
    verifierCoordonnees(x, y, z);
    cellules_[indice(x, y, z)] = vivante ? 1 : 0;
    stable_ = false;
}

void Grille3D::definirTorique(bool torique) {
    torique_ = torique;
    stable_ = false;
}

int Grille3D::compterVivantes() const {
    int total = 0;
    for (unsigned char etat : cellules_) {
        if (etat != 0) {
            ++total;
        }
    }
    return total;
}

int Grille3D::compterVoisinesVivantes(int x, int y, int z) const {
    int nombre = 0;

    for (int dz = -1; dz <= 1; ++dz) {
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                if (dx == 0 && dy == 0 && dz == 0) {
                    continue;
                }

                int nx = x + dx;
                int ny = y + dy;
                int nz = z + dz;
                if (torique_) {
                    nx = (nx + taille_) % taille_;
                    ny = (ny + taille_) % taille_;
                    nz = (nz + taille_) % taille_;
                } else if (nx < 0 || nx >= taille_ || ny < 0 || ny >= taille_ ||
                           nz < 0 || nz >= taille_) {
                    continue;
                }

                if (cellules_[indice(nx, ny, nz)] != 0) {
                    ++nombre;
                }
            }
        }
    }

    return nombre;
}

void Grille3D::iterer(const Regle& regle) {
    if (stable_) {
        return;
    }

    std::vector<unsigned char> prochains(cellules_.size(), 0);
    bool aChange = false;

    for (int z = 0; z < taille_; ++z) {
        for (int y = 0; y < taille_; ++y) {
            for (int x = 0; x < taille_; ++x) {
                const std::size_t pos = indice(x, y, z);
                const bool vivante = cellules_[pos] != 0;
                const int voisines = compterVoisinesVivantes(x, y, z);
                const bool prochain = regle.doitEtreVivante(vivante, voisines);
                prochains[pos] = prochain ? 1 : 0;
                if (prochain != vivante) {
                    aChange = true;
                }
            }
        }
    }

    cellules_.swap(prochains);
    stable_ = !aChange;
    ++iteration_;
}

void Grille3D::effacer() {
    std::fill(cellules_.begin(), cellules_.end(), 0);
    iteration_ = 0;
    stable_ = false;
}

void Grille3D::remplirCoeur(unsigned int graine, double probabilite) {
    std::fill(cellules_.begin(), cellules_.end(), 0);
    const double p = std::max(0.0, std::min(1.0, probabilite));
    std::mt19937 generateur(graine);
    std::bernoulli_distribution tirage(p);

    const int rayon = std::min(4, taille_ / 2);
    const int centre = taille_ / 2;
    const int debut = std::max(0, centre - rayon);
    const int fin = std::min(taille_, centre + rayon);

    for (int z = debut; z < fin; ++z) {
        for (int y = debut; y < fin; ++y) {
            for (int x = debut; x < fin; ++x) {
                cellules_[indice(x, y, z)] = tirage(generateur) ? 1 : 0;
            }
        }
    }

    iteration_ = 0;
    stable_ = false;
}

void Grille3D::remplirAleatoire(double probabilite) {
    std::random_device source;
    remplirCoeur(source(), probabilite);
}

void Grille3D::chargerDemo() {
    // Graine déterministe dans le coeur du cube : reste active au-delà de 40 itérations en 4555.
    remplirCoeur(38, 0.20);
    initiale_ = cellules_;
}

void Grille3D::reinitialiser() {
    cellules_ = initiale_;
    iteration_ = 0;
    stable_ = false;
}
