# clouds : formation des nuages et évolution de la végétation
#
#   make             clouds (mode texte), clouds_view (SDL2 et OpenGL ES 3) et les tests
#   make web         clouds_view pour le navigateur (WebAssembly et WebGL 2), dans build/web
#   ./publish        make web, puis la page en ligne : https://clouds-2013.geiger.ink/
#   make graphs      les graphiques gnuplot, en pdf
#
# clouds_view trouve SDL2 et OpenGL ES 3 par pkg-config (paquets libsdl2-dev et libgles-dev) ;
# make web demande em++ d'Emscripten.

CXXFLAGS     ?= -O3 -g
WEB_CXXFLAGS ?= -O3
FLAGS         = -std=c++17 -Wall -W -Werror -MMD -MP $(addprefix -I ,math opengl rsc util physics view control) -isystem third_party
SDL_CFLAGS    = $(shell pkg-config --cflags sdl2 glesv2)
SDL_LIBS      = $(shell pkg-config --libs sdl2 glesv2)
EMXX         ?= em++
SCENES        = simple.xml example.xml cervin.xml
WEB_LINK      = -sUSE_SDL=2 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH=1 \
                -sENVIRONMENT=web $(addprefix --embed-file ,$(SCENES))

# ------------------------------------------------------------------------------
# les objets de chaque programme

SIM   = physics/system physics/potential physics/sky physics/mountsimple physics/ground physics/forest view/progressbar
SCENE = control/parser util/xml physics/mountrange physics/mountraw
GL    = opengl/glscene opengl/glskybox opengl/glmount opengl/glforest opengl/glbillboard opengl/glvolumic \
        opengl/glshader opengl/glbuffer opengl/gltexture math/matrix4 \
        rsc/texground rsc/sky30 rsc/oasisday rsc/vegtex

clouds_OBJ           = view/clouds $(SIM) $(SCENE)
clouds_view_OBJ      = opengl/clouds_view $(SIM) $(SCENE) $(GL)
test_vecteur2D_OBJ   = math/test_vecteur2D math/vecteur2D
test_vec2_OBJ        = math/test_vec2
test_vec3_OBJ        = math/test_vec3
test_matrix4_OBJ     = math/test_matrix4 math/matrix4
test_array3d_OBJ     = util/test_array3d
test_mount_OBJ       = physics/test_mount physics/mountsimple
test_potential_OBJ   = physics/test_potential physics/potential physics/mountsimple view/progressbar
test_wind_OBJ        = physics/test_wind physics/potential physics/mountsimple view/progressbar
test_sky_OBJ         = physics/test_sky physics/sky physics/potential physics/mountsimple view/progressbar
test_xml_OBJ         = util/test_xml util/xml
test_system_OBJ      = physics/test_system $(SIM)
test_system2_OBJ     = physics/test_system2 $(SIM) $(SCENE)
test_mountrange_OBJ  = physics/test_mountrange physics/mountsimple physics/mountrange physics/mountraw
test_parser_OBJ      = control/test_parser $(SIM) $(SCENE)
test_progressbar_OBJ = view/test_progressbar view/progressbar
test_color_OBJ       = opengl/test_color
test_ground_OBJ      = physics/test_ground $(SIM)
test_forest_OBJ      = physics/test_forest physics/ground physics/forest physics/sky physics/potential view/progressbar
test_random_OBJ      = util/test_random

TESTS    = test_vecteur2D test_vec2 test_vec3 test_matrix4 test_array3d test_mount test_potential test_wind \
           test_sky test_xml test_system test_system2 test_mountrange test_parser test_progressbar test_color \
           test_ground test_forest test_random
PROGRAMS = clouds clouds_view $(TESTS)
GRAPHS   = graph_potential.pdf graph_sky.pdf graph_mountrange.pdf graph_wind.pdf

native_objects = $(patsubst %,build/native/%.o,$(1))
wasm_objects   = $(patsubst %,build/wasm/%.o,$(1))

# ------------------------------------------------------------------------------

all: $(PROGRAMS)
PAGE     = $(patsubst web/%,build/web/%,$(wildcard web/*))

web: $(PAGE) build/web/clouds_view.js
graphs: $(GRAPHS)

clean:
	rm -rf build $(PROGRAMS) $(GRAPHS) *.dat

.PHONY: all web graphs clean

.SECONDEXPANSION:
$(filter-out clouds_view,$(PROGRAMS)): $$(call native_objects,$$($$@_OBJ))
	$(CXX) $(LDFLAGS) $^ -o $@

clouds_view: $(call native_objects,$(clouds_view_OBJ))
	$(CXX) $(LDFLAGS) $^ $(SDL_LIBS) -o $@

$(call native_objects,opengl/clouds_view $(GL)): FLAGS += $(SDL_CFLAGS)

build/native/%.o: %.cc
	@mkdir -p $(@D)
	$(CXX) $(FLAGS) $(CXXFLAGS) -c $< -o $@

build/web/clouds_view.js: $(call wasm_objects,$(clouds_view_OBJ)) $(SCENES)
	$(EMXX) $(WEB_CXXFLAGS) $(call wasm_objects,$(clouds_view_OBJ)) $(WEB_LINK) -o $@

build/wasm/%.o: %.cc
	@mkdir -p $(@D)
	$(EMXX) $(FLAGS) -sUSE_SDL=2 $(WEB_CXXFLAGS) -c $< -o $@

build/web/%: web/%
	@mkdir -p $(@D)
	cp $< $@

-include $(wildcard build/*/*/*.d)

# ------------------------------------------------------------------------------
# les graphiques

potential.dat: test_potential
	./test_potential -mount > potential.dat

graph_potential.pdf: gnuplot/graph_potential.gnu potential.dat
	gnuplot gnuplot/graph_potential.gnu

sky.dat: test_sky
	./test_sky > sky.dat

graph_sky.pdf: gnuplot/graph_sky.gnu sky.dat
	gnuplot gnuplot/graph_sky.gnu

mountrange.dat: test_mountrange
	./test_mountrange > mountrange.dat

graph_mountrange.pdf: gnuplot/graph_mountrange.gnu mountrange.dat
	gnuplot gnuplot/graph_mountrange.gnu

wind.dat: test_wind
	./test_wind -mount > wind.dat

graph_wind.pdf: gnuplot/graph_wind.gnu wind.dat
	gnuplot gnuplot/graph_wind.gnu
