#include <game/PantallaUnJugadorState.hpp>
#include <game/MainGameState.hpp>
#include <game/MenuState.hpp>
#include <core/StateMachine.hpp>
#include <game/Niveles.hpp>
#include <game/Constantes.hpp>
#include <graphics/EstiloUI.hpp>
#include <graphics/TextureManager.hpp>
#include <cmath>
#include <memory>

extern "C" {
    #include <raylib.h>
}

namespace {
    void dibujarCentrado(const char* texto, int y, int tamano, Color color)
    {
        DrawText(
            texto,
            ANCHO_VENTANA / 2 - MeasureText(texto, tamano) / 2,
            y,
            tamano,
            color
        );
    }

    // Confeti que cae en bucle. Cada trozo se calcula solo a partir del
    // tiempo, así que no hace falta guardar estado.
    void dibujarConfeti(float tiempo)
    {
        constexpr int CANTIDAD = 70;
        constexpr Color COLORES[] = {
            { 255, 214, 64, 255 }, { 240, 96, 64, 255 }, { 96, 200, 255, 255 },
            { 120, 230, 120, 255 }, { 250, 140, 220, 255 }
        };
        for (int i = 0; i < CANTIDAD; ++i) {
            const unsigned int h = static_cast<unsigned int>(i) * 2654435761u;
            const float velocidad = 60.0f + static_cast<float>(h % 90);
            const float baseX = static_cast<float>((h >> 8) % ANCHO_VENTANA);
            const float desfase = static_cast<float>((h >> 16) % ALTO_VENTANA);
            const float y = std::fmod(desfase + tiempo * velocidad, ALTO_VENTANA + 20.0f) - 10.0f;
            const float x = baseX + std::sin(tiempo * 2.0f + i) * 14.0f;
            // El trozo "gira": su ancho oscila entre 2 y 8 px.
            const float ancho = 2.0f + std::fabs(std::sin(tiempo * 4.0f + i * 0.7f)) * 6.0f;
            DrawRectangleV({ x - ancho / 2.0f, y }, { ancho, 6.0f }, COLORES[i % 5]);
        }
    }

    // Jugador azul de frente, saltando de alegría.
    void dibujarJugadorSaltando(float cx, float pieY, float lado, float tiempo)
    {
        const Texture2D& textura = TextureManager::get("jugador1");
        const float anchoFrame = textura.width / 4.0f;
        const float altoFrame = textura.height / 4.0f;
        const int frame = static_cast<int>(tiempo * 8.0f) % 4;
        const float salto = std::fabs(std::sin(tiempo * 4.0f)) * 22.0f;

        // Sombra en el suelo, más pequeña cuanto más alto salta.
        const float radioSombra = lado * 0.3f * (1.0f - salto / 60.0f);
        DrawEllipse(static_cast<int>(cx), static_cast<int>(pieY), radioSombra, radioSombra * 0.35f,
                    { 0, 0, 0, 120 });

        DrawTexturePro(
            textura,
            { frame * anchoFrame, 0.0f, anchoFrame, altoFrame },
            { cx - lado / 2.0f, pieY - lado - salto, lado, lado },
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );
    }

    // Camino de niveles: superados en naranja, el siguiente parpadea (en
    // verde, o en rojo si es donde se ha fallado) y el resto quedan apagados.
    void dibujarProgreso(int superados, int cy, float tiempo, bool fallado = false)
    {
        constexpr float SEPARACION = 92.0f;
        constexpr float RADIO = 22.0f;
        const float inicioX = ANCHO_VENTANA / 2.0f - SEPARACION * (NUM_NIVELES - 1) / 2.0f;

        for (int i = 0; i + 1 < NUM_NIVELES; ++i) {
            const float x1 = inicioX + i * SEPARACION + RADIO;
            const float x2 = inicioX + (i + 1) * SEPARACION - RADIO;
            const Color color = i + 1 < superados ? Color{ 255, 176, 52, 255 }
                                                  : Color{ 70, 78, 110, 255 };
            DrawLineEx({ x1, static_cast<float>(cy) }, { x2, static_cast<float>(cy) }, 6.0f, color);
        }

        for (int i = 0; i < NUM_NIVELES; ++i) {
            const float x = inicioX + i * SEPARACION;
            const int numero = i + 1;
            const char* texto = TextFormat("%d", numero);
            Color relleno = { 40, 46, 76, 255 };
            Color borde = { 98, 108, 156, 255 };
            Color colorTexto = { 150, 158, 190, 255 };
            float radio = RADIO;

            if (numero <= superados) {
                relleno = { 226, 120, 24, 255 };
                borde = { 255, 236, 140, 255 };
                colorTexto = WHITE;
            } else if (numero == superados + 1) {
                radio += std::sin(tiempo * 6.0f) * 2.5f;
                if (fallado) {
                    relleno = { 90, 16, 24, 255 };
                    borde = { 255, 92, 72, 255 };
                    colorTexto = { 255, 200, 190, 255 };
                } else {
                    relleno = { 28, 64, 40, 255 };
                    borde = { 140, 255, 150, 255 };
                    colorTexto = { 200, 255, 200, 255 };
                }
            }

            DrawCircle(static_cast<int>(x) + 3, cy + 4, radio, { 0, 0, 0, 120 });
            DrawCircle(static_cast<int>(x), cy, radio + 3.0f, borde);
            DrawCircle(static_cast<int>(x), cy, radio, relleno);
            DrawText(texto, static_cast<int>(x) - MeasureText(texto, 24) / 2, cy - 11, 24, colorTexto);
        }
    }

    // Una cabeza de jugador por cada vida. Con huecos > vidas se dibujan
    // también las perdidas: en gris, tachadas, y la última parpadeando.
    void dibujarVidas(int vidas, int cy, float tiempo, int huecos)
    {
        const Texture2D& textura = TextureManager::get("jugador1");
        const float anchoFrame = textura.width / 4.0f;
        const float altoFrame = textura.height / 4.0f;
        constexpr float LADO = 58.0f;
        constexpr float SEPARACION = 54.0f;

        const char* etiqueta = "Vidas";
        const int anchoEtiqueta = MeasureText(etiqueta, 24);
        const float anchoTotal = anchoEtiqueta + 16.0f + SEPARACION * huecos;
        float x = ANCHO_VENTANA / 2.0f - anchoTotal / 2.0f;

        DrawText(etiqueta, static_cast<int>(x) + 2, cy - 10, 24, { 0, 0, 0, 140 });
        DrawText(etiqueta, static_cast<int>(x), cy - 12, 24, RAYWHITE);
        x += anchoEtiqueta + 16.0f;

        for (int i = 0; i < huecos; ++i) {
            const bool viva = i < vidas;
            const float bote = viva ? std::fabs(std::sin(tiempo * 4.0f + i * 0.6f)) * 4.0f : 0.0f;
            Color tinte = WHITE;
            if (!viva) {
                // La vida recién perdida parpadea en rojo; las demás, grises.
                const bool parpadea = i == vidas && std::fmod(tiempo, 0.8f) < 0.4f;
                tinte = parpadea ? Color{ 255, 90, 90, 220 } : Color{ 70, 70, 84, 200 };
            }
            const Rectangle destino = { x + i * SEPARACION, cy - LADO / 2.0f - bote, LADO, LADO };
            DrawTexturePro(textura, { 0.0f, 0.0f, anchoFrame, altoFrame }, destino,
                           { 0.0f, 0.0f }, 0.0f, tinte);

            if (!viva) {
                const float cx = destino.x + LADO / 2.0f;
                const float cyCruz = destino.y + LADO / 2.0f;
                constexpr float M = 12.0f;
                DrawLineEx({ cx - M, cyCruz - M }, { cx + M, cyCruz + M }, 5.0f, { 230, 40, 40, 255 });
                DrawLineEx({ cx + M, cyCruz - M }, { cx - M, cyCruz + M }, 5.0f, { 230, 40, 40, 255 });
            }
        }
    }

    // Tiñe toda la pantalla y oscurece los bordes de arriba y abajo.
    void dibujarTinte(Color color, unsigned char oscuridadBordes)
    {
        DrawRectangle(0, 0, ANCHO_VENTANA, ALTO_VENTANA, color);
        const Color negro = { 0, 0, 0, oscuridadBordes };
        const Color transparente = { 0, 0, 0, 0 };
        DrawRectangleGradientV(0, 0, ANCHO_VENTANA, 160, negro, transparente);
        DrawRectangleGradientV(0, ALTO_VENTANA - 160, ANCHO_VENTANA, 160, transparente, negro);
    }

    // Fantasma del jugador que sube y se desvanece en bucle.
    void dibujarFantasma(float cx, float yInicio, float lado, float tiempo)
    {
        constexpr float DURACION = 2.4f;
        const float t = std::fmod(tiempo, DURACION) / DURACION;  // 0..1
        const Texture2D& textura = TextureManager::get("jugador1");
        const float anchoFrame = textura.width / 4.0f;
        const float altoFrame = textura.height / 4.0f;

        const float y = yInicio - t * 170.0f;
        const float x = cx + std::sin(t * 6.28f * 2.0f) * 12.0f;
        const unsigned char alfa = static_cast<unsigned char>(200.0f * (1.0f - t));

        DrawTexturePro(
            textura,
            { 0.0f, 0.0f, anchoFrame, altoFrame },
            { x - lado / 2.0f, y - lado, lado, lado },
            { 0.0f, 0.0f },
            0.0f,
            { 190, 220, 255, alfa }
        );
    }

    // Enemigo de frente, animado y dando saltitos (los enemigos celebran).
    void dibujarEnemigoBailando(const char* id, float cx, float pieY, float lado, float tiempo)
    {
        const Texture2D& textura = TextureManager::get(id);
        const float anchoFrame = textura.width / 4.0f;
        const float altoFrame = textura.height / 4.0f;
        const int frame = static_cast<int>(tiempo * 7.0f) % 4;
        const float salto = std::fabs(std::sin(tiempo * 5.0f)) * 14.0f;

        DrawEllipse(static_cast<int>(cx), static_cast<int>(pieY), lado * 0.28f, lado * 0.1f,
                    { 0, 0, 0, 120 });
        DrawTexturePro(
            textura,
            { frame * anchoFrame, 0.0f, anchoFrame, altoFrame },
            { cx - lado / 2.0f, pieY - lado - salto, lado, lado },
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );
    }

    // Murciélago que cruza la pantalla de izquierda a derecha en bucle.
    void dibujarMurcielagoVolando(float y, float velocidad, float desfase, float tiempo)
    {
        const Texture2D& textura = TextureManager::get("murcielago");
        const float anchoFrame = textura.width / 4.0f;
        const float altoFrame = textura.height / 4.0f;
        constexpr float LADO = 64.0f;
        const int frame = static_cast<int>(tiempo * 10.0f) % 4;
        const float recorrido = ANCHO_VENTANA + 2.0f * LADO;
        const float x = std::fmod(desfase + tiempo * velocidad, recorrido) - LADO;
        const float ondula = std::sin(tiempo * 3.0f + desfase) * 10.0f;

        DrawTexturePro(
            textura,
            { frame * anchoFrame, 0.0f, anchoFrame, altoFrame },
            { x, y + ondula, LADO, LADO },
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );
    }
}

PantallaUnJugadorState::PantallaUnJugadorState(TipoPantallaUnJugador tipo, int nivel,
                                               int vidas, unsigned int semilla)
    : tipo(tipo), nivel(nivel), vidas(vidas), semilla(semilla)
{
}

void PantallaUnJugadorState::init()
{
}

void PantallaUnJugadorState::jugarNivel(int numero, int vidasPartida)
{
    state_machine->add_state(
        std::make_unique<MainGameState>(PartidaUnJugador{ numero, vidasPartida }, semilla),
        true
    );
}

void PantallaUnJugadorState::volverAlMenu()
{
    state_machine->add_state(std::make_unique<MenuState>(semilla), true);
}

void PantallaUnJugadorState::handleInput()
{
    if (tipo == TipoPantallaUnJugador::GameOver) {
        if (IsKeyPressed(KEY_BACKSPACE)) {
            volverAlMenu();
            return;
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) {
            opcionGameOver = 1 - opcionGameOver;
        }
    }

    if (!IsKeyPressed(KEY_ENTER)) {
        return;
    }

    switch (tipo) {
        case TipoPantallaUnJugador::NivelSuperado:
            jugarNivel(nivel + 1, vidas);
            break;
        case TipoPantallaUnJugador::VidaPerdida:
            jugarNivel(nivel, vidas);
            break;
        case TipoPantallaUnJugador::GameOver:
            if (opcionGameOver == 0) {
                jugarNivel(nivel, VIDAS_INICIALES);
            } else {
                volverAlMenu();
            }
            break;
        case TipoPantallaUnJugador::Victoria:
            volverAlMenu();
            break;
    }
}

void PantallaUnJugadorState::update(float deltaTime)
{
    tiempo += deltaTime;
}

void PantallaUnJugadorState::renderNivelSuperado() const
{
    ui::dibujarFondo("fondo_submenu");
    dibujarConfeti(tiempo);

    ui::dibujarTitulo(TextFormat("NIVEL %d SUPERADO", nivel), 60, 50, tiempo);
    ui::dibujarTextoSombra(getNivel(nivel).nombre, 128, 26, ui::AMARILLO);

    // Dos jugadores celebrándolo a los lados del panel.
    dibujarJugadorSaltando(62.0f, 470.0f, 76.0f, tiempo);
    dibujarJugadorSaltando(ANCHO_VENTANA - 62.0f, 470.0f, 76.0f, tiempo + 0.4f);

    ui::dibujarPanel({ ANCHO_VENTANA / 2.0f - 270.0f, 180.0f, 540.0f, 300.0f });

    ui::dibujarTextoSombra("Progreso", 200, 20, LIGHTGRAY);
    dibujarProgreso(nivel, 258, tiempo);

    DrawLineEx({ ANCHO_VENTANA / 2.0f - 230.0f, 304.0f },
               { ANCHO_VENTANA / 2.0f + 230.0f, 304.0f }, 2.0f, { 98, 108, 156, 120 });
    dibujarVidas(vidas, 342, tiempo, vidas);

    DrawLineEx({ ANCHO_VENTANA / 2.0f - 230.0f, 382.0f },
               { ANCHO_VENTANA / 2.0f + 230.0f, 382.0f }, 2.0f, { 98, 108, 156, 120 });
    ui::dibujarTextoSombra("Siguiente nivel", 398, 20, LIGHTGRAY);
    ui::dibujarTextoSombra(
        TextFormat("Nivel %d: %s", nivel + 1, getNivel(nivel + 1).nombre),
        428, 28, { 140, 255, 150, 255 }
    );

    ui::dibujarBoton("Continuar", 548, 260.0f, 52.0f, true, tiempo);
    ui::dibujarTextoSombra("Pulsa ENTER para continuar", ALTO_VENTANA - 44, 18, LIGHTGRAY);
}

void PantallaUnJugadorState::renderVidaPerdida() const
{
    ui::dibujarFondo("fondo_submenu");
    dibujarTinte({ 110, 0, 12, 70 }, 140);

    ui::dibujarTitulo("HAS PERDIDO UNA VIDA", 60, 44, tiempo, ui::TITULO_ROJO);
    ui::dibujarTextoSombra(TextFormat("Nivel %d: %s", nivel, getNivel(nivel).nombre),
                           124, 24, ui::AMARILLO);

    // El alma del jugador sube a ambos lados del panel.
    dibujarFantasma(62.0f, 470.0f, 70.0f, tiempo);
    dibujarFantasma(ANCHO_VENTANA - 62.0f, 470.0f, 70.0f, tiempo + 1.2f);

    ui::dibujarPanel({ ANCHO_VENTANA / 2.0f - 270.0f, 176.0f, 540.0f, 270.0f });

    ui::dibujarTextoSombra(vidas == 1 ? "Te queda 1 vida"
                                      : TextFormat("Te quedan %d vidas", vidas),
                           196, 30, RAYWHITE);
    const int huecos = vidas + 1 > VIDAS_INICIALES ? vidas + 1 : VIDAS_INICIALES;
    dibujarVidas(vidas, 270, tiempo, huecos);

    DrawLineEx({ ANCHO_VENTANA / 2.0f - 230.0f, 318.0f },
               { ANCHO_VENTANA / 2.0f + 230.0f, 318.0f }, 2.0f, { 98, 108, 156, 120 });
    ui::dibujarTextoSombra("Progreso", 332, 20, LIGHTGRAY);
    dibujarProgreso(nivel - 1, 390, tiempo, true);

    ui::dibujarBoton("Reintentar", 528, 260.0f, 52.0f, true, tiempo);
    ui::dibujarTextoSombra("Pulsa ENTER para repetir el nivel", ALTO_VENTANA - 44, 18, LIGHTGRAY);
}

void PantallaUnJugadorState::renderGameOver() const
{
    ui::dibujarFondo("fondo_submenu");
    dibujarTinte({ 40, 0, 6, 160 }, 220);

    dibujarMurcielagoVolando(150.0f, 90.0f, 0.0f, tiempo);
    dibujarMurcielagoVolando(20.0f, 130.0f, 400.0f, tiempo);

    ui::dibujarTitulo("GAME OVER", 56, 76, tiempo, ui::TITULO_ROJO);
    ui::dibujarTextoSombra("Te has quedado sin vidas", 146, 24, RAYWHITE);

    // Los enemigos celebran la victoria a los lados del panel.
    dibujarEnemigoBailando("esqueleto", 62.0f, 440.0f, 74.0f, tiempo);
    dibujarEnemigoBailando("esqueleto", ANCHO_VENTANA - 62.0f, 440.0f, 74.0f, tiempo + 0.3f);

    ui::dibujarPanel({ ANCHO_VENTANA / 2.0f - 270.0f, 190.0f, 540.0f, 236.0f });

    ui::dibujarTextoSombra("Has caido en", 206, 20, LIGHTGRAY);
    ui::dibujarTextoSombra(TextFormat("Nivel %d: %s", nivel, getNivel(nivel).nombre),
                           232, 28, { 255, 140, 120, 255 });
    dibujarProgreso(nivel - 1, 302, tiempo, true);

    DrawLineEx({ ANCHO_VENTANA / 2.0f - 230.0f, 344.0f },
               { ANCHO_VENTANA / 2.0f + 230.0f, 344.0f }, 2.0f, { 98, 108, 156, 120 });
    dibujarVidas(0, 384, tiempo, VIDAS_INICIALES);

    ui::dibujarBoton("Reintentar", 492, 300.0f, 50.0f, opcionGameOver == 0, tiempo);
    ui::dibujarBoton("Volver al menu", 558, 300.0f, 50.0f, opcionGameOver == 1, tiempo);
    ui::dibujarTextoSombra("Flechas y ENTER, RETROCESO para volver al menu",
                           ALTO_VENTANA - 44, 18, LIGHTGRAY);
}

void PantallaUnJugadorState::render()
{
    BeginDrawing();
    ClearBackground({ 24, 33, 27, 255 });

    switch (tipo) {
        case TipoPantallaUnJugador::NivelSuperado:
            renderNivelSuperado();
            break;

        case TipoPantallaUnJugador::VidaPerdida:
            renderVidaPerdida();
            break;

        case TipoPantallaUnJugador::GameOver:
            renderGameOver();
            break;

        case TipoPantallaUnJugador::Victoria:
            dibujarCentrado("HAS GANADO!", 180, 50, YELLOW);
            dibujarCentrado(TextFormat("Has superado los %d niveles", NUM_NIVELES),
                            270, 26, RAYWHITE);
            dibujarCentrado(TextFormat("Vidas restantes: %d", vidas), 320, 22, BLUE);
            dibujarCentrado("Pulsa ENTER para volver al menu", 470, 20, GRAY);
            break;
    }

    EndDrawing();
}
