#pragma once

class Regle {
public:
    virtual ~Regle() = default;

    // Peut être appelée simultanément depuis plusieurs threads lors d'une évolution
    // parallèle : une implémentation doit être thread-safe et sans effet de bord.
    virtual bool doitEtreVivante(bool estActuellementVivante,
                                 int nombreVoisinesVivantes) const = 0;
};

class RegleConway final : public Regle {
public:
    bool doitEtreVivante(bool estActuellementVivante,
                         int nombreVoisinesVivantes) const override;
};

class RegleHighLife final : public Regle {
public:
    bool doitEtreVivante(bool estActuellementVivante,
                         int nombreVoisinesVivantes) const override;
};

// Règle 3D classique de Carter Bays (Life 4555 : B5 / S45).
class Regle3D final : public Regle {
public:
    bool doitEtreVivante(bool estActuellementVivante,
                         int nombreVoisinesVivantes) const override;
};
