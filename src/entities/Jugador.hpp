#pragma once
#include <game/Constantes.hpp>
#include <vector>
#include <board/Tablero.hpp>
#include <entities/PowerUp.hpp>
#include <string>

extern "C" {
    #include <raylib.h>
}

class Jugador {
private:
    Vector2 posicion;
    float velocidad;
    float velocidadBase;   // la de inicio de partida; init() la recupera
    float tamano;

    // Mejoras que dan los power-ups. init() las devuelve a sus valores
    // iniciales en cada partida.
    int maxBombas = 1;
    int alcance = ALCANCE_EXPLOSION;


    //Para que cada jugador guarde sus cuatro teclas
    int teclaArriba;
    int teclaAbajo;
    int teclaIzquierda;
    int teclaDerecha;

    //Color del jugador
    Color color;

    // Recursos gráficos
    std::string texturaId;

    // Animación del jugador
    enum class DireccionSprite {
        Abajo = 0,
        Arriba = 1,
        Derecha = 2,
        Izquierda = 3
    };

    DireccionSprite direccionSprite = DireccionSprite::Abajo;

    Vector2 posicionAnterior;

    int frameActual = 0;
    float tiempoAnimacion = 0.0f;

    //Variable para saber si está vivo
    bool vivo = true;

    bool puedeAtravesarBomba = false;
    Celda bombaAtravesable = { -1, -1 };

public:
    // {72.0f, 120.0f} equivale al centro de la celda (1, 1) en píxeles y 
    Jugador(
        Vector2 posInicial = { 72.0f, 120.0f },
        float vel = VELOCIDAD_JUGADOR,
        int arriba = KEY_W,
        int abajo = KEY_S,
        int izquierda = KEY_A,
        int derecha = KEY_D,
        Color colorJugador = BLUE,
        const std::string& idTextura = "jugador1"
    );

    void init(Vector2 posInicial);
    void handleInput();
    void update(float deltaTime, const Tablero& tablero, const std::vector<Celda>& bombas);
    void render() const;

    Rectangle getCajaColision() const;
    Vector2 getPosicion() const { return posicion; }
    void setPosicion(Vector2 nuevaPosicion) { posicion = nuevaPosicion; }

    //Control de vida
    bool estaVivo() const { return vivo; }
    void eliminar() { vivo = false; }

    void permitirAtravesarBomba(Celda celda);
    void desactivarAtravesarBomba() { puedeAtravesarBomba = false; }
    bool puedeAtravesarUnaBomba() const { return puedeAtravesarBomba; }
    Celda getBombaAtravesable() const { return bombaAtravesable; }

    // Power-ups. Cada mejora tiene un tope (MAX_BOMBAS, MAX_ALCANCE,
    // MAX_VELOCIDAD_JUGADOR); por encima del tope el power-up no hace nada.
    void aplicarPowerUp(TipoPowerUp tipo);
    int getMaxBombas() const { return maxBombas; }
    int getAlcance() const { return alcance; }
    float getVelocidad() const { return velocidad; }
};