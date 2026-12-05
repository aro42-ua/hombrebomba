#include <graphics/TextureManager.hpp>
#include <stdexcept>

std::unordered_map<std::string, Texture2D> TextureManager::textures;

// Carpeta donde se instalan los recursos al empaquetar (make install / .deb).
// El Makefile la define con -DASSETS_DIR; este valor es solo por si se compila
// sin el Makefile.
#ifndef ASSETS_DIR
#define ASSETS_DIR "/usr/share/hombrebomba/assets"
#endif

// Si existe assets/ en el directorio actual (se ejecuta desde el repositorio)
// se usa esa; si no, la de instalacion. Asi funciona igual al desarrollar y
// con el juego instalado desde el paquete.
static std::string rutaAsset(const std::string& relativa) {
    static const std::string base =
        DirectoryExists("assets") ? std::string("assets") : std::string(ASSETS_DIR);
    return base + "/" + relativa;
}

void TextureManager::load(const std::string& id,
                          const std::string& path) {

    if (textures.find(id) != textures.end()) {
        return;
    }

    const std::string ruta = rutaAsset(path);
    Texture2D texture = LoadTexture(ruta.c_str());

    if (texture.id == 0) {
        throw std::runtime_error(
            "No se ha podido cargar la textura: " + ruta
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
    load("jugador1", "jugadores/jugador1.png");
    load("jugador2", "jugadores/jugador2.png");
    load("jugador3", "jugadores/jugador3.png");
    load("jugador4", "jugadores/jugador4.png");

    // Enemigos
    load("esqueleto", "enemigos/esqueleto.png");
    load("murcielago", "enemigos/murcielago.png");

    // Escenario
    load("terreno", "escenario/terrenoAtlas.png");

    // Objetos
    load("bomba", "objetos/bomba.png");
    load("powerups", "objetos/powerups.png");

    // Efectos
    load("explosion", "efectos/explosion.png");

    // Fondos de los menús
    load("fondo_menu", "fondos/menu_principal.png");
    load("fondo_submenu", "fondos/menu_secundario.png");
}

void TextureManager::unloadAll() {

    for (const auto& entry : textures) {
        UnloadTexture(entry.second);
    }

    textures.clear();
}