#include "ModeConsole.h"

#include "FichierGrille.h"

#include <cstddef>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace {
bool estFichierIteration(const std::filesystem::path& chemin) {
    const std::string nom = chemin.filename().string();
    const std::string prefixe = "iteration_";
    const std::string suffixe = ".txt";

    if (nom.size() <= prefixe.size() + suffixe.size()) {
        return false;
    }
    if (nom.substr(0, prefixe.size()) != prefixe ||
        nom.substr(nom.size() - suffixe.size()) != suffixe) {
        return false;
    }

    const std::string numero = nom.substr(
        prefixe.size(), nom.size() - prefixe.size() - suffixe.size());
    for (char c : numero) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

void supprimerIterationsExistantes(const std::filesystem::path& dossier) {
    std::vector<std::filesystem::path> aSupprimer;

    for (const auto& entree : std::filesystem::directory_iterator(dossier)) {
        if (std::filesystem::is_regular_file(entree.symlink_status()) &&
            estFichierIteration(entree.path())) {
            aSupprimer.push_back(entree.path());
        }
    }

    for (const auto& chemin : aSupprimer) {
        std::filesystem::remove(chemin);
    }
}
}

void ModeConsole::executer(Jeu& jeu, const std::string& cheminEntree,
                           int nombreIterations) {
    const std::filesystem::path entree(cheminEntree);
    const std::filesystem::path dossier(entree.filename().string() + "_out");
    std::filesystem::create_directories(dossier);
    supprimerIterationsExistantes(dossier);

    FichierGrille::ecrire(jeu.grille(), (dossier / "iteration_0.txt").string());

    while (jeu.iteration() < nombreIterations && !jeu.estStable()) {
        jeu.iterer();
        const std::string nomFichier = "iteration_" +
                                       std::to_string(jeu.iteration()) + ".txt";
        FichierGrille::ecrire(jeu.grille(), (dossier / nomFichier).string());
    }

    std::cout << "Résultats écrits dans " << dossier.string() << " après "
              << jeu.iteration() << " itération(s).\n";
    if (jeu.estStable()) {
        std::cout << "La grille ne change plus : arrêt automatique.\n";
    }
}
