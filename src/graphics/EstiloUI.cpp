#include <graphics/EstiloUI.hpp>
#include <graphics/ResourceManager.hpp>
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

// Tamaño real de la fuente del juego para un `tamano` pensado para la
// fuente por defecto de raylib (la que usa DrawText). Press Start 2P es más
// ancha, así que se reduce al 60 % y se ajusta a múltiplos de 4 px, que es
// lo que mantiene nítidos los píxeles de la fuente.
float tamanoFuente(int tamano)
{
    const int ajustado = static_cast<int>(std::lround(tamano * 0.6f / 4.0f)) * 4;
    return static_cast<float>(ajustado < 8 ? 8 : ajustado);
}

int medirTexto(const char* texto, int tamano)
{
    const Font& fuente = ResourceManager::instance().font("principal");
    return static_cast<int>(MeasureTextEx(fuente, texto, tamanoFuente(tamano), 0.0f).x);
}

void dibujarTexto(const char* texto, int x, int y, int tamano, Color color)
{
    const Font& fuente = ResourceManager::instance().font("principal");
    const float tam = tamanoFuente(tamano);
    // Se centra en vertical dentro del alto que ocupaba el texto original.
    const float yCentrada = y + (tamano - tam) / 2.0f;
    DrawTextEx(fuente, texto, { static_cast<float>(x), yCentrada }, tam, 0.0f, color);
}

// Texto centrado con sombra paralela, para que se lea sobre el fondo.
void dibujarTextoSombra(const char* texto, int y, int tamano, Color color)
{
    const int desplazamiento = tamano >= 30 ? 3 : 2;
    const int x = ANCHO_VENTANA / 2 - medirTexto(texto, tamano) / 2;
    dibujarTexto(texto, x + desplazamiento, y + desplazamiento, tamano, SOMBRA);
    dibujarTexto(texto, x, y, tamano, color);
}

// Título grande con contorno oscuro, sombra y un ligero balanceo.
void dibujarTitulo(const char* texto, int y, int tamano, float tiempo,
                   const PaletaTitulo& paleta)
{
    const int ancho = medirTexto(texto, tamano);
    const int x = ANCHO_VENTANA / 2 - ancho / 2;
    const int yAnimada = y + static_cast<int>(std::sin(tiempo * 2.0f) * 4.0f);

    dibujarTexto(texto, x + 6, yAnimada + 7, tamano, { 0, 0, 0, 160 });
    for (int dx = -4; dx <= 4; dx += 2) {
        for (int dy = -4; dy <= 4; dy += 2) {
            dibujarTexto(texto, x + dx, yAnimada + dy, tamano, paleta.contorno);
        }
    }
    dibujarTexto(texto, x, yAnimada + 3, tamano, paleta.relieve);
    dibujarTexto(texto, x, yAnimada, tamano, paleta.relleno);
}

void dibujarFondo(const char* id)
{
    const Texture2D& fondo = ResourceManager::instance().texture(id);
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
    const Texture2D& bomba = ResourceManager::instance().texture("bomba");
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
        const int x = ANCHO_VENTANA / 2 - medirTexto(texto, tamano) / 2;
        dibujarTexto(texto, x + 2, yTexto + 2, tamano, { 110, 44, 0, 255 });
        dibujarTexto(texto, x, yTexto, tamano, WHITE);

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
    const Texture2D& textura = ResourceManager::instance().texture(id);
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
        { cx - lado / 2.0f, pieY - lado * (1.0f - MARGEN_PIES_JUGADOR) - salto, lado, lado },
        { 0.0f, 0.0f },
        0.0f,
        WHITE
    );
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

}
