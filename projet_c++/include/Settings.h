#pragma once

// ============================================================
//  Settings.h  –  Constantes globales du jeu
//  Toutes les valeurs magiques sont centralisées ici pour
//  faciliter les ajustements sans toucher au code métier.
// ============================================================

#include <string>

namespace Settings {

    // ── Fenêtre ──────────────────────────────────────────────
    constexpr unsigned int WINDOW_WIDTH  = 1280;
    constexpr unsigned int WINDOW_HEIGHT = 720;
    constexpr unsigned int FRAMERATE_LIMIT = 60;
    const     std::string  WINDOW_TITLE  = "Jeu de Cachette 2D";

    // ── Sol ──────────────────────────────────────────────────
    constexpr float GROUND_Y = 580.f;   // ordonnée du sol (px)

    // ── Joueur ───────────────────────────────────────────────
    constexpr float PLAYER_SPEED        = 300.f;  // px/s
    constexpr float PLAYER_JUMP_FORCE   = -650.f; // force initiale (négative = vers le haut)
    constexpr float PLAYER_CROUCH_SCALE = 0.55f;  // facteur de réduction en hauteur
    constexpr int   PLAYER_MAX_LIVES    = 3;
    constexpr float PLAYER_INVINCIBLE_DURATION = 1.5f; // secondes d'invincibilité après choc

    // ── Physique ─────────────────────────────────────────────
    constexpr float GRAVITY = 1500.f;   // px/s²

    // ── Obstacles ────────────────────────────────────────────
    constexpr float OBSTACLE_BASE_SPEED      = 350.f;  // px/s
    constexpr float OBSTACLE_SPEED_INCREMENT = 10.f;   // accélération par obstacle généré
    constexpr float OBSTACLE_SPAWN_INTERVAL  = 2.0f;   // secondes entre chaque spawn
    constexpr float OBSTACLE_MIN_INTERVAL    = 0.8f;   // intervalle minimum
    constexpr float OBSTACLE_SPAWN_X         = static_cast<float>(WINDOW_WIDTH) + 50.f;

    // ── Durée de la partie ────────────────────────────────────
    constexpr float GAME_DURATION = 60.f;   // secondes pour atteindre le bunker

    // ── Distance totale à parcourir ───────────────────────────
    constexpr float TOTAL_DISTANCE = 5000.f; // px virtuels

    // ── Types d'obstacles ─────────────────────────────────────
    enum class ObstacleType {
        BARBED_WIRE,   // sol  – barbelés
        ROCK,          // sol  – rocher
        DRONE,         // air  – drone
        BIRD           // air  – oiseau
    };

    // ── États du jeu ──────────────────────────────────────────
    enum class GameState {
        MENU,
        PLAYING,
        ABOUT,
        GAME_OVER,
        VICTORY
    };

    // ── États du joueur ──────────────────────────────────────
    enum class PlayerState {
        ALIVE,
        HURT,
        DEAD
    };

} // namespace Settings
