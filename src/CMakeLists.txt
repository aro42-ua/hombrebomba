add_library(hombrebomba_core STATIC
    ai/IAEnemigo.cpp
    board/Tablero.cpp
    core/GameState.cpp
    core/StateMachine.cpp
    entities/Bomba.cpp
    entities/Enemigo.cpp
    entities/Jugador.cpp
    entities/PowerUp.cpp
    game/GameOverState.cpp
    game/MainGameState.cpp
    game/MenuState.cpp
    game/Niveles.cpp
    game/PantallaUnJugadorState.cpp
    game/ResultadoPartida.cpp
    graphics/EstiloUI.cpp
    graphics/ResourceManager.cpp
    i18n/I18n.cpp
)

target_include_directories(hombrebomba_core PUBLIC ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(hombrebomba_core PUBLIC raylib)

set_target_properties(hombrebomba_core PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# GNU gettext (incidencia #47). En Linux viene con glibc; en Windows hace falta
# libintl. Si no se encuentra, el juego compila igual y se ve en español.
find_package(Intl)
if (Intl_FOUND)
    target_compile_definitions(hombrebomba_core PUBLIC HOMBREBOMBA_GETTEXT)
    target_include_directories(hombrebomba_core PUBLIC ${Intl_INCLUDE_DIRS})
    target_link_libraries(hombrebomba_core PUBLIC ${Intl_LIBRARIES})
else()
    message(WARNING "No se ha encontrado libintl (gettext): el juego no se podrá traducir")
endif()
