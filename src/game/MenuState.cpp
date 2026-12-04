#include <game/MenuState.hpp>
#include <game/MainGameState.hpp>
#include <core/StateMachine.hpp>
#include <game/Constantes.hpp>
#include <game/Niveles.hpp>
#include <graphics/TextureManager.hpp>
#include <cmath>
#include <memory>

extern "C" {
    #include <raylib.h>
}

namespace {
    constexpr int CANTIDAD_OPCIONES = 4;
    constexpr int TAMANO_TITULO = 64;
    constexpr int TAMANO_SUBTITULO = 48;
    constexpr int TAMANO_OPCION = 26;

    // Paleta de los botones.
    constexpr Color BOTON_NORMAL        = { 28, 32, 56, 225 };
    constexpr Color BOTON_NORMAL_BRILLO = { 44, 50, 84, 225 };
    constexpr Color BOTON_NORMAL_BORDE  = { 98, 108, 156, 255 };
    constexpr Color BOTON_ACTIVO        = { 226, 120, 24, 255 };
    constexpr Color BOTON_ACTIVO_BRILLO = { 252, 176, 52, 255 };
    constexpr Color BOTON_ACTIVO_BORDE  = { 255, 236, 140, 255 };
    constexpr Color SOMBRA              = { 0, 0, 0, 140 };

    // Texto centrado con sombra paralela, para que se lea sobre el fondo.
    void dibujarCentradoSombra(const char* texto, int y, int tamano, Color color)
    {
        const int desplazamiento = tamano >= 30 ? 3 : 2;
        const int x = ANCHO_VENTANA / 2 - MeasureText(texto, tamano) / 2;
        DrawText(texto, x + desplazamiento, y + desplazamiento, tamano, SOMBRA);
        DrawText(texto, x, y, tamano, color);
    }

    // Título grande con contorno oscuro, sombra y un ligero balanceo.
    void dibujarTitulo(const char* texto, int y, int tamano, float tiempo)
    {
        const int ancho = MeasureText(texto, tamano);
        const int x = ANCHO_VENTANA / 2 - ancho / 2;
        const int yAnimada = y + static_cast<int>(std::sin(tiempo * 2.0f) * 4.0f);

        DrawText(texto, x + 6, yAnimada + 7, tamano, { 0, 0, 0, 160 });
        for (int dx = -4; dx <= 4; dx += 2) {
            for (int dy = -4; dy <= 4; dy += 2) {
                DrawText(texto, x + dx, yAnimada + dy, tamano, { 60, 20, 8, 255 });
            }
        }
        DrawText(texto, x, yAnimada + 3, tamano, { 230, 90, 20, 255 });
        DrawText(texto, x, yAnimada, tamano, { 255, 214, 64, 255 });
    }

    void dibujarFondo(const char* id)
    {
        const Texture2D& fondo = TextureManager::get(id);
        DrawTexturePro(
            fondo,
            { 0.0f, 0.0f, static_cast<float>(fondo.width), static_cast<float>(fondo.height) },
            { 0.0f, 0.0f, static_cast<float>(ANCHO_VENTANA), static_cast<float>(ALTO_VENTANA) },
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );
    }

    // Bomba animada (mecha encendida) que señala el botón activo.
    void dibujarBombaIndicador(float cx, float cy, float lado, float tiempo)
    {
        const Texture2D& bomba = TextureManager::get("bomba");
        const float anchoFrame = bomba.width / 4.0f;
        const int frame = static_cast<int>(tiempo * 6.0f) % 3;
        const float rebote = std::fabs(std::sin(tiempo * 5.0f)) * 4.0f;

        DrawTexturePro(
            bomba,
            { frame * anchoFrame, 0.0f, anchoFrame, static_cast<float>(bomba.height) },
            { cx - lado / 2.0f, cy - lado / 2.0f - rebote, lado, lado },
            { 0.0f, 0.0f },
            0.0f,
            WHITE
        );
    }

    // Botón redondeado con sombra, brillo superior y borde. El activo es
    // naranja, algo más grande, late suavemente y lleva una bomba al lado.
    void dibujarBoton(const char* texto, int cy, float ancho, float alto,
                      bool seleccionado, float tiempo)
    {
        const float escala = seleccionado
            ? 1.06f + std::sin(tiempo * 6.0f) * 0.015f
            : 1.0f;
        const float w = ancho * escala;
        const float h = alto * escala;
        const Rectangle caja = {
            ANCHO_VENTANA / 2.0f - w / 2.0f,
            cy - h / 2.0f,
            w,
            h
        };
        constexpr float REDONDEO = 0.45f;
        constexpr int SEGMENTOS = 8;

        // Sombra
        DrawRectangleRounded(
            { caja.x + 4.0f, caja.y + 6.0f, caja.width, caja.height },
            REDONDEO, SEGMENTOS, SOMBRA
        );

        // Cuerpo y brillo en la mitad superior
        DrawRectangleRounded(
            caja, REDONDEO, SEGMENTOS,
            seleccionado ? BOTON_ACTIVO : BOTON_NORMAL
        );
        DrawRectangleRounded(
            { caja.x + 4.0f, caja.y + 3.0f, caja.width - 8.0f, caja.height * 0.45f },
            REDONDEO, SEGMENTOS,
            seleccionado ? BOTON_ACTIVO_BRILLO : BOTON_NORMAL_BRILLO
        );

        // Borde
        DrawRectangleRoundedLinesEx(
            caja, REDONDEO, SEGMENTOS, seleccionado ? 3.0f : 2.0f,
            seleccionado ? BOTON_ACTIVO_BORDE : BOTON_NORMAL_BORDE
        );

        // Texto
        const int tamano = seleccionado ? TAMANO_OPCION + 2 : TAMANO_OPCION;
        const int yTexto = cy - tamano / 2 + 1;
        if (seleccionado) {
            const int x = ANCHO_VENTANA / 2 - MeasureText(texto, tamano) / 2;
            DrawText(texto, x + 2, yTexto + 2, tamano, { 110, 44, 0, 255 });
            DrawText(texto, x, yTexto, tamano, WHITE);

            dibujarBombaIndicador(caja.x - 30.0f, static_cast<float>(cy), 44.0f, tiempo);
            dibujarBombaIndicador(caja.x + caja.width + 30.0f, static_cast<float>(cy), 44.0f,
                                  tiempo + 0.5f);
        } else {
            dibujarCentradoSombra(texto, yTexto, tamano, { 220, 224, 240, 255 });
        }
    }

    // Panel translúcido para agrupar texto sobre el fondo.
    void dibujarPanel(Rectangle caja)
    {
        DrawRectangleRounded(caja, 0.08f, 8, { 8, 10, 22, 200 });
        DrawRectangleRoundedLinesEx(caja, 0.08f, 8, 2.0f, BOTON_NORMAL_BORDE);
    }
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
    dibujarTitulo("1 JUGADOR", 70, TAMANO_SUBTITULO, tiempo);
    dibujarCentradoSombra("Elige el nivel", 150, 22, RAYWHITE);

    const int inicioY = 222;
    const int separacion = 60;

    for (int i = 0; i < NUM_NIVELES; ++i) {
        dibujarBoton(
            TextFormat("Nivel %d: %s", i + 1, getNivel(i + 1).nombre),
            inicioY + i * separacion,
            430.0f,
            46.0f,
            i == nivelSeleccionado,
            tiempo
        );
    }

    dibujarCentradoSombra(
        TextFormat("Empiezas con %d vidas. Mata a todos los enemigos.", VIDAS_INICIALES),
        inicioY + NUM_NIVELES * separacion - 4, 18, { 255, 214, 64, 255 }
    );
    dibujarCentradoSombra("Flechas y ENTER para jugar, RETROCESO para volver",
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
        dibujarTitulo("CREDITOS", 120, TAMANO_SUBTITULO, tiempo);
        dibujarPanel({ ANCHO_VENTANA / 2.0f - 260.0f, 220.0f, 520.0f, 180.0f });
        dibujarCentradoSombra("Bomberman DCA", 245, TAMANO_OPCION + 4, { 255, 214, 64, 255 });
        dibujarCentradoSombra("Desarrollo: Angel, Samuel, Antonio y Abel",
                              310, 18, RAYWHITE);
        dibujarCentradoSombra("Hecho con raylib", 350, 18, LIGHTGRAY);
        dibujarBoton("Volver", 470, 220.0f, 46.0f, true, tiempo);
        dibujarCentradoSombra("Pulsa ESC o ENTER para volver", ALTO_VENTANA - 44, 18, LIGHTGRAY);
        EndDrawing();
        return;
    }

    if (mostrandoNiveles) {
        renderNiveles();
        EndDrawing();
        return;
    }

    dibujarFondo("fondo_menu");
    dibujarTitulo("BOMBERMAN", 90, TAMANO_TITULO, tiempo);
    dibujarCentradoSombra("Selecciona un modo de juego", 178, 22, RAYWHITE);

    const char* opciones[CANTIDAD_OPCIONES] = {
        "1 jugador",
        "2 jugadores",
        "Creditos",
        "Salir"
    };
    const int inicioY = 260;
    const int separacion = 64;

    for (int i = 0; i < CANTIDAD_OPCIONES; ++i) {
        dibujarBoton(
            opciones[i],
            inicioY + i * separacion,
            320.0f,
            50.0f,
            i == opcionSeleccionada,
            tiempo
        );
    }

    dibujarCentradoSombra("Usa las flechas y ENTER", 500, 18, LIGHTGRAY);
    EndDrawing();
}
