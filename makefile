CXX      ?= g++
CXXFLAGS ?= -O2 -Wall
GMTL_DIR ?= third_party/gmtl
CPPFLAGS += -I$(GMTL_DIR)

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    # Apple's GLUT and OpenGL frameworks; GLUI from Homebrew (brew install glui).
    GLUI_PREFIX ?= $(shell brew --prefix glui 2>/dev/null)
    CPPFLAGS += -I$(GLUI_PREFIX)/include -DGL_SILENCE_DEPRECATION
    LDLIBS   += -L$(GLUI_PREFIX)/lib -lglui -framework GLUT -framework OpenGL
else
    LDLIBS   += -lglui -lglut -lGLU -lGL
endif
LDLIBS += -lpthread

PROGS = particle_system
OBJECTS = main.o bezier_path.o object_stack.o object_thread.o particle.o particle_utils.o glut_interface.o glui_tools.o

all: $(PROGS)

$(PROGS): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJECTS) $(LDFLAGS) $(LDLIBS)

%.o: %.cpp $(wildcard *.h)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(PROGS) *.o *~

.PHONY: all clean
