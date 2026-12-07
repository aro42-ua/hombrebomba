#include <graphics/ResourceManager.hpp>
#include <stdexcept>

// Carpeta donde se instalan los recursos al empaquetar (make install / .deb).
// El Makefile la define con -DASSETS_DIR; este valor es solo por si se compila
// sin el Makefile (por ejemplo, con CMake).
#ifndef ASSETS_DIR
#define ASSETS_DIR "/usr/share/hombrebomba/assets"
#endif

namespace {

// Catálogo de recursos: id -> fichero dentro de assets/.
const std::unordered_map<std::string, std::string> CATALOGO_TEXTURAS = {
    // Jugadores
    { "jugador1",      "jugadores/jugador1.png" },
    { "jugador2",      "jugadores/jugador2.png" },
    { "jugador3",      "jugadores/jugador3.png" },
    { "jugador4",      "jugadores/jugador4.png" },
    // Enemigos
    { "esqueleto",     "enemigos/esqueleto.png" },
    { "murcielago",    "enemigos/murcielago.png" },
    // Escenario
    { "terreno",       "escenario/terrenoAtlas.png" },
    // Objetos
    { "bomba",         "objetos/bomba.png" },
    { "powerups",      "objetos/powerups.png" },
    // Efectos
    { "explosion",     "efectos/explosion.png" },
    // Fondos de los menús
    { "fondo_menu",    "fondos/menu_principal.png" },
    { "fondo_submenu", "fondos/menu_secundario.png" },
};

const std::unordered_map<std::string, std::string> CATALOGO_FUENTES = {
    // Press Start 2P (SIL Open Font License, ver assets/fuentes/OFL.txt)
    { "principal", "fuentes/PressStart2P-Regular.ttf" },
};

// La fuente es pixel art con una rejilla de 8 px: se rasteriza a 32 px
// (4 px por "pixel" del diseño) y se dibuja a múltiplos de 8 para que
// los bordes queden nítidos.
constexpr int TAMANO_BASE_FUENTE = 32;

// Caracteres que se rasterizan: ASCII imprimible y los del español.
std::vector<int> codepointsFuente()
{
    std::vector<int> codepoints;
    for (int c = 32; c <= 126; ++c) {
        codepoints.push_back(c);
    }
    for (int c : { 0xE1, 0xE9, 0xED, 0xF3, 0xFA, 0xC1, 0xC9, 0xCD, 0xD3, 0xDA,
                   0xF1, 0xD1, 0xFC, 0xDC, 0xA1, 0xBF }) {  // á é í ó ú Á É Í Ó Ú ñ Ñ ü Ü ¡ ¿
        codepoints.push_back(c);
    }
    return codepoints;
}

const std::string& buscarEnCatalogo(
    const std::unordered_map<std::string, std::string>& catalogo,
    const std::string& id, const char* tipo)
{
    auto it = catalogo.find(id);
    if (it == catalogo.end()) {
        throw std::runtime_error(std::string("No existe la ") + tipo + ": " + id);
    }
    return it->second;
}

}  // namespace

ResourceManager& ResourceManager::instance()
{
    // Variable estática local (Meyers): se crea una sola vez, en la primera
    // llamada, y C++11 garantiza que esa creación es segura entre hilos.
    static ResourceManager unica;
    return unica;
}

std::string ResourceManager::assetPath(const std::string& relative)
{
    static const std::string base =
        DirectoryExists("assets") ? std::string("assets") : std::string(ASSETS_DIR);
    return base + "/" + relative;
}

const Texture2D& ResourceManager::texture(const std::string& id)
{
    auto it = textures.find(id);
    if (it != textures.end()) {
        return it->second;  // ya en caché: no se lee del disco
    }

    const std::string ruta = assetPath(buscarEnCatalogo(CATALOGO_TEXTURAS, id, "textura"));
    Texture2D textura = LoadTexture(ruta.c_str());
    if (textura.id == 0) {
        throw std::runtime_error("No se ha podido cargar la textura: " + ruta);
    }
    SetTextureFilter(textura, TEXTURE_FILTER_POINT);

    return textures.emplace(id, textura).first->second;
}

const Font& ResourceManager::font(const std::string& id)
{
    auto it = fonts.find(id);
    if (it != fonts.end()) {
        return it->second;
    }

    const std::string ruta = assetPath(buscarEnCatalogo(CATALOGO_FUENTES, id, "fuente"));
    std::vector<int> codepoints = codepointsFuente();
    Font fuente = LoadFontEx(ruta.c_str(), TAMANO_BASE_FUENTE, codepoints.data(),
                             static_cast<int>(codepoints.size()));
    // Si el fichero no se puede leer, raylib devuelve su fuente por defecto
    // (cuya textura es la de la fuente interna): se trata como error.
    if (fuente.texture.id == 0 || fuente.texture.id == GetFontDefault().texture.id) {
        throw std::runtime_error("No se ha podido cargar la fuente: " + ruta);
    }
    SetTextureFilter(fuente.texture, TEXTURE_FILTER_POINT);

    return fonts.emplace(id, fuente).first->second;
}

void ResourceManager::unloadAll()
{
    for (const auto& entrada : textures) {
        UnloadTexture(entrada.second);
    }
    textures.clear();

    for (const auto& entrada : fonts) {
        UnloadFont(entrada.second);
    }
    fonts.clear();
}

std::vector<std::string> ResourceManager::missingFiles() const
{
    std::vector<std::string> faltan;
    for (const auto* catalogo : { &CATALOGO_TEXTURAS, &CATALOGO_FUENTES }) {
        for (const auto& entrada : *catalogo) {
            const std::string ruta = assetPath(entrada.second);
            if (!FileExists(ruta.c_str())) {
                faltan.push_back(ruta);
            }
        }
    }
    return faltan;
}

std::size_t ResourceManager::loadedCount() const
{
    return textures.size() + fonts.size();
}
