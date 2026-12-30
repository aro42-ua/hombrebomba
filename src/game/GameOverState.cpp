#include <game/GameOverState.hpp>
#include <game/MainGameState.hpp>
#include <game/MenuState.hpp>
#include <core/StateMachine.hpp>
#include <game/Constantes.hpp>
#include <graphics/EstiloUI.hpp>
#include <graphics/ResourceManager.hpp>
#include <i18n/I18n.hpp>
#include <cmath>
#include <memory>

extern "C" {
    #include <raylib.h>
}

namespace {
    constexpr float LADO_JUGADOR = 96.0f;
    constexpr float BASE_PODIO = 446.0f;  // y del suelo del podio
    constexpr float ANCHO_PODIO = 160.0f;
    constexpr float SEPARACION_PODIO = 120.0f;  // del centro a cada columna

    constexpr Color COLOR_J1 = { 90, 170, 255, 255 };   // azul, como su sprite
    constexpr Color COLOR_J2 = { 255, 96, 88, 255 };    // rojo, como su sprite

    // Bloque del podio con su número grabado.
    void dibujarBloquePodio(float cx, float alto, const char* numero, Color cara, Color borde)
    {
        const Rectangle bloque = { cx - ANCHO_PODIO / 2.0f, BASE_PODIO - alto, ANCHO_PODIO, alto };

        DrawRectangle(static_cast<int>(bloque.x) + 6, static_cast<int>(bloque.y) + 8,
                      static_cast<int>(bloque.width), static_cast<int>(bloque.height),
                      { 0, 0, 0, 120 });
        DrawRectangleRec(bloque, borde);
        DrawRectangleRec({ bloque.x + 4, bloque.y + 4, bloque.width - 8, bloque.height - 8 }, cara);
        // Franja clara en la parte de arriba para dar volumen.
        DrawRectangleRec({ bloque.x + 4, bloque.y + 4, bloque.width - 8, 8 },
                         { 255, 255, 255, 70 });

        const int tamano = alto > 80.0f ? 56 : 40;
        const int x = static_cast<int>(cx) - ui::medirTexto(numero, tamano) / 2;
        const int y = static_cast<int>(bloque.y + alto / 2.0f) - tamano / 2 + 4;
        ui::dibujarTexto(numero, x + 3, y + 3, tamano, { 0, 0, 0, 90 });
        ui::dibujarTexto(numero, x, y, tamano, { 255, 255, 255, 230 });
    }

    // Jugador quieto en gris: el que ha perdido (o los dos, si es empate).
    void dibujarJugadorDerrotado(const char* id, float cx, float pieY, float tiempo)
    {
        const Texture2D& textura = ResourceManager::instance().texture(id);
        const float anchoFrame = textura.width / 4.0f;
        const float altoFrame = textura.height / 4.0f;
        // Se balancea despacio, cabizbajo.
        const float balanceo = std::sin(tiempo * 1.5f) * 3.0f;

        DrawEllipse(static_cast<int>(cx), static_cast<int>(pieY) - 2, LADO_JUGADOR * 0.3f,
                    LADO_JUGADOR * 0.1f, { 0, 0, 0, 110 });
        DrawTexturePro(
            textura,
            { 0.0f, 0.0f, anchoFrame, altoFrame },
            { cx - LADO_JUGADOR / 2.0f + balanceo,
              pieY - LADO_JUGADOR * (1.0f - ui::MARGEN_PIES_JUGADOR),
              LADO_JUGADOR, LADO_JUGADOR },
            { 0.0f, 0.0f },
            0.0f,
            { 120, 124, 140, 255 }
        );
    }

    // Corona dorada; `abajo` es la y de su base.
    void dibujarCorona(float cx, float abajo, float tiempo)
    {
        const Color oro = { 250, 196, 40, 255 };
        const Color oroClaro = { 255, 236, 130, 255 };
        const Color contorno = { 80, 40, 6, 255 };
        const float inclinacion = std::sin(tiempo * 3.0f) * 3.0f;
        const float w = 50.0f;
        const float h = 30.0f;
        const float x = cx - w / 2.0f;
        const float y = abajo - h;

        // Puntas (tres triángulos) sobre la banda.
        const float puntas[3] = { x + 6.0f, cx, x + w - 6.0f };
        for (float px : puntas) {
            DrawTriangle({ px, y - 4.0f + inclinacion * (px - cx) / w },
                         { px - 12.0f, y + 16.0f }, { px + 12.0f, y + 16.0f }, contorno);
            DrawTriangle({ px, y + inclinacion * (px - cx) / w },
                         { px - 9.0f, y + 16.0f }, { px + 9.0f, y + 16.0f }, oro);
            DrawCircleV({ px, y - 2.0f + inclinacion * (px - cx) / w }, 4.0f, oroClaro);
        }
        DrawRectangleRec({ x - 2.0f, y + 12.0f, w + 4.0f, h - 10.0f }, contorno);
        DrawRectangleRec({ x, y + 14.0f, w, h - 14.0f }, oro);
        DrawRectangleRec({ x, y + 14.0f, w, 4.0f }, oroClaro);
        // Joyas
        DrawCircleV({ cx, y + 22.0f }, 4.0f, { 230, 40, 60, 255 });
        DrawCircleV({ x + 10.0f, y + 22.0f }, 3.0f, { 60, 140, 255, 255 });
        DrawCircleV({ x + w - 10.0f, y + 22.0f }, 3.0f, { 60, 140, 255, 255 });
    }

    // Nombre del jugador bajo su columna del podio.
    void dibujarNombre(const char* texto, float cx, Color color)
    {
        const int tamano = 22;
        const int x = static_cast<int>(cx) - ui::medirTexto(texto, tamano) / 2;
        const int y = static_cast<int>(BASE_PODIO) + 14;
        ui::dibujarTexto(texto, x + 2, y + 2, tamano, ui::SOMBRA);
        ui::dibujarTexto(texto, x, y, tamano, color);
    }
}

GameOverState::GameOverState(int ganador, unsigned int semilla)
    : ganador(ganador), semilla(semilla)
{
}

void GameOverState::init()
{
}

void GameOverState::volverAlMenu()
{
    state_machine->add_state(std::make_unique<MenuState>(semilla), true);
}

void GameOverState::handleInput()
{
    // ESC cierra la ventana (tecla de salida por defecto de raylib), así que
    // para volver se usa RETROCESO, como en el resto de pantallas.
    if (IsKeyPressed(KEY_BACKSPACE)) {
        volverAlMenu();
        return;
    }

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) {
        opcion = 1 - opcion;
    }

    if (!IsKeyPressed(KEY_ENTER)) {
        return;
    }

    if (opcion == 0) {
        state_machine->add_state(
            std::make_unique<MainGameState>(semilla + 1),
            true
        );
    } else {
        volverAlMenu();
    }
}

void GameOverState::update(float deltaTime)
{
    tiempo += deltaTime;
}

void GameOverState::render()
{
    BeginDrawing();
    ClearBackground({ 14, 16, 42, 255 });

    ui::dibujarFondo("fondo_submenu");

    const float xJ1 = ANCHO_VENTANA / 2.0f - SEPARACION_PODIO;
    const float xJ2 = ANCHO_VENTANA / 2.0f + SEPARACION_PODIO;

    if (ganador == 0) {
        // Empate: los dos caen a la vez. Sin celebración y con tono frío.
        ui::dibujarTinte({ 20, 24, 40, 120 }, 180);
        ui::dibujarTitulo(_("EMPATE"), 50, 72, tiempo);
        ui::dibujarTextoSombra(_("Los dos jugadores han caído a la vez"), 136, 22, RAYWHITE);

        constexpr float ALTO = 80.0f;
        dibujarBloquePodio(xJ1, ALTO, "=", { 110, 116, 140, 255 }, { 50, 54, 72, 255 });
        dibujarBloquePodio(xJ2, ALTO, "=", { 110, 116, 140, 255 }, { 50, 54, 72, 255 });
        dibujarJugadorDerrotado("jugador1", xJ1, BASE_PODIO - ALTO, tiempo);
        dibujarJugadorDerrotado("jugador2", xJ2, BASE_PODIO - ALTO, tiempo + 1.0f);
    } else {
        // Hay ganador: celebración y podio.
        ui::dibujarTinte({ 8, 10, 40, 110 }, 160);
        ui::dibujarFuegosArtificiales(tiempo);
        ui::dibujarConfeti(tiempo);

        const bool ganaJ1 = ganador == 1;
        ui::dibujarTitulo(ganaJ1 ? _("GANA EL JUGADOR 1") : _("GANA EL JUGADOR 2"), 50, 52, tiempo);
        ui::dibujarTextoSombra(_("El último jugador en pie"), 124, 22,
                               ganaJ1 ? COLOR_J1 : COLOR_J2);

        constexpr float ALTO_GANADOR = 120.0f;
        constexpr float ALTO_PERDEDOR = 64.0f;
        const float xGanador = ganaJ1 ? xJ1 : xJ2;
        const float xPerdedor = ganaJ1 ? xJ2 : xJ1;

        dibujarBloquePodio(xGanador, ALTO_GANADOR, "1",
                           { 236, 168, 32, 255 }, { 120, 70, 10, 255 });
        dibujarBloquePodio(xPerdedor, ALTO_PERDEDOR, "2",
                           { 150, 156, 176, 255 }, { 66, 70, 90, 255 });

        const float pieGanador = BASE_PODIO - ALTO_GANADOR;
        ui::dibujarJugadorSaltando(ganaJ1 ? "jugador1" : "jugador2",
                                   xGanador, pieGanador, LADO_JUGADOR, tiempo);
        dibujarJugadorDerrotado(ganaJ1 ? "jugador2" : "jugador1",
                                xPerdedor, BASE_PODIO - ALTO_PERDEDOR, tiempo);

        // La corona sigue el salto del ganador (mismo cálculo que el salto).
        const float salto = std::fabs(std::sin(tiempo * 4.0f)) * 22.0f;
        dibujarCorona(xGanador,
                      pieGanador - LADO_JUGADOR * (1.0f - ui::MARGEN_PIES_JUGADOR) - salto + 22.0f,
                      tiempo);
    }

    dibujarNombre(_("JUGADOR 1"), xJ1, COLOR_J1);
    dibujarNombre(_("JUGADOR 2"), xJ2, COLOR_J2);

    ui::dibujarBoton(_("Jugar de nuevo"), 534, 300.0f, 50.0f, opcion == 0, tiempo);
    ui::dibujarBoton(_("Volver al menú"), 598, 300.0f, 50.0f, opcion == 1, tiempo);
    ui::dibujarTextoSombra(_("Flechas y ENTER, RETROCESO para volver al menú"),
                           ALTO_VENTANA - 32, 18, LIGHTGRAY);

    EndDrawing();
}
