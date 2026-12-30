#include <i18n/I18n.hpp>
#include <clocale>

extern "C" {
    #include <raylib.h>
}

// Carpeta donde se instalan las traducciones. El Makefile la define con
// -DLOCALE_DIR; este valor es el de una instalación estándar en /usr.
#ifndef LOCALE_DIR
#define LOCALE_DIR "/usr/share/locale"
#endif

namespace i18n {

std::string carpetaTraducciones()
{
    const std::string junto = std::string(GetApplicationDirectory()) + "../locale";
    if (DirectoryExists(junto.c_str())) {
        return junto;
    }
    return LOCALE_DIR;
}

void inicializar()
{
    // Todas las categorías siguen el idioma del sistema...
    std::setlocale(LC_ALL, "");
    // ...salvo los números: con un locale español, printf y strtof usarían
    // la coma decimal, y raylib lee y escribe números en formato "C".
    std::setlocale(LC_NUMERIC, "C");

#ifdef HOMBREBOMBA_GETTEXT
    bindtextdomain(DOMINIO, carpetaTraducciones().c_str());
    // Los textos se dibujan con la fuente del juego, que espera UTF-8.
    bind_textdomain_codeset(DOMINIO, "UTF-8");
    textdomain(DOMINIO);
#endif
}

}
