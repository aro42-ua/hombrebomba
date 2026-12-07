#pragma once
// ---------------------------------------------------------------------------
// ResourceManager.hpp — Gestor único de recursos gráficos (texturas y fuentes)
//
// - Una sola instancia (patrón Singleton): ResourceManager::instance().
// - Carga bajo demanda: un recurso se lee del disco la primera vez que se
//   pide y se guarda en caché; las siguientes peticiones no tocan el disco.
// - El catálogo (id -> fichero) está en ResourceManager.cpp: para añadir un
//   recurso nuevo basta con añadir una línea allí.
// - Las texturas y fuentes viven en la GPU, así que hay que llamar a
//   unloadAll() antes de CloseWindow().
// ---------------------------------------------------------------------------

extern "C" {
    #include <raylib.h>
}

#include <string>
#include <unordered_map>
#include <vector>

class ResourceManager {
public:
    // Única instancia del gestor. Se crea la primera vez que se pide.
    static ResourceManager& instance();

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // Devuelve la textura `id`; si aún no está cargada, la carga del disco.
    // Lanza std::runtime_error si el id no está en el catálogo o el fichero
    // no se puede cargar.
    const Texture2D& texture(const std::string& id);

    // Igual que texture(), pero para fuentes.
    const Font& font(const std::string& id);

    // Libera todo lo cargado. Llamar antes de CloseWindow().
    void unloadAll();

    // Ficheros del catálogo que no existen en disco (vacío si están todos).
    // No carga nada: sirve para avisar al arrancar sin leer los recursos.
    std::vector<std::string> missingFiles() const;

    // Recursos que hay ahora mismo en memoria (para pruebas y depuración).
    std::size_t loadedCount() const;

    // Ruta completa de un fichero de assets/: usa ./assets si existe y, si
    // no, la carpeta de instalación (ASSETS_DIR, juego instalado con .deb).
    static std::string assetPath(const std::string& relative);

private:
    ResourceManager() = default;
    ~ResourceManager() = default;

    std::unordered_map<std::string, Texture2D> textures;
    std::unordered_map<std::string, Font> fonts;
};
