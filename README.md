# Particle System

## About

Particle system in C++ with OpenGL, GLUT and GLUI: a class-based rewrite of an assignment from Computer Graphics (CMPS 415).

## Context

The rewrite starts from [Assignment #5](https://github.com/mckelvym/computer-graphics-cmps415/tree/main/assignment5) of Computer Graphics (CMPS 415), a particle system in one file. [sample.cpp](sample.cpp) and [makefile_old](makefile_old) are copies of that assignment's `assignment5.cpp` and `makefile`. The rewrite divides the program into classes, adds a GLUI control panel, and adds threads that move the objects in the scene. The rewrite is not complete. [todo.txt](todo.txt) has notes on the work that remains.

| Files | Contents |
|---|---|
| [main.cpp](main.cpp) | Command-line options and setup |
| [particle_utils.h](particle_utils.h), [particle_utils.cpp](particle_utils.cpp) | The simulation, the drawing, and the keyboard commands |
| [particle.h](particle.h), [particle.cpp](particle.cpp) | One particle: position, velocity, lifetime, and mass |
| [object_stack.h](object_stack.h), [object_stack.cpp](object_stack.cpp), [object_node.h](object_node.h) | A linked list of spheres, each with a mass |
| [object_thread.h](object_thread.h), [object_thread.cpp](object_thread.cpp) | Threads that move the objects |
| [glut_interface.h](glut_interface.h), [glut_interface.cpp](glut_interface.cpp) | The GLUT window and callbacks |
| [glui_tools.h](glui_tools.h), [glui_tools.cpp](glui_tools.cpp) | The GLUI control panel |
| [makefile](makefile) | Linux build |
| [sample.cpp](sample.cpp), [makefile_old](makefile_old) | The CMPS 415 assignment that the rewrite starts from |

## Simulation

The scene has three kinds of objects. Each kind is in its own list of spheres:

- **Emitters:** the particles start at the emitters, one emitter after the other. If there is no emitter, the program adds one at the origin.
- **Attractors:** each attractor adds two forces to a particle, a pull `m_a * m_p * d / r²` and a drag `k (v_wind − v)`:
  - `m_a` is the mass of the attractor and `m_p` is the mass of the particle.
  - `d` is the unit vector to the attractor, and `r` is the distance to it.
  - `k` is the drag coefficient (0.1), `v` is the velocity of the particle, and `v_wind` is the wind velocity.
- **Spheres:** a particle that goes into a sphere bounces off its surface. The restitution coefficient is 0.9.

The program has 2000 particles. A new particle gets a random direction and speed from a pseudo-Gaussian generator, a random lifetime, and a random mass from 1 to 3. Each step moves the particles with the Euler method and a time step of 0.9. The program starts a particle again when its lifetime ends, when it goes into an attractor, or when it goes too far from the origin.

Each particle is a line from its position back along its velocity, white at the front and blue at the back. Spheres are green wire spheres and attractors are red wire spheres. The view is orthographic and shows the area from −25 to 25 on the x and y axes.

## Run the program

The [makefile](makefile) is for Linux with GLUT, GLUI, and GMTL. `make` builds `particle_system` and copies it to `~/bin`.

| Option | Effect |
|---|---|
| `-w N`, `-width N` | Window width (default 700) |
| `-h N`, `-height N` | Window height (default 700) |
| `-t`, `-threads` | Start the threads that move the objects |
| `-help`, `-?` | Show the options |

| Key | Effect |
|---|---|
| `p` | Pause or continue the simulation |
| `o` | Show or hide the spheres and attractors |
| `3` | Add a sphere at a random position |
| `2` | Remove the oldest sphere |
| `q` | Quit |

With `-t`, the program starts one thread for the attractors, one for the emitters, and one for the spheres. Each thread removes the oldest object in its list, adds an object with a random position, radius, and mass, and then waits.

## Known limitations

- The mouse does nothing. The mouse commands of the CMPS 415 version are not in the rewrite yet ([todo.txt](todo.txt)).
- The GLUI control panel has only a line of example text and a Quit button.
- Without `-t`, the scene has no attractors and no spheres at the start. Thus no force acts on the particles, and they move in straight lines.
- The threads change the lists of objects without a lock while the program draws them.

## Credits

The pseudo-Gaussian random number generator (`fastgauss` in [particle_utils.cpp](particle_utils.cpp), and in [sample.cpp](sample.cpp)) is by Christoph Borst, originally by Donald H. House.
