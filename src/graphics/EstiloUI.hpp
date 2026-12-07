#pragma once
// ---------------------------------------------------------------------------
// EstiloUI.hpp — Elementos visuales compartidos por las pantallas de menú
//
// Fondos, títulos, botones y paneles con el mismo estilo en todo el juego.
// El parámetro `tiempo` (segundos acumulados) mueve las animaciones.
// ---------------------------------------------------------------------------

extern "C" {
    #include <raylib.h>
}

namespace ui {

constexpr Color AMARILLO        = { 255, 214, 64, 255 };
constexpr Color BORDE_NORMAL    = { 98, 108, 156, 255 };
constexpr Color SOMBRA          = { 0, 0, 0, 140 };

// Los frames de los jugadores tienen abajo un margen transparente del 12 %
// de su alto: se resta para que los pies apoyen justo en pieY.
constexpr float MARGEN_PIES_JUGADOR = 0.12f;

// Colores de un título: relleno, relieve inferior y contorno.
struct PaletaTitulo {
    Color relleno;
    Color relieve;
    Color contorno;
};

constexpr PaletaTitulo TITULO_ORO  = { { 255, 214, 64, 255 }, { 230, 90, 20, 255 }, { 60, 20, 8, 255 } };
constexpr PaletaTitulo TITULO_ROJO = { { 255, 92, 72, 255 }, { 150, 16, 24, 255 }, { 36, 4, 8, 255 } };

// --- Texto con la fuente del juego (Press Start 2P) ------------------------
// `tamano` usa la misma escala que DrawText/MeasureText de raylib, para poder
// sustituirlas sin rehacer las posiciones de cada pantalla.

// Ancho en píxeles de `texto` dibujado con dibujarTexto.
int medirTexto(const char* texto, int tamano);

// Dibuja `texto` con la esquina superior izquierda en (x, y).
void dibujarTexto(const char* texto, int x, int y, int tamano, Color color);

// Textura de fondo (id del ResourceManager) estirada a toda la ventana.
void dibujarFondo(const char* id);

// Texto centrado horizontalmente con sombra paralela.
void dibujarTextoSombra(const char* texto, int y, int tamano, Color color);

// Título grande con contorno, sombra y un ligero balanceo.
void dibujarTitulo(const char* texto, int y, int tamano, float tiempo,
                   const PaletaTitulo& paleta = TITULO_ORO);

// Bomba con la mecha encendida, botando.
void dibujarBombaIndicador(float cx, float cy, float lado, float tiempo);

// Botón redondeado centrado en horizontal. El seleccionado es naranja,
// late y lleva una bomba a cada lado.
void dibujarBoton(const char* texto, int cy, float ancho, float alto,
                  bool seleccionado, float tiempo);

// Panel translúcido para agrupar texto sobre el fondo.
void dibujarPanel(Rectangle caja);

// --- Efectos de celebración (animados solo con el tiempo, sin estado) -----

// Confeti de colores cayendo por toda la pantalla.
void dibujarConfeti(float tiempo);

// Cohetes que estallan en puntos distintos de la mitad superior.
void dibujarFuegosArtificiales(float tiempo);

// Jugador (id de textura) de frente, saltando sobre su sombra.
void dibujarJugadorSaltando(const char* id, float cx, float pieY, float lado, float tiempo);

// Tiñe toda la pantalla y oscurece las franjas de arriba y abajo.
void dibujarTinte(Color color, unsigned char oscuridadBordes);

}
