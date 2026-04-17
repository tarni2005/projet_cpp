#pragma once

// ============================================================
//  Game.h  –  Classe principale orchestrant le jeu
//
//  Responsabilités :
//   - Initialiser la fenêtre SFML et les ressources
//   - Faire tourner la boucle de jeu principale
//   - Gérer les transitions entre les états (Menu/Jeu/Fin)
//   - Coordonner Player, Obstacles, Menu, HUD et CollisionManager
// ============================================================

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include <random>

#include "Settings.h"
#include "Player.h"
#include "Obstacle.h"
#include "Menu.h"
#include "CollisionManager.h"
#include "ResourceManager.h"

class Game {
public:
    Game();
    ~Game() = default;

    /** Lance la boucle principale. Bloque jusqu'à la fermeture de la fenêtre. */
    void run();

private:
    // ── Fenêtre ──────────────────────────────────────────────
    sf::RenderWindow m_window;

    // ── État courant du jeu ──────────────────────────────────
    Settings::GameState m_state;

    // ── Horloge pour le delta-time ───────────────────────────
    sf::Clock m_clock;

    // ── Entités du jeu ────────────────────────────────────────
    std::unique_ptr<Player>              m_player;
    std::vector<std::unique_ptr<Obstacle>> m_obstacles;
    std::unique_ptr<Menu>                m_menu;

    // ── Bunker (objectif) ────────────────────────────────────
    sf::Sprite m_bunker;

    // ── Arrière-plan ─────────────────────────────────────────
    sf::Sprite m_background;

    // ── HUD ──────────────────────────────────────────────────
    sf::Text          m_timerText;       // Compte à rebours
    sf::Text          m_endMessage;      // Victoire / Défaite
    sf::RectangleShape m_progressBar;    // Fond de la barre de progression
    sf::RectangleShape m_progressFill;   // Remplissage de la barre

    // Icônes de vie
    std::vector<sf::Sprite> m_heartSprites;

    // ── Génération procédurale des obstacles ─────────────────
    float m_spawnTimer;    // Accumulateur depuis le dernier spawn
    float m_spawnInterval; // Intervalle courant entre deux spawns
    float m_obstacleSpeed; // Vitesse courante des obstacles

    // ── Chrono de jeu ─────────────────────────────────────────
    float m_timeRemaining; // Secondes restantes

    // ── Distance parcourue (virtuelle) ────────────────────────
    float m_distanceTraveled;

    // ── Générateur de nombres aléatoires ─────────────────────
    std::mt19937 m_rng;

    // ── Audio ─────────────────────────────────────────────────
    sf::Music m_music;
    sf::Sound m_endSound;

    // ════════════════════════════════════════════════════════
    //  Méthodes privées
    // ════════════════════════════════════════════════════════

    // ── Initialisation ───────────────────────────────────────
    void init();
    void loadResources();
    void setupHUD();
    void setupBunker();
    void setupBackground(); // <-- CORRECTION : Déclaration ajoutée
    void resetGame();

    // ── Boucle de jeu ────────────────────────────────────────
    void processEvents();
    void update(float dt);
    void render();

    // ── Gestion par état ─────────────────────────────────────
    void processEventsMenu(const sf::Event& event);
    void processEventsPlaying(const sf::Event& event);
    void processEventsEndScreen(const sf::Event& event);

    void updatePlaying(float dt);

    void renderBackground();
    void renderPlaying();
    void renderHUD();
    void renderEndScreen();

    // ── Génération d'obstacles ────────────────────────────────
    void spawnObstacle();

    // ── Mise à jour du HUD ────────────────────────────────────
    void updateHUD();

    // ── Sons ──────────────────────────────────────────────────
    void playEndSound(bool victory); // <-- CORRECTION : Déclaration ajoutée
};