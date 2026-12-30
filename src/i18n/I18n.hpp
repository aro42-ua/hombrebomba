#pragma once
// ---------------------------------------------------------------------------
// I18n.hpp — Internacionalización con GNU gettext (incidencia #47)
//
// Los textos del juego se escriben en español en el código y se marcan con
// estas macros para que xgettext los extraiga a po/hombrebomba.pot:
//
//   _("Texto")                 texto traducible
//   P_("1 vida", "%d vidas", n) texto con plural (ngettext)
//   N_("Texto")                solo lo marca para extraerlo, sin traducirlo
//                              aquí (para inicializar arrays y structs: se
//                              traduce después, al dibujarlo, con _())
//
// Encima de un texto, un comentario que empiece por "TRADUCTORES:" llega al
// .pot como nota para quien traduce.
//
// Si el sistema no tiene gettext (HOMBREBOMBA_GETTEXT sin definir, p. ej.
// MinGW sin libintl), las macros devuelven el texto original y el juego se
// ve en español.
// ---------------------------------------------------------------------------
#include <string>

#ifdef HOMBREBOMBA_GETTEXT
    #include <libintl.h>
    #define _(texto) gettext(texto)
    #define P_(singular, plural, n) ngettext(singular, plural, n)
#else
    #define _(texto) (texto)
    #define P_(singular, plural, n) ((n) == 1 ? (singular) : (plural))
#endif

#define N_(texto) (texto)

namespace i18n {

// Dominio de las traducciones: el nombre de los .mo (hombrebomba.mo).
constexpr const char* DOMINIO = "hombrebomba";

// Configura el idioma a partir del del sistema (LANG, LC_ALL, LANGUAGE) y le
// dice a gettext dónde están los .mo. Hay que llamarla al principio de
// main(), antes de mostrar ningún texto.
void inicializar();

// Carpeta de la que se leen las traducciones:
//   1. <carpeta del ejecutable>/../locale  (build/locale con CMake, locale/
//      con make: se puede jugar sin instalar)
//   2. LOCALE_DIR (juego instalado, por defecto /usr/share/locale)
std::string carpetaTraducciones();

}
