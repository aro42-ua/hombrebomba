#include <graphics/EstiloUI.hpp>
#include <graphics/TextureManager.hpp>
#include <game/Constantes.hpp>
#include <cmath>

namespace ui {

namespace {
constexpr int TAMANO_OPCION = 26;

// Paleta de los botones.
constexpr Color BOTON_NORMAL        = { 28, 32, 56, 225 };
constexpr Color BOTON_NORMAL_BRILLO = { 44, 50, 84, 225 };
constexpr Color BOTON_ACTIVO        = { 226, 120, 24, 255 };
constexpr Color BOTON_ACTIVO_BRILLO = { 252, 176, 52, 255 };
constexpr Color BOTON_ACTIVO_BORDE  = { 255, 236, 140, 255 };
}

// Texto centrado con sombra paralela, para que se lea sobre el fondo.
void dibujarTextoSombra(const char* texto, int y, int tamano, Color color)
{
    const int desplazamiento = tamano >= 30 ? 3 : 2;
    const int x = ANCHO_VENTANA / 2 - MeasureText(texto, tamano) / 2;
    DrawText(texto, x + desplazamiento, y + desplazamiento, tamano, SOMBRA);
    DrawText(texto, x, y, tamano, color);
}

// Título grande con contorno oscuro, sombra y un ligero balanceo.
void dibujarTitulo(const char* texto, int y, int tamano, float tiempo,
                   const PaletaTitulo& paleta)
{
    const int ancho = MeasureText(texto, tamano);
    const int x = ANCHO_VENTANA / 2 - ancho / 2;
    const int yAnimada = y + static_cast<int>(std::sin(tiempo * 2.0f) * 4.0f);

    DrawText(texto, x + 6, yAnimada + 7, tamano, { 0, 0, 0, 160 });
    for (int dx = -4; dx <= 4; dx += 2) {
        for (int dy = -4; dy <= 4; dy += 2) {
            DrawText(texto, x + dx, yAnimada + dy, tamano, paleta.contorno);
        }
    }
    DrawText(texto, x, yAnimada + 3, tamano, paleta.relieve);
    DrawText(texto, x, yAnimada, tamano, paleta.relleno);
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
        seleccionado ? BOTON_ACTIVO_BORDE : BORDE_NORMAL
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
        dibujarTextoSombra(texto, yTexto, tamano, { 220, 224, 240, 255 });
    }
}

// Panel translúcido para agrupar texto sobre el fondo.
void dibujarPanel(Rectangle caja)
{
    DrawRectangleRounded(caja, 0.08f, 8, { 8, 10, 22, 200 });
    DrawRectangleRoundedLinesEx(caja, 0.08f, 8, 2.0f, BORDE_NORMAL);
}

}
