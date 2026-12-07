#include "Regle.h"

bool RegleConway::doitEtreVivante(bool estActuellementVivante,
                                  int nombreVoisinesVivantes) const {
    if (estActuellementVivante) {
        return nombreVoisinesVivantes == 2 || nombreVoisinesVivantes == 3;
    }
    return nombreVoisinesVivantes == 3;
}

bool RegleHighLife::doitEtreVivante(bool estActuellementVivante,
                                    int nombreVoisinesVivantes) const {
    if (estActuellementVivante) {
        return nombreVoisinesVivantes == 2 || nombreVoisinesVivantes == 3;
    }
    return nombreVoisinesVivantes == 3 || nombreVoisinesVivantes == 6;
}

bool Regle3D::doitEtreVivante(bool estActuellementVivante,
                              int nombreVoisinesVivantes) const {
    if (estActuellementVivante) {
        return nombreVoisinesVivantes == 4 || nombreVoisinesVivantes == 5;
    }
    return nombreVoisinesVivantes == 5;
}
