add_executable(test_bomba             test_bomba.cpp)
add_executable(test_ia_enemigos       test_ia_enemigos.cpp)
add_executable(test_jugador           test_jugador.cpp)
add_executable(test_powerups          test_powerups.cpp)
add_executable(test_recursos          test_recursos.cpp)
add_executable(test_resultado_partida test_resultado_partida.cpp)
add_executable(test_tablero           test_tablero.cpp)

target_link_libraries(test_bomba             PRIVATE hombrebomba_core)
target_link_libraries(test_ia_enemigos       PRIVATE hombrebomba_core)
target_link_libraries(test_jugador           PRIVATE hombrebomba_core)
target_link_libraries(test_powerups          PRIVATE hombrebomba_core)
target_link_libraries(test_recursos          PRIVATE hombrebomba_core)
target_link_libraries(test_resultado_partida PRIVATE hombrebomba_core)
target_link_libraries(test_tablero           PRIVATE hombrebomba_core)

set_target_properties(
    test_bomba test_ia_enemigos test_jugador
    test_powerups test_recursos test_resultado_partida test_tablero
    PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin
)
