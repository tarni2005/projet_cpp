// ============================================================
//  main.cpp  –  Point d'entrée de l'application
//
//  Crée une instance de Game et lance la boucle principale.
//  Toute la logique métier est encapsulée dans Game.
// ============================================================

#include <iostream>
#include <stdexcept>
#include "Game.h"

int main() {
    try {
        Game game;
        game.run();
    }
    catch (const std::exception& e) {
        std::cerr << "[ERREUR FATALE] " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    catch (...) {
        std::cerr << "[ERREUR FATALE] Exception inconnue." << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
