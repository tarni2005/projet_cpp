#pragma once

// ============================================================
//  ResourceManager.h  –  Gestionnaire centralisé des ressources
//  Charge et met en cache textures, polices et sons afin
//  d'éviter des doublons en mémoire.
// ============================================================

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <string>
#include <stdexcept>

class ResourceManager {
public:
    // ── Singleton ────────────────────────────────────────────
    static ResourceManager& getInstance();

    // Suppression des constructeurs de copie (patron Singleton)
    ResourceManager(const ResourceManager&)            = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // ── Textures ─────────────────────────────────────────────
    /** Charge une texture depuis un fichier et la met en cache. */
    void loadTexture(const std::string& id, const std::string& filepath);

    /** Retourne une référence à la texture identifiée par @id.
     *  Lève std::runtime_error si la texture est introuvable. */
    sf::Texture& getTexture(const std::string& id);

    // ── Polices ──────────────────────────────────────────────
    void loadFont(const std::string& id, const std::string& filepath);
    sf::Font& getFont(const std::string& id);

    // ── Sons ─────────────────────────────────────────────────
    void loadSoundBuffer(const std::string& id, const std::string& filepath);
    sf::SoundBuffer& getSoundBuffer(const std::string& id);

    // ── Chargement initial de toutes les ressources ───────────
    /** Appelle les méthodes load* pour toutes les ressources du projet. */
    void loadAll();

private:
    ResourceManager() = default; // Constructeur privé (Singleton)

    std::map<std::string, sf::Texture>     m_textures;
    std::map<std::string, sf::Font>        m_fonts;
    std::map<std::string, sf::SoundBuffer> m_soundBuffers;
};
