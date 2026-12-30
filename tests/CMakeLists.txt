# Pruebas automaticas, registradas en CTest.
#
# Cada tests/<nombre>.cpp es un ejecutable que devuelve 0 si todo pasa y
# distinto de 0 si algo falla; CTest se fija en ese codigo de salida.
#
#   unit:        prueban una clase aislada
#   integration: combinan varios modulos o leen ficheros reales de assets/
#
# Para anadir una prueba nueva, basta con poner su nombre en una de las listas.

set(TESTS_UNIT
    test_bomba
    test_jugador
    test_powerups
    test_resultado_partida
    test_tablero
)

set(TESTS_INTEGRACION
    test_ia_enemigos
    test_recursos
)

foreach(t IN LISTS TESTS_UNIT TESTS_INTEGRACION)
    add_executable(${t} ${t}.cpp)
    target_link_libraries(${t} PRIVATE hombrebomba_core)
    set_target_properties(${t} PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin
    )

    add_test(NAME ${t} COMMAND ${t})
    set_tests_properties(${t} PROPERTIES
        # Desde la raiz del repositorio, para que encuentren assets/
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        # Mata la prueba si se cuelga, para no bloquear el CI
        TIMEOUT 30
    )
endforeach()

set_tests_properties(${TESTS_UNIT}        PROPERTIES LABELS "unit")
set_tests_properties(${TESTS_INTEGRACION} PROPERTIES LABELS "integration")
