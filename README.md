# Hombrebomba

Juego de laberintos y bombas en C++ con [raylib](https://www.raylib.com/), hecho para la asignatura Desarrollo Colaborativo de Aplicaciones del Grado en Ingeniería Informática (Universidad de Alicante).

El proyecto parte de la [plantilla oficial de la asignatura](https://github.com/antoniorv6/DCAGII-Game-Template) ([documentación](https://deepwiki.com/antoniorv6/DCAGII-Game-Template)): una máquina de estados (`StateMachine`) en la que cada pantalla del juego es un estado que hereda de `GameState`.

Ahora mismo estamos en el Hito 1 (Alpha), que se entrega el 28/10/2026.

## Estructura

```
assets/            recursos gráficos y de sonido
src/               código fuente: cabeceras (.hpp) y fuentes (.cpp) juntas
  main.cpp         punto de entrada
  core/            máquina de estados (StateMachine, GameState)
  game/            estados del juego, constantes, niveles y resultados de partida
  entities/        Jugador, Enemigo, Bomba y PowerUp
  ai/              IA de los enemigos (IAEnemigo)
  board/           escenario (Tablero)
  i18n/            idioma del juego (gettext)
tests/             pruebas automáticas (se compilan aparte del juego)
po/                traducciones (gettext): plantilla .pot y un .po por idioma
vendor/include/    cabeceras de raylib (raylib.h, raymath.h, rlgl.h)
vendor/lib/        libraylib.a (no se sube: cada uno la compila, ver abajo)
bin/               ejecutable compilado (no se sube)
build/             objetos intermedios de make (no se sube)
Makefile           compilación del juego y las pruebas
```

## Preparar raylib (solo la primera vez)

Usamos **raylib 6.0**. Las cabeceras ya están en `vendor/include/`; lo único que hay que generar es la librería estática, que depende del sistema operativo. Se hace igual que en la Práctica 0, pero fijando la versión:

```bash
git clone --depth 1 --branch 6.0 https://github.com/raysan5/raylib.git
cd raylib/src
make PLATFORM=PLATFORM_DESKTOP
```

Copia `libraylib.a` a `vendor/lib/` de este repositorio. La carpeta `raylib/` clonada ya no hace falta.

- **Linux (Ubuntu 24.04, como en los laboratorios):** si el enlazado falla, instala las dependencias con `sudo apt install xorg-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev`.
- **Windows:** con [w64devkit](https://github.com/skeeto/w64devkit) o MinGW-w64, el mismo `make` funciona desde su terminal (en MinGW puede llamarse `mingw32-make`).

## Compilar con CMake (Linux y Windows)

El proyecto se configura con CMake (`CMakeLists.txt` en la raíz, en `src/` y en `tests/`). Si raylib no está instalada, CMake la descarga y la compila con el proyecto (`FetchContent`), así que no hace falta preparar `vendor/lib/`. Se compila fuera del código fuente, en `build/`:

```bash
cmake -B build              # Linux
cmake -B build -G "MinGW Makefiles"   # Windows con MinGW
cmake --build build         # compilar (igual en los dos sistemas)
```

El juego y las pruebas quedan en `build/bin/`. Se ejecutan desde la raíz del repositorio, para que el juego encuentre `assets/`:

```bash
./build/bin/hombrebomba          # Windows: .\build\bin\hombrebomba.exe
./build/bin/test_tablero       # y lo mismo con el resto de pruebas
```

- **Linux:** `sudo apt install cmake g++ git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev gettext`.
- **Windows:** `winget install Kitware.CMake` y `winget install BrechtSanders.WinLibs.POSIX.UCRT` (MinGW). Después, abre una terminal nueva.

Al añadir un `.cpp` nuevo hay que incluirlo en `src/CMakeLists.txt` (o en `tests/CMakeLists.txt` si es una prueba).

## Compilar y ejecutar con make

Se compila con el `Makefile` de la raíz (en Windows, `mingw32-make` si `make` no existe). Detecta solo el sistema operativo y todos los `.cpp` de `src/` y sus subcarpetas, así que no hay que tocarlo al añadir ficheros; solo recompila lo que ha cambiado, incluidas las cabeceras.

```bash
make            # compila el juego en bin/hombrebomba (objetivo por defecto, = make all)
make -j4        # igual, en paralelo
make clean      # borra build/ y los ejecutables
./bin/hombrebomba
```

Es un único Makefile para todas las carpetas (estrategia *monolítica*): `make` ve el grafo de dependencias completo, algo que se pierde con un Makefile por carpeta (*make* recursivo), y el proyecto es lo bastante pequeño como para no necesitarlo. Opciones útiles: `make CXXFLAGS="-std=c++17 -O2"` para optimizar y `make CXX="ccache g++"` para cachear la compilación.

El Makefile necesita una shell POSIX (usa `mkdir` y `rm`): en Windows, lánzalo desde Git Bash o w64devkit. Desde PowerShell funciona si antes añades el `sh` de Git al PATH: `$env:PATH = "C:\Program Files\Git\usr\bin;" + $env:PATH`.

Sin Makefile, el comando equivalente (Hito 1) sigue valiendo. Si no existe la carpeta `bin/`, créala antes.

Linux:

```bash
g++ -o bin/hombrebomba src/*.cpp src/*/*.cpp -I src/ -I vendor/include/ -L vendor/lib -lraylib -lGL -lm -lpthread -lrt -lX11
./bin/hombrebomba
```

Windows:

```bash
g++ -o bin/hombrebomba.exe src/*.cpp src/*/*.cpp -I src/ -I vendor/include/ -L vendor/lib -lraylib -lopengl32 -lgdi32 -lwinmm
bin/hombrebomba.exe
```

## Controles

| | Jugador 1 | Jugador 2 |
|---|---|---|
| Moverse | W A S D | flechas |
| Poner bomba | espacio | Enter |

F1 activa el modo depuración (rejilla, semilla, power-ups tapados, celdas peligrosas y lo que decide cada enemigo) y R empieza otra partida con la semilla siguiente.

Al romper un bloque puede aparecer un power-up: B da una bomba más a la vez, F alarga la llama una celda y V sube la velocidad. Los detalles están en `docs/powerups.md`.

En cada partida hay tres enemigos. Los globos (círculos) pasean al azar y el perseguidor (rombo) huye de las bombas y va a por el jugador que tenga cerca. Tocar a un enemigo elimina al jugador, y una llama elimina al enemigo. Cómo funciona su IA está en `docs/ia-enemigos.md`.

## Recursos gráficos

Las texturas y las fuentes se piden al gestor de recursos, `ResourceManager` (`src/graphics/`):

- Hay **una sola instancia** (Singleton): `ResourceManager::instance()`.
- Carga **bajo demanda**: cada fichero se lee del disco la primera vez que se pide y queda en caché, así que nunca se lee dos veces. Una pantalla que no usa un recurso no lo carga.
- El catálogo (id → fichero de `assets/`) está al principio de `ResourceManager.cpp`. Para añadir un recurso basta con una línea allí y pedirlo por su id: `ResourceManager::instance().texture("bomba")` o `.font("principal")`.
- Al arrancar, el juego solo comprueba que existen todos los ficheros del catálogo (sin cargarlos) y avisa si falta alguno.

El texto de las pantallas usa la fuente **Press Start 2P** (`assets/fuentes/`, licencia SIL Open Font License, en `assets/fuentes/OFL.txt`) mediante `ui::dibujarTexto` y `ui::medirTexto` (`EstiloUI`), que admiten tildes, ñ, ¡ y ¿. Los textos de depuración (F1) siguen con la fuente por defecto de raylib.

## Pruebas

Las pruebas automáticas están en `tests/` y se compilan aparte del juego (no abren ventana). Cada `tests/*.cpp` es un ejecutable en `bin/`, y `make test` los compila y ejecuta todos (se detiene en el primero que falla):

```bash
make test
```

A mano, por ejemplo las del escenario en Linux:

```bash
g++ -o bin/test_tablero tests/test_tablero.cpp src/board/Tablero.cpp -I src/ -I vendor/include/ -L vendor/lib -lraylib -lGL -lm -lpthread -lrt -lX11
./bin/test_tablero
```

Cada programa necesita sus propios ficheros de `src/`; el resto del comando es igual:

| Programa | Ficheros de `src/` |
|---|---|
| `tests/test_tablero.cpp` | `board/Tablero.cpp` |
| `tests/test_jugador.cpp` | `entities/Jugador.cpp board/Tablero.cpp` |
| `tests/test_bomba.cpp` | `entities/Bomba.cpp board/Tablero.cpp` |
| `tests/test_resultado_partida.cpp` | `game/ResultadoPartida.cpp` |
| `tests/test_powerups.cpp` | `entities/PowerUp.cpp entities/Jugador.cpp entities/Bomba.cpp board/Tablero.cpp` |
| `tests/test_ia_enemigos.cpp` | `entities/Enemigo.cpp ai/IAEnemigo.cpp board/Tablero.cpp` |
| `tests/test_recursos.cpp` | `graphics/ResourceManager.cpp` |

En Windows se cambian las librerías del final igual que al compilar el juego. Cada programa devuelve 0 si todo pasa.

## Idiomas (gettext)

El juego está traducido a **español** e **inglés** con [GNU gettext](https://www.gnu.org/software/gettext/). Usa el idioma del sistema; para probar otro, se cambia al lanzarlo:

```bash
LANGUAGE=en ./build/bin/hombrebomba    # inglés
LANGUAGE=es ./build/bin/hombrebomba    # español
```

Si el idioma del sistema no es ninguno de los dos, se ve en español. `LANGUAGE` solo funciona si `LANG` es un idioma instalado en el sistema (por ejemplo `en_US.UTF-8`), no `C`.

### Cómo funciona

- Los textos se escriben **en español** en el código y se marcan con macros de `src/i18n/I18n.hpp`: `_("Texto")` para traducir, `P_("%d vida", "%d vidas", n)` para plurales (`ngettext`) y `N_("Texto")` para textos dentro de arrays o structs, que se traducen después con `_()` al dibujarlos (como los nombres de los niveles).
- Un comentario `// TRADUCTORES: ...` justo encima de un texto llega al `.pot` como nota para quien traduce (por ejemplo, qué significan `%d` y `%s`).
- `i18n::inicializar()`, al principio de `main()`, lee el idioma del sistema (`setlocale`) y le indica a gettext dónde están las traducciones (`bindtextdomain`). Los números siguen en formato `C` (`LC_NUMERIC`), para que el español no cambie el punto decimal por coma.
- Las traducciones compiladas (`.mo`) se buscan primero en `../locale` respecto al ejecutable (`build/locale` con CMake, `locale/` con make), así que se puede jugar sin instalar, y si no, en `/usr/share/locale` (juego instalado).
- Sin gettext (por ejemplo, Windows sin libintl), el juego compila igual y se ve en español.

| Fichero | Qué es | ¿Se sube? |
|---|---|---|
| `po/hombrebomba.pot` | Plantilla con todos los textos, generada con `xgettext` | Sí |
| `po/en.po`, `po/es.po` | Traducción de cada idioma: la que editan los traductores (a mano o con Poedit) | Sí |
| `<idioma>/LC_MESSAGES/hombrebomba.mo` | Binario que lee el juego, generado con `msgfmt` | No |

Los `.mo` se compilan solos con el juego (`cmake --build build` o `make`). Hace falta el paquete `gettext` (`sudo apt install gettext`); sin él el juego compila, pero sin traducciones.

### Añadir o cambiar textos

1. Marca el texto nuevo con `_()` en el código.
2. Regenera la plantilla y actualiza los `.po` (`xgettext` + `msgmerge`):
   ```bash
   cmake --build build --target actualizar-traducciones
   ```
   Los textos nuevos aparecen en los `.po` sin traducir, y los que han cambiado, marcados como `#, fuzzy` (gettext no los usa hasta que alguien revise la traducción y quite la marca).
3. Traduce en `po/en.po` los `msgstr` vacíos o `fuzzy`.
4. Compila y prueba con `LANGUAGE=en`.

### Añadir un idioma

```bash
msginit --no-translator -i po/hombrebomba.pot -l fr_FR.UTF-8 -o po/fr.po
```

Después se añade el código (`fr`) a la lista `IDIOMAS` de `po/CMakeLists.txt` (el Makefile coge solo todos los `po/*.po`).

## Instalar y empaquetar (.deb)

El juego se distribuye como paquete `.deb` para Debian/Ubuntu. Cada release publicada en GitHub lo genera automáticamente con la acción [`.github/workflows/release-deb.yml`](.github/workflows/release-deb.yml) y lo adjunta a la release. El tag de la release tiene que ser del tipo `v1.2.3`, porque de ahí sale la versión del paquete.

Para instalar un paquete descargado:

```bash
sudo apt install ./hombrebomba_2.0.0_amd64.deb
hombrebomba            # o desde el menú de aplicaciones: "Hombrebomba"
sudo apt remove hombrebomba
```

Para generarlo a mano (necesita `libraylib.a` en `vendor/lib/`):

```bash
make dist VERSION=2.0.0      # crea hombrebomba_2.0.0_amd64.deb
```

Otras reglas del Makefile:

- `sudo make install` / `sudo make uninstall`: instala o desinstala el juego directamente en `/usr`.
- `make install DESTDIR=/tmp/prueba`: instala en otra carpeta, sin tocar el sistema.

Una vez instalado, el ejecutable está en `/usr/games/hombrebomba` y los recursos en `/usr/share/hombrebomba/assets/`. Si en la carpeta desde la que se lanza el juego hay una carpeta `assets/`, se usa esa en su lugar, así que ejecutarlo desde el repositorio sigue funcionando igual.

## Cómo trabajamos

Seguimos **GitHub Flow**. `main` está protegida, tiene que compilar siempre y solo se cambia mediante pull request. No asignamos revisores: antes de hacer merge, el autor de la PR repasa la lista de comprobaciones de la plantilla de PR. Las PR se integran con *merge commit*.

Cualquier cambio empieza con una incidencia en Issues, y cada incidencia lleva su propia rama y su propia PR. Las ramas se llaman:

| Prefijo | Para qué |
|---|---|
| `feature/<nº>-<descripcion>` | funcionalidad nueva del juego |
| `fix/<nº>-<descripcion>` | corrección de un fallo |
| `docs/<nº>-<descripcion>` | solo documentación |
| `chore/<nº>-<descripcion>` | configuración del proyecto (estructura, dependencias) |

En los commits se cita la incidencia, por ejemplo `Añade generación de pilares (#4)`, y en la descripción de la PR se pone `Closes #<nº>` para que se cierre sola al hacer merge.

```bash
git switch main && git pull
git switch -c feature/4-tablero-base
# ...commits pequeños...
git push -u origin feature/4-tablero-base
# Abrir la PR en GitHub
```

## Equipo

- Ángel Rubio: Paquete 1, escenario y repositorio
- Samuel: Paquete 2, jugador y documento de la entrega
- Antonio: Paquete 3, bombas, explosiones y bugtracking
- Abel: Paquete 4, enemigos, flujo de partida y releases

## Licencia

MIT, heredada de la plantilla de la asignatura (ver `LICENSE`).
