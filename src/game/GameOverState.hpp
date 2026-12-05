#pragma once
// ---------------------------------------------------------------------------
// GameOverState.hpp — Fin de una partida del modo 2 jugadores
//
// Muestra al ganador (o el empate) en un podio. Con las flechas se elige
// entre "Jugar de nuevo" (nuevo tablero) y "Volver al menu"; ENTER confirma.
// RETROCESO vuelve al menú directamente.
// ---------------------------------------------------------------------------

#include <core/GameState.hpp>

class GameOverState : public GameState
{
public:
    // ganador: 1 o 2, o 0 si es empate.
    GameOverState(int ganador, unsigned int semilla);

    void init() override;
    void handleInput() override;
    void update(float deltaTime) override;
    void render() override;

    void pause() override {};
    void resume() override {};

private:
    void volverAlMenu();

    int ganador;
    unsigned int semilla;
    float tiempo = 0.0f;     // reloj para las animaciones
    int opcion = 0;          // 0: jugar de nuevo, 1: volver al menú
};
