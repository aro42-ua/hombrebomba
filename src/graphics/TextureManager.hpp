#pragma once

#include <raylib.h>
#include <string>
#include <unordered_map>

class TextureManager {

public:

    static void load(const std::string& id,
                     const std::string& path);

    static const Texture2D& get(const std::string& id);

    static void loadAll();

    static void unloadAll();

private:

    TextureManager() = delete;

    static std::unordered_map<std::string, Texture2D> textures;
};