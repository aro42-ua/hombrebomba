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

// Textura de fondo (id del TextureManager) estirada a toda la ventana.
void dibujarFondo(const char* id);

// Texto centrado horizontalmente con sombra paralela.
void dibujarTextoSombra(const char* texto, int y, int tamano, Color color);

// Título grande con contorno, sombra y un ligero balanceo.
void dibujarTitulo(const char* texto, int y, int tamano, float tiempo);

// Bomba con la mecha encendida, botando.
void dibujarBombaIndicador(float cx, float cy, float lado, float tiempo);

// Botón redondeado centrado en horizontal. El seleccionado es naranja,
// late y lleva una bomba a cada lado.
void dibujarBoton(const char* texto, int cy, float ancho, float alto,
                  bool seleccionado, float tiempo);

// Panel translúcido para agrupar texto sobre el fondo.
void dibujarPanel(Rectangle caja);

}
