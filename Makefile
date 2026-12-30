# Makefile de Hombrebomba (incidencia #20)
#
# Estrategia multidirectorio: MONOLITICA. Un unico Makefile en la raiz que
# descubre los .cpp de todas las carpetas y conoce el grafo de dependencias
# completo. Se descarta la recursiva (un Makefile por carpeta) porque cada make
# solo veria su parte del grafo ("Recursive Make Considered Harmful") y aqui el
# proyecto es pequeno: src/ y tests/ comparten includes y librerias.
#
# Uso:
#   make              compila el juego en bin/hombrebomba (= make all)
#   make test         compila y ejecuta las pruebas de tests/
#   make clean        borra build/, los ejecutables y los .deb generados
#   make install      instala el juego en $(DESTDIR)$(PREFIX) (por defecto /usr)
#   make uninstall    desinstala lo que pone make install
#   make dist         genera el paquete hombrebomba_<VERSION>_<ARCH>.deb
#   make dist VERSION=2.0.0   fija la version del paquete (la usa la accion)
#   make traducciones compila po/*.po en locale/<idioma>/LC_MESSAGES/*.mo
#   make -j4          compila en paralelo
#   make CXX="ccache g++"      usa cache de compilacion
#   make CXXFLAGS="-std=c++17 -O2"   compila optimizado
#
# Requiere una shell POSIX (Linux, Git Bash, w64devkit): usa mkdir y rm.

# --- Proyecto: lo unico que hay que tocar al anadir carpetas ---------------
NAME     := hombrebomba
# Carpetas con codigo del juego (puede haber varias)
SRC_DIRS := src
# Fichero con main(): se excluye al enlazar las pruebas, que tienen el suyo
MAIN     := src/main.cpp
# Carpeta de pruebas: cada .cpp es un ejecutable independiente
TEST_DIR := tests
INC_DIRS := src vendor/include
LIB_DIRS := vendor/lib
BUILD    := build
BIN_DIR  := bin

# --- Instalacion y empaquetado (.deb) --------------------------------------
PKG        := hombrebomba
VERSION    ?= 1.0.0
MAINTAINER ?= Equipo Hombrebomba <hombrebomba@example.com>
# Rutas estandar (GNU): DESTDIR permite instalar en una carpeta de pruebas
# o en la raiz del paquete sin tocar el sistema
PREFIX     ?= /usr
DESTDIR    ?=
BINDIR     := $(PREFIX)/games
DATADIR    := $(PREFIX)/share/$(PKG)
LOCALEDIR  := $(PREFIX)/share/locale
ARCH       := $(shell dpkg --print-architecture 2>/dev/null || echo amd64)
DEB_ROOT   := $(BUILD)/deb/$(PKG)_$(VERSION)_$(ARCH)
DEB        := $(PKG)_$(VERSION)_$(ARCH).deb

# --- Herramientas y opciones (nombres estandar, se pueden sobrescribir) -----
CXX      := g++
CXXFLAGS := -std=c++17 -Wall
CPPFLAGS := $(addprefix -I,$(INC_DIRS))
# Donde busca el juego los recursos cuando no hay assets/ en el directorio
# actual (juego instalado). Ver src/graphics/ResourceManager.cpp
CPPFLAGS += -DASSETS_DIR='"$(DATADIR)/assets"'
# Lo mismo con las traducciones. Ver src/i18n/I18n.cpp
CPPFLAGS += -DLOCALE_DIR='"$(LOCALEDIR)"'
LDFLAGS  := $(addprefix -L,$(LIB_DIRS))
# Genera build/**.d con las cabeceras de cada .cpp: si cambia un .hpp se
# recompilan solo los que lo incluyen
DEPFLAGS := -MMD -MP

ifeq ($(OS),Windows_NT)
  EXE    := .exe
  LDLIBS := -lraylib -lopengl32 -lgdi32 -lwinmm
else
  EXE    :=
  LDLIBS := -lraylib -lGL -lm -lpthread -lrt -lX11
  # gettext viene con glibc: no hace falta enlazar nada mas
  CPPFLAGS += -DHOMBREBOMBA_GETTEXT
endif

# --- Descubrimiento de ficheros (sin find: en Windows chocaria con find.exe) -
# rwildcard <carpetas> <patron>: wildcard recursivo
rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

SRCS      := $(call rwildcard,$(SRC_DIRS),*.cpp)
TEST_SRCS := $(call rwildcard,$(TEST_DIR),*.cpp)
OBJS      := $(SRCS:%.cpp=$(BUILD)/%.o)
TEST_OBJS := $(TEST_SRCS:%.cpp=$(BUILD)/%.o)
LIB_OBJS  := $(filter-out $(BUILD)/$(MAIN:.cpp=.o),$(OBJS))
DEPS      := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)
TARGET    := $(BIN_DIR)/$(NAME)$(EXE)
TESTS     := $(TEST_SRCS:$(TEST_DIR)/%.cpp=$(BIN_DIR)/%$(EXE))

# Traducciones: po/<idioma>.po -> locale/<idioma>/LC_MESSAGES/hombrebomba.mo
# (el juego las busca en ../locale respecto a bin/). Solo si hay msgfmt.
MSGFMT    := $(shell command -v msgfmt 2>/dev/null)
PO_FILES  := $(wildcard po/*.po)
MO_FILES  := $(PO_FILES:po/%.po=locale/%/LC_MESSAGES/$(NAME).mo)

.PHONY: all test clean install uninstall dist traducciones

ifneq ($(MSGFMT),)
all: $(TARGET) traducciones
else
all: $(TARGET)
endif

traducciones: $(MO_FILES)

locale/%/LC_MESSAGES/$(NAME).mo: po/%.po
	@mkdir -p $(@D)
	msgfmt --check -o $@ $<

$(TARGET): $(OBJS)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# Cada prueba = su .cpp + todo el codigo del juego salvo main()
$(TESTS): $(BIN_DIR)/%$(EXE): $(BUILD)/$(TEST_DIR)/%.o $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# Los objetos van a build/<ruta del fuente>.o. No se usa dependencia de orden
# para el directorio porque cada objeto puede ir a una carpeta distinta.
$(BUILD)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

test: $(TESTS)
	@for t in $(TESTS); do echo "== $$t"; ./$$t || exit 1; done

clean:
	rm -rf $(BUILD) locale
	rm -f $(TARGET) $(TESTS)
	rm -f $(PKG)_*.deb

# Instala el ejecutable, los recursos, la entrada del menu y la licencia.
# Solo Linux. Al sistema: sudo make install. En otra carpeta:
# make install DESTDIR=/tmp/prueba
install: $(TARGET) traducciones
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/$(PKG)
	cd assets && find . -type f \( -name '*.png' -o -name '*.ttf' -o -name '*.txt' \) \
		-exec install -Dm644 {} $(DESTDIR)$(DATADIR)/assets/{} \;
	install -Dm644 packaging/$(PKG).desktop \
		$(DESTDIR)$(PREFIX)/share/applications/$(PKG).desktop
	install -Dm644 packaging/$(PKG).png \
		$(DESTDIR)$(PREFIX)/share/pixmaps/$(PKG).png
	install -Dm644 LICENSE $(DESTDIR)$(PREFIX)/share/doc/$(PKG)/copyright
	for mo in $(MO_FILES); do \
		install -Dm644 $$mo $(DESTDIR)$(PREFIX)/share/$$mo; \
	done

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(PKG)
	rm -rf $(DESTDIR)$(DATADIR)
	rm -f $(DESTDIR)$(PREFIX)/share/applications/$(PKG).desktop
	rm -f $(DESTDIR)$(PREFIX)/share/pixmaps/$(PKG).png
	rm -rf $(DESTDIR)$(PREFIX)/share/doc/$(PKG)
	rm -f $(DESTDIR)$(LOCALEDIR)/*/LC_MESSAGES/$(NAME).mo

# Paquete .deb: instala en una carpeta que hace de raiz del sistema, anade
# DEBIAN/control (rellenando packaging/control.in) y DEBIAN/md5sums, y la
# empaqueta con dpkg-deb. El paquete siempre se instala en /usr.
dist:
	rm -rf $(DEB_ROOT)
	$(MAKE) install PREFIX=/usr DESTDIR=$(abspath $(DEB_ROOT))
	strip $(DEB_ROOT)/usr/games/$(PKG)
	mkdir -p $(DEB_ROOT)/DEBIAN
	sed -e 's/@PKG@/$(PKG)/' -e 's/@VERSION@/$(VERSION)/' \
		-e 's/@ARCH@/$(ARCH)/' -e 's/@MAINTAINER@/$(MAINTAINER)/' \
		-e "s/@SIZE@/$$(du -sk $(DEB_ROOT)/usr | cut -f1)/" \
		packaging/control.in > $(DEB_ROOT)/DEBIAN/control
	cd $(DEB_ROOT) && find usr -type f -exec md5sum {} + > DEBIAN/md5sums
	dpkg-deb --build --root-owner-group $(DEB_ROOT) $(DEB)
	@echo "Paquete generado: $(DEB)"

-include $(DEPS)
