#pragma once
// ---------------------------------------------------------------------------
// PantallaUnJugadorState.hpp — Modo un jugador (incidencia #17)
//
// Pantalla entre partidas del modo un jugador. MainGameState la abre al
// acabar un nivel y, según el tipo, ENTER lleva a un sitio u otro:
//
//   NivelSuperado  ENTER: siguiente nivel con las mismas vidas
//   VidaPerdida    ENTER: repite el nivel con las vidas que quedan
//   GameOver       Flechas eligen entre "Reintentar" (repite el nivel con
//                  todas las vidas) y "Volver al menu"; ENTER confirma.
//                  RETROCESO: vuelve al menú directamente
//   Victoria       ENTER: vuelve al menú (se han superado todos los niveles)
// ---------------------------------------------------------------------------
#include <core/GameState.hpp>

enum class TipoPantallaUnJugador {
    NivelSuperado,
    VidaPerdida,
    GameOver,
    Victoria
};

class PantallaUnJugadorState : public GameState
{
public:
    // nivel: el que se acaba de jugar. vidas: las que le quedan al jugador.
    PantallaUnJugadorState(TipoPantallaUnJugador tipo, int nivel, int vidas,
                           unsigned int semilla);

    void init() override;
    void handleInput() override;
    void update(float deltaTime) override;
    void render() override;

    void pause() override {};
    void resume() override {};

private:
    void jugarNivel(int numero, int vidasPartida);
    void volverAlMenu();
    void renderNivelSuperado() const;
    void renderVidaPerdida() const;
    void renderGameOver() const;
    void renderVictoria() const;

    TipoPantallaUnJugador tipo;
    int nivel;
    int vidas;
    unsigned int semilla;
    float tiempo = 0.0f;  // reloj para las animaciones de la pantalla
    int opcionGameOver = 0;  // 0: reintentar, 1: volver al menú
};
