#include <entities/Jugador.hpp>
#include <board/Tablero.hpp>
#include <graphics/ResourceManager.hpp>
#include <cmath>

namespace {
    constexpr int FRAMES_JUGADOR = 4;
    constexpr int DIRECCIONES_JUGADOR = 4;

    constexpr float DURACION_FRAME = 0.12f;
    constexpr float TAM_SPRITE = TAM_CELDA;
}

Jugador::Jugador(Vector2 posInicial, float vel,
                 int arriba, int abajo,
                 int izquierda, int derecha,
                 Color colorJugador,
                 const std::string& idTextura)
    : posicion(posInicial),
      velocidad(vel),
      velocidadBase(vel),
      tamano(32.0f),
      teclaArriba(arriba),
      teclaAbajo(abajo),
      teclaIzquierda(izquierda),
      teclaDerecha(derecha),
      color(colorJugador),
      texturaId(idTextura),
      posicionAnterior(posInicial) {}

void Jugador::init(Vector2 posInicial) {
    posicion = posInicial;
    vivo = true;

    velocidad = velocidadBase;
    maxBombas = 1;
    alcance = ALCANCE_EXPLOSION;

    puedeAtravesarBomba = false;
    bombaAtravesable = { -1, -1 };

    // Reiniciar la animación
    posicionAnterior = posInicial;
    direccionSprite = DireccionSprite::Abajo;
    frameActual = 0;
    tiempoAnimacion = 0.0f;
}

void Jugador::handleInput() {
    // Reservado para acciones como soltar bombas en el Paquete 3
}

void Jugador::update(float deltaTime, const Tablero& tablero, const std::vector<Celda>& bombas) {
    // La lógica de movimiento y colisión se delega en Tablero.
    // Este método queda solo como punto de compatibilidad con el flujo actual.
    (void)tablero;
    (void)bombas;

    // Calcular el desplazamiento real del jugador
    float dx = posicion.x - posicionAnterior.x;
    float dy = posicion.y - posicionAnterior.y;

    bool enMovimiento =
        std::abs(dx) > 0.001f ||
        std::abs(dy) > 0.001f;

    if (vivo && enMovimiento) {

        // Seleccionar la dirección predominante
        if (std::abs(dx) >= std::abs(dy)) {
            direccionSprite = dx > 0
                ? DireccionSprite::Derecha
                : DireccionSprite::Izquierda;
        } else {
            direccionSprite = dy > 0
                ? DireccionSprite::Abajo
                : DireccionSprite::Arriba;
        }

        // Avanzar la animación
        tiempoAnimacion += deltaTime;

        while (tiempoAnimacion >= DURACION_FRAME) {

            tiempoAnimacion -= DURACION_FRAME;

            frameActual = (frameActual + 1) % FRAMES_JUGADOR;
        }

    } else {

        // El jugador está quieto o eliminado
        frameActual = 0;
        tiempoAnimacion = 0.0f;
    }

    posicionAnterior = posicion;

    if (puedeAtravesarBomba) {
        Vector2 esquina = Tablero::celdaAPixel(
            bombaAtravesable.col,
            bombaAtravesable.fila
        );

        Rectangle cajaBomba = {
            esquina.x,
            esquina.y,
            static_cast<float>(TAM_CELDA),
            static_cast<float>(TAM_CELDA)
        };

        if (!CheckCollisionRecs(getCajaColision(), cajaBomba)) {
            puedeAtravesarBomba = false;
        }
    }
}

void Jugador::render() const {

    const Texture2D& textura =
        ResourceManager::instance().texture(texturaId);

    float anchoFrame =
        static_cast<float>(textura.width) / FRAMES_JUGADOR;

    float altoFrame =
        static_cast<float>(textura.height) / DIRECCIONES_JUGADOR;

    Rectangle origen = {
        frameActual * anchoFrame,
        static_cast<int>(direccionSprite) * altoFrame,
        anchoFrame,
        altoFrame
    };

    Rectangle destino = {
        posicion.x - TAM_SPRITE / 2.0f,
        posicion.y - TAM_SPRITE / 2.0f,
        TAM_SPRITE,
        TAM_SPRITE
    };

    DrawTexturePro(
        textura,
        origen,
        destino,
        { 0.0f, 0.0f },
        0.0f,
        vivo ? WHITE : GRAY
    );
}

Rectangle Jugador::getCajaColision() const {
    return { posicion.x - tamano / 2.0f, posicion.y - tamano / 2.0f, tamano, tamano };
}

void Jugador::permitirAtravesarBomba(Celda celda) {
    puedeAtravesarBomba = true;
    bombaAtravesable = celda;
}

void Jugador::aplicarPowerUp(TipoPowerUp tipo) {
    switch (tipo) {
        case TipoPowerUp::BombaExtra:
            if (maxBombas < MAX_BOMBAS) maxBombas++;
            break;
        case TipoPowerUp::Alcance:
            if (alcance < MAX_ALCANCE) alcance++;
            break;
        case TipoPowerUp::Velocidad:
            velocidad += INCREMENTO_VELOCIDAD;
            if (velocidad > MAX_VELOCIDAD_JUGADOR) velocidad = MAX_VELOCIDAD_JUGADOR;
            break;
    }
}
