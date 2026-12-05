#include <graphics/TextureManager.hpp>
#include <stdexcept>

std::unordered_map<std::string, Texture2D> TextureManager::textures;

void TextureManager::load(const std::string& id,
                          const std::string& path) {

    if (textures.find(id) != textures.end()) {
        return;
    }

    Texture2D texture = LoadTexture(path.c_str());

    if (texture.id == 0) {
        throw std::runtime_error(
            "No se ha podido cargar la textura: " + path
        );
    }

    SetTextureFilter(texture, TEXTURE_FILTER_POINT);

    textures.emplace(id, texture);
}

const Texture2D& TextureManager::get(const std::string& id) {

    auto it = textures.find(id);

    if (it == textures.end()) {
        throw std::runtime_error(
            "No existe la textura: " + id
        );
    }

    return it->second;
}

void TextureManager::loadAll() {

    // Jugadores
    load("jugador1", "assets/jugadores/jugador1.png");
    load("jugador2", "assets/jugadores/jugador2.png");
    load("jugador3", "assets/jugadores/jugador3.png");
    load("jugador4", "assets/jugadores/jugador4.png");

    // Enemigos
    load("esqueleto", "assets/enemigos/esqueleto.png");
    load("murcielago", "assets/enemigos/murcielago.png");

    // Escenario
    load("terreno", "assets/escenario/terrenoAtlas.png");

    // Objetos
    load("bomba", "assets/objetos/bomba.png");
    load("powerups", "assets/objetos/powerups.png");

    // Efectos
    load("explosion", "assets/efectos/explosion.png");

    // Fondos de los menús
    load("fondo_menu", "assets/fondos/menu_principal.png");
    load("fondo_submenu", "assets/fondos/menu_secundario.png");
}

void TextureManager::unloadAll() {

    for (const auto& entry : textures) {
        UnloadTexture(entry.second);
    }

    textures.clear();
}