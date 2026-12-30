#include <game/MenuState.hpp>
#include <game/MainGameState.hpp>
#include <core/StateMachine.hpp>
#include <game/Constantes.hpp>
#include <game/Niveles.hpp>
#include <graphics/EstiloUI.hpp>
#include <i18n/I18n.hpp>
#include <memory>

extern "C" {
    #include <raylib.h>
}

using namespace ui;

namespace {
    constexpr int CANTIDAD_OPCIONES = 4;
    constexpr int TAMANO_TITULO = 64;
    constexpr int TAMANO_SUBTITULO = 48;
    constexpr int TAMANO_OPCION = 26;
}

MenuState::MenuState(unsigned int semilla)
    : semilla(semilla)
{
}

void MenuState::init()
{
}

void MenuState::handleInput()
{
    if (mostrandoCreditos) {
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
            mostrandoCreditos = false;
        }
        return;
    }

    if (mostrandoNiveles) {
        handleInputNiveles();
        return;
    }

    if (IsKeyPressed(KEY_UP)) {
        opcionSeleccionada =
            (opcionSeleccionada + CANTIDAD_OPCIONES - 1) % CANTIDAD_OPCIONES;
    }
    if (IsKeyPressed(KEY_DOWN)) {
        opcionSeleccionada = (opcionSeleccionada + 1) % CANTIDAD_OPCIONES;
    }

    if (!IsKeyPressed(KEY_ENTER)) {
        return;
    }

    switch (opcionSeleccionada) {
        case 0:
            mostrandoNiveles = true;
            nivelSeleccionado = 0;
            break;
        case 1:
            state_machine->add_state(
                std::make_unique<MainGameState>(semilla),
                true
            );
            break;
        case 2:
            mostrandoCreditos = true;
            break;
        case 3:
            state_machine->stop();
            break;
        default:
            break;
    }
}

void MenuState::handleInputNiveles()
{
    // ESC cierra la ventana (tecla de salida por defecto de raylib), así que
    // para volver se usa RETROCESO.
    if (IsKeyPressed(KEY_BACKSPACE)) {
        mostrandoNiveles = false;
        return;
    }

    if (IsKeyPressed(KEY_UP)) {
        nivelSeleccionado = (nivelSeleccionado + NUM_NIVELES - 1) % NUM_NIVELES;
    }
    if (IsKeyPressed(KEY_DOWN)) {
        nivelSeleccionado = (nivelSeleccionado + 1) % NUM_NIVELES;
    }

    if (IsKeyPressed(KEY_ENTER)) {
        state_machine->add_state(
            std::make_unique<MainGameState>(
                PartidaUnJugador{ nivelSeleccionado + 1, VIDAS_INICIALES },
                semilla
            ),
            true
        );
    }
}

void MenuState::renderNiveles() const
{
    dibujarFondo("fondo_submenu");
    dibujarTitulo(_("1 JUGADOR"), 70, TAMANO_SUBTITULO, tiempo);
    dibujarTextoSombra(_("Elige el nivel"), 150, 22, RAYWHITE);

    const int inicioY = 222;
    const int separacion = 60;

    for (int i = 0; i < NUM_NIVELES; ++i) {
        dibujarBoton(
            // TRADUCTORES: %d es el número de nivel y %s su nombre.
            TextFormat(_("Nivel %d: %s"), i + 1, _(getNivel(i + 1).nombre)),
            inicioY + i * separacion,
            430.0f,
            46.0f,
            i == nivelSeleccionado,
            tiempo
        );
    }

    dibujarTextoSombra(
        TextFormat(P_("Empiezas con %d vida. Mata a todos los enemigos.",
                      "Empiezas con %d vidas. Mata a todos los enemigos.",
                      VIDAS_INICIALES),
                   VIDAS_INICIALES),
        inicioY + NUM_NIVELES * separacion - 4, 18, AMARILLO
    );
    dibujarTextoSombra(_("Flechas y ENTER para jugar, RETROCESO para volver"),
                          ALTO_VENTANA - 44, 18, LIGHTGRAY);
}

void MenuState::update(float deltaTime)
{
    tiempo += deltaTime;
}

void MenuState::render()
{
    BeginDrawing();
    ClearBackground({ 14, 16, 42, 255 });

    if (mostrandoCreditos) {
        dibujarFondo("fondo_submenu");
        dibujarTitulo(_("CRÉDITOS"), 120, TAMANO_SUBTITULO, tiempo);
        dibujarPanel({ ANCHO_VENTANA / 2.0f - 260.0f, 220.0f, 520.0f, 180.0f });
        dibujarTextoSombra("Hombrebomba", 245, TAMANO_OPCION + 4, AMARILLO);
        dibujarTextoSombra(_("Desarrollo: Ángel, Samuel, Antonio y Abel"),
                              310, 18, RAYWHITE);
        dibujarTextoSombra(_("Hecho con raylib"), 350, 18, LIGHTGRAY);
        dibujarBoton(_("Volver"), 470, 220.0f, 46.0f, true, tiempo);
        dibujarTextoSombra(_("Pulsa ESC o ENTER para volver"), ALTO_VENTANA - 44, 18, LIGHTGRAY);
        EndDrawing();
        return;
    }

    if (mostrandoNiveles) {
        renderNiveles();
        EndDrawing();
        return;
    }

    dibujarFondo("fondo_menu");
    dibujarTitulo("HOMBREBOMBA", 90, TAMANO_TITULO, tiempo);
    dibujarTextoSombra(_("Selecciona un modo de juego"), 178, 22, RAYWHITE);

    const char* opciones[CANTIDAD_OPCIONES] = {
        N_("1 jugador"),
        N_("2 jugadores"),
        N_("Créditos"),
        N_("Salir")
    };
    const int inicioY = 260;
    const int separacion = 64;

    for (int i = 0; i < CANTIDAD_OPCIONES; ++i) {
        dibujarBoton(
            _(opciones[i]),
            inicioY + i * separacion,
            320.0f,
            50.0f,
            i == opcionSeleccionada,
            tiempo
        );
    }

    dibujarTextoSombra(_("Usa las flechas y ENTER"), 500, 18, LIGHTGRAY);
    EndDrawing();
}
