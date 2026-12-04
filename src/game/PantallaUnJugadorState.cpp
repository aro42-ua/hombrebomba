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

    // Jugador de frente, saltando de alegría.
    void dibujarJugadorSaltando(const char* id, float cx, float pieY, float lado, float tiempo)
    {
        const Texture2D& textura = TextureManager::get(id);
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

    // Fuegos artificiales: cada cohete estalla en un punto distinto en cada
    // ciclo. Todo se deriva del tiempo, sin guardar estado.
    void dibujarFuegosArtificiales(float tiempo)
    {
        constexpr int COHETES = 4;
        constexpr int CHISPAS = 28;
        constexpr float PERIODO = 1.9f;
        constexpr Color COLORES[] = {
            { 255, 214, 64, 255 }, { 255, 110, 80, 255 }, { 110, 210, 255, 255 },
            { 150, 255, 140, 255 }, { 255, 140, 230, 255 }
        };

        for (int c = 0; c < COHETES; ++c) {
            const float tc = tiempo + c * PERIODO / COHETES;
            const unsigned int ciclo = static_cast<unsigned int>(tc / PERIODO);
            const float t = std::fmod(tc, PERIODO) / PERIODO;  // 0..1
            const unsigned int h = (ciclo * 31u + c * 7u + 1u) * 2654435761u;

            const float cx = 60.0f + static_cast<float>(h % (ANCHO_VENTANA - 120));
            const float cy = 40.0f + static_cast<float>((h >> 12) % 200);
            const Color base = COLORES[(h >> 20) % 5];
            const unsigned char alfa = static_cast<unsigned char>(255.0f * (1.0f - t));
            const float radio = 90.0f * std::sqrt(t);
            const float caida = 40.0f * t * t;

            for (int i = 0; i < CHISPAS; ++i) {
                const float angulo = i * 6.2832f / CHISPAS;
                const float x = cx + std::cos(angulo) * radio;
                const float y = cy + std::sin(angulo) * radio + caida;
                DrawRectangleV({ x - 2.0f, y - 2.0f }, { 4.0f, 4.0f },
                               { base.r, base.g, base.b, alfa });
            }
            // Destello central al principio de la explosión.
            if (t < 0.25f) {
                DrawCircleV({ cx, cy }, 14.0f * (1.0f - t * 4.0f), { 255, 255, 230, 220 });
            }
        }
    }

    // Trofeo dorado con rayos girando detrás y un brillo que lo recorre.
    void dibujarTrofeo(float cx, float arriba, float tiempo)
    {
        const float y = arriba + std::sin(tiempo * 2.5f) * 5.0f;
        const Vector2 centro = { cx, y + 40.0f };

        // Rayos
        constexpr int RAYOS = 12;
        for (int i = 0; i < RAYOS; ++i) {
            const float a = tiempo * 0.6f + i * 6.2832f / RAYOS;
            const float d = 0.12f;
            const Vector2 p1 = { centro.x + std::cos(a - d) * 130.0f, centro.y + std::sin(a - d) * 130.0f };
            const Vector2 p2 = { centro.x + std::cos(a + d) * 130.0f, centro.y + std::sin(a + d) * 130.0f };
            DrawTriangle(centro, p2, p1, { 255, 214, 64, 40 });
        }

        const Color oro = { 246, 186, 40, 255 };
        const Color oroClaro = { 255, 232, 120, 255 };
        const Color oroOscuro = { 176, 110, 16, 255 };
        const Color contorno = { 70, 36, 6, 255 };

        // Asas
        DrawRing({ cx - 46.0f, y + 26.0f }, 12.0f, 22.0f, 90.0f, 270.0f, 16, contorno);
        DrawRing({ cx - 46.0f, y + 26.0f }, 14.0f, 20.0f, 90.0f, 270.0f, 16, oro);
        DrawRing({ cx + 46.0f, y + 26.0f }, 12.0f, 22.0f, -90.0f, 90.0f, 16, contorno);
        DrawRing({ cx + 46.0f, y + 26.0f }, 14.0f, 20.0f, -90.0f, 90.0f, 16, oro);

        // Copa
        const Rectangle copa = { cx - 48.0f, y, 96.0f, 66.0f };
        DrawRectangleRounded({ copa.x - 3, copa.y - 3, copa.width + 6, copa.height + 6 }, 0.5f, 8, contorno);
        DrawRectangleRounded(copa, 0.5f, 8, oro);
        DrawRectangleRounded({ copa.x + 6, copa.y + 4, 22, copa.height - 16 }, 0.6f, 8, oroClaro);
        DrawRectangleRounded({ copa.x + copa.width - 22, copa.y + 8, 14, copa.height - 20 }, 0.6f, 8, oroOscuro);
        DrawRectangle(static_cast<int>(copa.x) - 3, static_cast<int>(copa.y) - 3,
                      static_cast<int>(copa.width) + 6, 10, contorno);
        DrawRectangle(static_cast<int>(copa.x), static_cast<int>(copa.y),
                      static_cast<int>(copa.width), 5, oroClaro);

        // Pie y peana
        DrawRectangle(static_cast<int>(cx) - 11, static_cast<int>(y) + 66, 22, 22, contorno);
        DrawRectangle(static_cast<int>(cx) - 8, static_cast<int>(y) + 66, 16, 22, oroOscuro);
        DrawRectangle(static_cast<int>(cx) - 38, static_cast<int>(y) + 86, 76, 18, contorno);
        DrawRectangle(static_cast<int>(cx) - 35, static_cast<int>(y) + 88, 70, 13, oro);
        DrawRectangle(static_cast<int>(cx) - 35, static_cast<int>(y) + 88, 70, 4, oroClaro);

        // Emblema (pentágono girando) centrado en la copa
        DrawPoly({ cx, y + 30.0f }, 5, 13.0f, -90.0f + tiempo * 40.0f, oroClaro);
        DrawPolyLinesEx({ cx, y + 30.0f }, 5, 13.0f, -90.0f + tiempo * 40.0f, 2.0f, oroOscuro);

        // Destello que cruza la copa cada pocos segundos
        const float fase = std::fmod(tiempo, 3.0f);
        if (fase < 0.6f) {
            const float x = copa.x + fase / 0.6f * copa.width;
            DrawRectangle(static_cast<int>(x) - 3, static_cast<int>(copa.y) + 6, 6,
                          static_cast<int>(copa.height) - 12, { 255, 255, 255, 170 });
        }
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
    dibujarJugadorSaltando("jugador1", 62.0f, 470.0f, 76.0f, tiempo);
    dibujarJugadorSaltando("jugador1", ANCHO_VENTANA - 62.0f, 470.0f, 76.0f, tiempo + 0.4f);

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

void PantallaUnJugadorState::renderVictoria() const
{
    ui::dibujarFondo("fondo_submenu");
    dibujarTinte({ 8, 10, 40, 120 }, 160);
    dibujarFuegosArtificiales(tiempo);
    dibujarConfeti(tiempo);

    ui::dibujarTitulo("VICTORIA", 40, 76, tiempo);
    ui::dibujarTextoSombra(TextFormat("Has superado los %d niveles", NUM_NIVELES),
                           128, 24, RAYWHITE);

    dibujarTrofeo(ANCHO_VENTANA / 2.0f, 176.0f, tiempo);

    // Los cuatro jugadores celebran: dos junto al trofeo y dos a los lados.
    dibujarJugadorSaltando("jugador2", ANCHO_VENTANA / 2.0f - 150.0f, 290.0f, 72.0f, tiempo + 0.2f);
    dibujarJugadorSaltando("jugador3", ANCHO_VENTANA / 2.0f + 150.0f, 290.0f, 72.0f, tiempo + 0.6f);
    dibujarJugadorSaltando("jugador1", 62.0f, 480.0f, 76.0f, tiempo);
    dibujarJugadorSaltando("jugador4", ANCHO_VENTANA - 62.0f, 480.0f, 76.0f, tiempo + 0.4f);

    ui::dibujarPanel({ ANCHO_VENTANA / 2.0f - 270.0f, 318.0f, 540.0f, 168.0f });
    dibujarProgreso(NUM_NIVELES, 362, tiempo);
    DrawLineEx({ ANCHO_VENTANA / 2.0f - 230.0f, 404.0f },
               { ANCHO_VENTANA / 2.0f + 230.0f, 404.0f }, 2.0f, { 98, 108, 156, 120 });
    dibujarVidas(vidas, 446, tiempo, vidas);

    ui::dibujarBoton("Volver al menu", 552, 300.0f, 52.0f, true, tiempo);
    ui::dibujarTextoSombra("Pulsa ENTER para volver al menu", ALTO_VENTANA - 44, 18, LIGHTGRAY);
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
            renderVictoria();
            break;
    }

    EndDrawing();
}
