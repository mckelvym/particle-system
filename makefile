CC=g++
CFLAGS=-I/usr/include -L/usr/lib
LDFLAGS=-lglui -lglut -lGLU -lGL -lXmu
BINDIR=~/bin
PROGS=particle_system

all: ${PROGS}
	make install -s
clean:
	rm -f ${PROGS} *.o *~
install:
	cp ${PROGS} ${BINDIR}


PARTICLE_SYSTEM_OBJECTS=main.o object_stack.o object_thread.o particle.o particle_utils.o glut_interface.o glui_tools.o
particle_system : ${PARTICLE_SYSTEM_OBJECTS}
	${CC} -o $@ ${PARTICLE_SYSTEM_OBJECTS} ${CFLAGS} ${LDFLAGS}

