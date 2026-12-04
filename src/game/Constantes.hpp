#pragma once
// ---------------------------------------------------------------------------
// Constantes.hpp — Paquete 1 (Escenario)
//
// Todos los números "mágicos" del juego viven aquí. Si cambias el tamaño del
// tablero o de las celdas, el resto del código se adapta solo porque nadie
// escribe 15, 13 o 48 a mano en ningún otro fichero.
//
// Si otro paquete necesita una constante nueva, que la añada aquí en su propia
// rama y PR.
// ---------------------------------------------------------------------------

// --- Tablero (medido en celdas, contando el borde de muros) ----------------
constexpr int COLUMNAS = 15;      // 13 jugables + 2 de borde
constexpr int FILAS    = 13;      // 11 jugables + 2 de borde

// --- Tamaños en píxeles ----------------------------------------------------
constexpr int TAM_CELDA = 48;     // lado de cada celda
constexpr int ALTO_HUD  = 48;     // franja superior reservada al marcador (Paquete 4)

// La ventana se DERIVA del tablero: nunca se escribe a mano.
constexpr int ANCHO_VENTANA = COLUMNAS * TAM_CELDA;
constexpr int ALTO_VENTANA  = FILAS * TAM_CELDA + ALTO_HUD;

// --- Generación ------------------------------------------------------------
constexpr int PROB_BLOQUE = 60;   // % de probabilidad de bloque en una celda libre

// --- Provisional -----------------------------------------------------------
// Tamaño de la caja de colisión del jugador. Lo decide el Paquete 2; aquí solo
// se usa en el banco de pruebas de MainGameState. Debe ser MENOR que TAM_CELDA.
constexpr int TAM_JUGADOR = 36;

// --- Bomba -----------------------------------------------------------------
static constexpr float DURACION_BOMBA = 3.0f;  // tiempo que tarda en explotar
static constexpr float DURACION_EXPLOSION = 0.6f; // tiempo que dura la animación de la explosión
static constexpr float DURACION_LLAMA =
    DURACION_EXPLOSION * 3.0f / 4.0f;
static constexpr int ALCANCE_EXPLOSION = 1; // número de celdas que alcanza la explosión en cada dirección
static const int DIRECCIONES[4][2] = { // direcciones de propagación de la explosión
    { 0, -1 },
    { 0, 1 },
    { -1, 0 },
    { 1, 0 },
};

// --- Power-ups -------------------------------------------------------------
// Al generar el tablero se esconden NUM_POWERUPS bajo bloques; aparecen
// cuando una explosión rompe el bloque.
constexpr int   NUM_POWERUPS          = 9;
constexpr int   MAX_BOMBAS            = 5;       // tope de bombas a la vez
constexpr int   MAX_ALCANCE           = 5;       // tope de alcance de la llama
constexpr float VELOCIDAD_JUGADOR     = 120.0f;  // velocidad inicial (px/s)
constexpr float INCREMENTO_VELOCIDAD  = 20.0f;   // lo que suma cada patín
constexpr float MAX_VELOCIDAD_JUGADOR = 200.0f;

// --- Enemigos --------------------------------------------------------------
constexpr int   TAM_ENEMIGO            = 34;     // lado de su caja (px)
constexpr float MARGEN_CONTACTO        = 4.0f;   // cuánto se encoge la caja al tocar al jugador
constexpr float VELOCIDAD_GLOBO        = 60.0f;  // px/s; el jugador va a 120
constexpr float VELOCIDAD_PERSEGUIDOR  = 80.0f;
constexpr int   RADIO_PERSECUCION      = 8;      // pasos de camino a los que "ve" a un jugador
constexpr int   RADIO_HUIDA            = 10;     // pasos que busca como mucho para ponerse a salvo
constexpr int   PROB_SEGUIR_RECTO      = 70;     // % de seguir en línea recta al deambular
constexpr int   DISTANCIA_APARICION    = 8;      // distancia mínima (Manhattan) a los jugadores

// --- Modo un jugador -------------------------------------------------------
constexpr int   VIDAS_INICIALES        = 3;      // al perderlas todas, Game Over