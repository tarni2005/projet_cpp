// ============================================================
//  ResourceManager.cpp
// ============================================================

#include "ResourceManager.h"

// ── Singleton ────────────────────────────────────────────────
ResourceManager& ResourceManager::getInstance() {
    static ResourceManager instance;
    return instance;
}

// ── Textures ─────────────────────────────────────────────────
void ResourceManager::loadTexture(const std::string& id, const std::string& filepath) {
    sf::Texture texture;
    if (!texture.loadFromFile(filepath)) {
        throw std::runtime_error("[ResourceManager] Impossible de charger la texture : " + filepath);
    }
    m_textures[id] = std::move(texture);
}

sf::Texture& ResourceManager::getTexture(const std::string& id) {
    auto it = m_textures.find(id);
    if (it == m_textures.end()) {
        throw std::runtime_error("[ResourceManager] Texture introuvable : " + id);
    }
    return it->second;
}

// ── Polices ──────────────────────────────────────────────────
void ResourceManager::loadFont(const std::string& id, const std::string& filepath) {
    sf::Font font;
    if (!font.loadFromFile(filepath)) {
        throw std::runtime_error("[ResourceManager] Impossible de charger la police : " + filepath);
    }
    m_fonts[id] = std::move(font);
}

sf::Font& ResourceManager::getFont(const std::string& id) {
    auto it = m_fonts.find(id);
    if (it == m_fonts.end()) {
        throw std::runtime_error("[ResourceManager] Police introuvable : " + id);
    }
    return it->second;
}

// ── Sons ─────────────────────────────────────────────────────
void ResourceManager::loadSoundBuffer(const std::string& id, const std::string& filepath) {
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(filepath)) {
        throw std::runtime_error("[ResourceManager] Impossible de charger le son : " + filepath);
    }
    m_soundBuffers[id] = std::move(buffer);
}

sf::SoundBuffer& ResourceManager::getSoundBuffer(const std::string& id) {
    auto it = m_soundBuffers.find(id);
    if (it == m_soundBuffers.end()) {
        throw std::runtime_error("[ResourceManager] Son introuvable : " + id);
    }
    return it->second;
}

// ── Chargement de toutes les ressources ──────────────────────
void ResourceManager::loadAll() {
    // ── Polices ──
    loadFont("main",  "assets/fonts/arial.ttf");

    // ── Textures ──
    // Arrière-plan
    loadTexture("background", "assets/textures/background.png");

    // Joueur (spritesheet : debout / saut / accroupi)
    loadTexture("player_run",   "assets/textures/player_run.png");
    loadTexture("player_jump",  "assets/textures/player_jump.png");
    loadTexture("player_crouch","assets/textures/player_crouch.png");
    loadTexture("player_hurt",  "assets/textures/player_hurt.png");

    // Obstacles
    loadTexture("barbed_wire", "assets/textures/barbed_wire.png");
    loadTexture("rock",        "assets/textures/rock.png");
    loadTexture("drone",       "assets/textures/drone.png");
    loadTexture("bird",        "assets/textures/bird.png");

    // Objectif
    loadTexture("bunker", "assets/textures/bunker.png");

    // Interface
    loadTexture("heart_full",  "assets/textures/heart_full.png");
    loadTexture("heart_empty", "assets/textures/heart_empty.png");

    // ── Sons ──
    loadSoundBuffer("jump",     "assets/sounds/jump.wav");
    loadSoundBuffer("hurt",     "assets/sounds/hurt.wav");
    loadSoundBuffer("gameover", "assets/sounds/gameover.wav");
    loadSoundBuffer("victory",  "assets/sounds/victory.wav");
}
