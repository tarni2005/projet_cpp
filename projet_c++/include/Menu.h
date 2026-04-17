#pragma once

// ============================================================
//  Menu.h  –  Menu principal du jeu
//
//  Affiche les options : Jouer, À propos, Quitter.
//  Gère la navigation clavier et retourne l'action choisie.
// ============================================================

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Settings.h"

class Menu {
public:
    // Actions possibles depuis le menu
    enum class Action { NONE, PLAY, ABOUT, QUIT };

    explicit Menu(sf::RenderWindow& window);
    ~Menu() = default;

    // ── Interface publique ───────────────────────────────────
    /** Traite les événements (claviers / souris) du menu. */
    Action handleEvent(const sf::Event& event);

    /** Dessine le menu à l'écran. */
    void draw();

    /** Affiche l'écran "À propos" (texte explicatif). */
    void drawAbout();

private:
    sf::RenderWindow& m_window;

    // Textes des options
    std::vector<sf::Text> m_items;
    int                   m_selectedIndex; // Option couramment sélectionnée

    // Titre du jeu
    sf::Text m_title;

    // Panneau "À propos"
    sf::Text m_aboutText;

    // ── Couleurs ─────────────────────────────────────────────
    static constexpr unsigned int COLOR_NORMAL   = 0xCCCCCCFF;
    static constexpr unsigned int COLOR_SELECTED = 0xFFD700FF; // Or

    // ── Méthodes privées ─────────────────────────────────────
    void initItems();
    void updateColors();
};
