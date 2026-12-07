// Pruebas del gestor de recursos (ResourceManager).
// No abren ventana: sin contexto gráfico no se puede cargar una textura,
// así que se prueba lo que no la necesita (instancia única, catálogo y
// ficheros en disco). La carga bajo demanda se ve en el juego con el log
// de raylib: cada fichero aparece la primera vez que se usa, no al arrancar.
// Se ejecuta desde la raíz del repositorio, para que encuentre assets/.
#include <graphics/ResourceManager.hpp>
#include <iostream>
#include <stdexcept>
#include <string>

static int fallos = 0;
static int pruebas = 0;

static void comprobar(bool condicion, const std::string& nombre)
{
    pruebas++;

    if (condicion) {
        std::cout << "[OK]    " << nombre << "\n";
    }
    else {
        std::cout << "[FALLO] " << nombre << "\n";
        fallos++;
    }
}

static void pruebaInstanciaUnica()
{
    ResourceManager& a = ResourceManager::instance();
    ResourceManager& b = ResourceManager::instance();
    comprobar(&a == &b, "instance() devuelve siempre el mismo gestor");
}

static void pruebaNadaCargadoAlEmpezar()
{
    comprobar(ResourceManager::instance().loadedCount() == 0,
              "Al empezar no hay ningun recurso cargado (carga bajo demanda)");
}

static void pruebaCatalogoEnDisco()
{
    const auto faltan = ResourceManager::instance().missingFiles();
    for (const std::string& ruta : faltan) {
        std::cout << "        falta: " << ruta << "\n";
    }
    comprobar(faltan.empty(), "Todos los ficheros del catalogo existen en assets/");
}

static void pruebaIdDesconocido()
{
    bool lanzaTextura = false;
    bool lanzaFuente = false;
    try {
        ResourceManager::instance().texture("no_existe");
    } catch (const std::runtime_error&) {
        lanzaTextura = true;
    }
    try {
        ResourceManager::instance().font("no_existe");
    } catch (const std::runtime_error&) {
        lanzaFuente = true;
    }
    comprobar(lanzaTextura, "Pedir una textura que no esta en el catalogo lanza un error");
    comprobar(lanzaFuente, "Pedir una fuente que no esta en el catalogo lanza un error");
    comprobar(ResourceManager::instance().loadedCount() == 0,
              "Un id desconocido no deja nada cargado");
}

int main()
{
    pruebaInstanciaUnica();
    pruebaNadaCargadoAlEmpezar();
    pruebaCatalogoEnDisco();
    pruebaIdDesconocido();

    std::cout << "\n" << (pruebas - fallos) << "/" << pruebas << " pruebas OK\n";
    return fallos == 0 ? 0 : 1;
}
