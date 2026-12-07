#include <entities/Bomba.hpp>
#include <game/Constantes.hpp>
#include <graphics/ResourceManager.hpp>
#include <algorithm>

namespace {
    constexpr int NUM_FRAMES = 4;

    constexpr float TAM_SPRITE_BOMBA = 40.0f;
    constexpr float TAM_SPRITE_EXPLOSION = TAM_CELDA;

    constexpr int LIMITES_BOMBA[] = {
        0, 42, 85, 128, 170
    };

    constexpr int LIMITES_EXPLOSION[] = {
        0, 62, 125, 188, 250
    };
}

Bomba::Bomba(Celda posicion, int alcance) : posicion(posicion), alcance(alcance) {}

bool Bomba::estaEnCuentaAtras() const {
    return fase == Fase::CuentaAtras;
}

void Bomba::iniciarExplosion(Tablero& tablero) {
    celdasExplosion.push_back(posicion);

    for (const auto& direccion : DIRECCIONES) {
        for (int paso = 1; paso <= alcance; paso++) {
            Celda celda = {
                posicion.col + direccion[0] * paso,
                posicion.fila + direccion[1] * paso,
            };
            TipoCelda tipo = tablero.getCelda(celda.col, celda.fila);

            if (tipo == TipoCelda::Muro) break;

            celdasExplosion.push_back(celda);
            if (tipo == TipoCelda::Bloque) {
                tablero.destruirBloque(celda.col, celda.fila);
                break;
            }
        }
    }
}

bool Bomba::estaEnExplosion() const {
    return fase == Fase::Explosion;
}

void Bomba::detonar(Tablero& tablero) {
    if (fase != Fase::CuentaAtras) return;

    iniciarExplosion(tablero);
    tiempoTranscurrido = 0.0f;
    fase = Fase::Explosion;
}

bool Bomba::actualizar(float deltaTime, Tablero& tablero) {

    tiempoTranscurrido += deltaTime;

    if (fase == Fase::CuentaAtras) {

        if (tiempoTranscurrido >= DURACION_BOMBA) {
            detonar(tablero);
        }

        return false;
    }

    if (fase == Fase::Explosion &&
        tiempoTranscurrido >= DURACION_LLAMA) {

        fase = Fase::Humo;
    }

    return tiempoTranscurrido >= DURACION_EXPLOSION;
}

void Bomba::dibujar() const {

    if (fase == Fase::CuentaAtras) {

        const Texture2D& textura =
            ResourceManager::instance().texture("bomba");

        int frameActual = std::clamp(
            static_cast<int>(
                tiempoTranscurrido /
                DURACION_BOMBA * NUM_FRAMES
            ),
            0,
            NUM_FRAMES - 1
        );

        Rectangle origen = {
            static_cast<float>(LIMITES_BOMBA[frameActual]),
            0.0f,
            static_cast<float>(
                LIMITES_BOMBA[frameActual + 1] -
                LIMITES_BOMBA[frameActual]
            ),
            static_cast<float>(textura.height)
        };

        Vector2 centro = Tablero::centroDeCelda(
            posicion.col,
            posicion.fila
        );

        Rectangle destino = {
            centro.x - TAM_SPRITE_BOMBA / 2.0f,
            centro.y - TAM_SPRITE_BOMBA / 2.0f,
            TAM_SPRITE_BOMBA,
            TAM_SPRITE_BOMBA
        };

        DrawTexturePro(
            textura,
            origen,
            destino,
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );

        return;
    }

        const Texture2D& textura =
        ResourceManager::instance().texture("explosion");

    int frameActual;

    if (fase == Fase::Humo) {

        frameActual = 3;

    } else {

        frameActual = std::clamp(
            static_cast<int>(
                tiempoTranscurrido /
                DURACION_EXPLOSION * NUM_FRAMES
            ),
            0,
            2
        );
    }

    Rectangle origen = {
        static_cast<float>(LIMITES_EXPLOSION[frameActual]),
        0.0f,
        static_cast<float>(
            LIMITES_EXPLOSION[frameActual + 1] -
            LIMITES_EXPLOSION[frameActual]
        ),
        static_cast<float>(textura.height)
    };

    for (const Celda& celda : celdasExplosion) {

        Vector2 centro = Tablero::centroDeCelda(
            celda.col,
            celda.fila
        );

        Rectangle destino = {
            centro.x - TAM_SPRITE_EXPLOSION / 2.0f,
            centro.y - TAM_SPRITE_EXPLOSION / 2.0f,
            TAM_SPRITE_EXPLOSION,
            TAM_SPRITE_EXPLOSION
        };

        DrawTexturePro(
            textura,
            origen,
            destino,
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );
    }
}