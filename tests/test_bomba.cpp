#include <entities/Bomba.hpp>
#include <iostream>

static bool contiene(const std::vector<Celda>& celdas, int col, int fila)
{
    for (const Celda& celda : celdas) {
        if (celda.col == col && celda.fila == fila) return true;
    }
    return false;
}

int main()
{
    Tablero tablero;
    tablero.generar(42);

    Bomba bomba({ 4, 6 });
    Celda posicion = bomba.getPosicion();
    bool posicionCorrecta = posicion.col == 4 && posicion.fila == 6;
    // Con la semilla 42: (1,1) libre, (3,1) bloque, (2,0) borde y (2,2) pilar
    Bomba bombaPrueba({ 2, 1 });
    bool sigueArmadaAntesDelLimite = !bombaPrueba.actualizar(2.99f, tablero)
                                  && bombaPrueba.estaEnCuentaAtras();
    bool detonaAlSuperarTresSegundos = !bombaPrueba.actualizar(0.02f, tablero)
                                    && !bombaPrueba.estaEnCuentaAtras();
    const std::vector<Celda>& celdas = bombaPrueba.getCeldasExplosion();
    bool centroIncluido = contiene(celdas, 2, 1);
    bool muroDetieneExplosion = !contiene(celdas, 2, 0) && !contiene(celdas, 2, 2);
    bool bloqueAlcanzadoYDestruido = contiene(celdas, 1, 1)
                                  && contiene(celdas, 3, 1)
                                  && tablero.getCelda(3, 1) == TipoCelda::Vacio;
    bool desapareceTrasDuracion = !bombaPrueba.actualizar(0.59f, tablero)
                               && bombaPrueba.actualizar(0.02f, tablero);

    if (!posicionCorrecta || !sigueArmadaAntesDelLimite || !detonaAlSuperarTresSegundos
        || !centroIncluido || !muroDetieneExplosion || !bloqueAlcanzadoYDestruido
        || !desapareceTrasDuracion) {
        std::cerr << "[FALLO] Ciclo de vida o propagacion de la bomba incorrectos\n";
        return 1;
    }


    Bomba bombaHumo({ 1, 1 });

    bombaHumo.detonar(tablero);

    if (!bombaHumo.estaEnExplosion()) {
        std::cerr << "[FALLO] La bomba no esta en explosion\n";
        return 1;
    }

    if (bombaHumo.actualizar(0.44f, tablero) ||
        !bombaHumo.estaEnExplosion()) {
        std::cerr << "[FALLO] Las llamas terminan antes de tiempo\n";
        return 1;
    }

    if (bombaHumo.actualizar(0.02f, tablero) ||
        bombaHumo.estaEnExplosion() ||
        bombaHumo.estaEnCuentaAtras()) {
        std::cerr << "[FALLO] Fase de humo incorrecta\n";
        return 1;
    }

    if (!bombaHumo.actualizar(0.15f, tablero)) {
        std::cerr << "[FALLO] El humo no desaparece\n";
        return 1;
    }

    std::cout << "[OK] Fase de humo inofensivo\n";

    std::cout << "[OK] Cuenta atras, propagacion, destruccion y duracion de la explosion\n";
    return 0;
}