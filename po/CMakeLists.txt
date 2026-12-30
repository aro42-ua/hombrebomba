# Traducciones con GNU gettext (incidencia #47)
#
#   hombrebomba.pot   plantilla con todos los textos del juego (xgettext)
#   <idioma>.po       traducción de cada idioma, la que editan los traductores
#   <idioma>.mo       binario que lee el juego (msgfmt); no se sube al repo
#
# Los .mo se compilan con el juego en build/locale/<idioma>/LC_MESSAGES/,
# que es donde los busca al ejecutarse desde build/bin (ver src/i18n/I18n.cpp).
#
# Tras añadir o cambiar textos en el código:
#   cmake --build build --target actualizar-traducciones
# regenera la plantilla y la mezcla con cada .po (msgmerge): los textos nuevos
# quedan sin traducir y los que cambian, marcados como fuzzy.

set(IDIOMAS en es)
set(DOMINIO hombrebomba)
set(PLANTILLA ${CMAKE_CURRENT_SOURCE_DIR}/${DOMINIO}.pot)

find_program(MSGFMT_EXECUTABLE msgfmt)
find_program(XGETTEXT_EXECUTABLE xgettext)
find_program(MSGMERGE_EXECUTABLE msgmerge)

# --- Compilar los .po a .mo -------------------------------------------------
if (MSGFMT_EXECUTABLE)
    set(FICHEROS_MO "")
    foreach(idioma IN LISTS IDIOMAS)
        set(po ${CMAKE_CURRENT_SOURCE_DIR}/${idioma}.po)
        set(carpeta ${PROJECT_BINARY_DIR}/locale/${idioma}/LC_MESSAGES)
        set(mo ${carpeta}/${DOMINIO}.mo)
        add_custom_command(
            OUTPUT ${mo}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${carpeta}
            # --check: falla si una traducción rompe los %d / %s del original
            COMMAND ${MSGFMT_EXECUTABLE} --check -o ${mo} ${po}
            DEPENDS ${po}
            COMMENT "Compilando la traducción ${idioma}.po"
        )
        list(APPEND FICHEROS_MO ${mo})
    endforeach()
    add_custom_target(traducciones ALL DEPENDS ${FICHEROS_MO})
else()
    message(WARNING "No se ha encontrado msgfmt (paquete gettext): el juego se compilará sin traducciones")
endif()

# --- Regenerar la plantilla y actualizar los .po ----------------------------
if (XGETTEXT_EXECUTABLE AND MSGMERGE_EXECUTABLE)
    file(GLOB_RECURSE FUENTES RELATIVE ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/src/*.cpp
        ${PROJECT_SOURCE_DIR}/src/*.hpp
    )
    list(SORT FUENTES)

    set(COMANDOS_MERGE "")
    foreach(idioma IN LISTS IDIOMAS)
        list(APPEND COMANDOS_MERGE
            COMMAND ${MSGMERGE_EXECUTABLE} --update --backup=none --no-wrap
                    ${CMAKE_CURRENT_SOURCE_DIR}/${idioma}.po ${PLANTILLA})
    endforeach()

    add_custom_target(actualizar-traducciones
        COMMAND ${XGETTEXT_EXECUTABLE}
                --language=C++ --from-code=UTF-8 --no-wrap
                --keyword=_ --keyword=N_ --keyword=P_:1,2
                --add-comments=TRADUCTORES:
                --package-name=${DOMINIO}
                --package-version=${PROJECT_VERSION}
                --output=${PLANTILLA}
                ${FUENTES}
        ${COMANDOS_MERGE}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Regenerando po/${DOMINIO}.pot y actualizando los .po"
        VERBATIM
    )
endif()
