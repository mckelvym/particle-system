# Particle System

## About

This program is a particle system in C++ with OpenGL, GLUT and GLUI. It is a class-based rewrite of an assignment from Computer Graphics (CMPS 415).

![The particle system on macOS: the control panel, and the scene with particles, an attractor (red), and a sphere (green)](doc/example.png)

The figure shows the program on macOS. The control panel on the left shows the keys and click modes. In the scene on the right, the particles are blue lines with white fronts when they are fast. The attractor is red and the sphere is green.

## Context

The rewrite starts from [Assignment #5](https://github.com/mckelvym/computer-graphics-cmps415/tree/main/assignment5) of CMPS 415. That assignment is a particle system in one file. The first commit of this repository has copies of its `assignment5.cpp` (as `sample.cpp`) and `makefile` (as `makefile_old`).

The rewrite divides the program into classes. It adds a GLUI control panel and threads that move the objects in the scene.

| Files | Contents |
|---|---|
| [main.cpp](main.cpp) | Command-line options and setup |
| [particle_utils.h](particle_utils.h), [particle_utils.cpp](particle_utils.cpp) | The simulation, the drawing, and the keyboard commands |
| [particle.h](particle.h), [particle.cpp](particle.cpp) | One particle: position, velocity, lifetime, and mass |
| [object_stack.h](object_stack.h), [object_stack.cpp](object_stack.cpp), [object_node.h](object_node.h) | A linked list of spheres, each with a mass |
| [object_thread.h](object_thread.h), [object_thread.cpp](object_thread.cpp) | Threads that move the objects |
| [bezier_path.h](bezier_path.h), [bezier_path.cpp](bezier_path.cpp) | The keyframes and curves of the Bezier animation |
| [params.txt](params.txt) | The keyframes of the CMPS 415 version |
| [glut_interface.h](glut_interface.h), [glut_interface.cpp](glut_interface.cpp) | The GLUT window and callbacks |
| [glui_tools.h](glui_tools.h), [glui_tools.cpp](glui_tools.cpp) | The GLUI control panel, which shows the keys and click modes |
| [makefile](makefile) | The build for macOS and Linux |

## Status

- The program builds and runs on macOS.
- The Linux build is not tested.
- Some features are not complete. Refer to [Known limitations](#known-limitations).

## Simulation

The scene has three types of objects. Each type has its own list of spheres:

- **Emitters:** The particles start at the emitters, one emitter after the other. If there is no emitter, the program adds one at the origin.
- **Attractors:** Each attractor pulls a particle with the force `m_a * m_p * d / r²`.
  - `m_a` is the mass of the attractor. `m_p` is the mass of the particle.
  - `d` is the unit vector to the attractor. `r` is the distance to the attractor.
- **Spheres:** When a particle goes into a sphere, the sphere reflects it. The restitution coefficient is 0.9.

A drag force `k (v_wind − v)` also acts on all particles:

- `k` is the drag coefficient (0.1).
- `v` is the velocity of the particle.
- `v_wind` is the wind velocity.

The program has 2000 particles. Each new particle gets a random direction, speed, lifetime, and mass (1 to 3). Each step moves the particles with the Euler method and a time step of 0.9. The program starts a particle again when:

- Its lifetime ends.
- It goes into an attractor.
- It goes too far from the origin.

Each particle is a line from its position back along its velocity. The back of the line is blue. The front changes from blue to white as the speed increases, and is white at a speed of 1 or more. Spheres are green and attractors are red. The view is orthographic. At the start, the camera looks along the z axis and shows −25 to 25 on the x and y axes. The objects and particles also move in z. To see their depth, use the arrow keys to orbit the camera.

## Build the program

The program uses these libraries:

- GLUT
- [GLUI](https://github.com/libglui/glui) 2.x
- [GMTL](https://github.com/rpavlik/gmtl) (headers only)

The [makefile](makefile) finds GMTL in `third_party/gmtl`. To use a different location, set `GMTL_DIR`.

On macOS, the program uses the Apple GLUT and OpenGL frameworks:

1. Install GLUI: `brew install glui`
2. Get GMTL: `git clone --depth 1 https://github.com/rpavlik/gmtl third_party/gmtl`
3. Build the program: `make`

On Linux:

1. Install freeglut and GLUI. On Debian or Ubuntu, install `freeglut3-dev` and `libglui-dev`.
2. Get GMTL (step 2 above).
3. Build the program: `make`

## Run the program

To start the program with the animation threads, type `./particle_system -t`. The program opens two windows: the scene and a control panel. The control panel shows the keys and click modes below.

| Option | Effect |
|---|---|
| `-w N`, `-width N` | Sets the window width (default 700) |
| `-h N`, `-height N` | Sets the window height (default 700) |
| `-t`, `-threads` | Starts the threads that move the objects |
| `-b FILE`, `-bezier FILE` | Starts the Bezier animation with the keyframes in `FILE` |
| `-help`, `-?` | Shows the options |

| Key | Effect |
|---|---|
| `p` | Stops or continues the simulation |
| `o` | Shows or hides the spheres and attractors |
| `3` | Adds a sphere at a random position |
| `2` | Removes the oldest sphere |
| `B` | Starts or stops the Bezier animation |
| `P` | Shows or hides the keyframes and curves of the Bezier animation |
| Arrow keys | Orbits the camera around the origin |
| `0` | Resets the camera |
| `x` | Shows or hides the axis lines: x is red, y is green, and z is blue |
| `q` | Stops the program |

### Mouse

To change the scene, press a key to select a click mode. Then click in the window with the left mouse button. To do the command again and again, hold the left button and move the mouse. The window title shows the current click mode.

| Key | Click mode | Effect of a left click |
|---|---|---|
| `a` | Move attractor | Moves the nearest attractor to the cursor. If there is no attractor, adds one. |
| `b` | Resize attractor | Moves the surface of the nearest attractor to the cursor. |
| `m` | Attractor mass | Sets the mass of the nearest attractor, from −15 (left edge) to 15 (right edge). A negative mass pushes the particles away. |
| `e` | Move emitter | Moves the nearest emitter to the cursor. |
| `s` | Move sphere | Moves the nearest sphere to the cursor. If there is no sphere, adds one. |
| `r` | Resize sphere | Moves the surface of the nearest sphere to the cursor. |
| `c` | Restitution coefficient | Sets the coefficient, from 0 (bottom edge) to 2 (top edge). |
| `k` | Drag coefficient | Sets the coefficient, from 0 (bottom edge) to 2 (top edge). |
| `t` | Time step | Sets the time step, from 0.01 (bottom edge) to 3 (top edge). |
| `T` | Animation speed | Sets the speed of the Bezier animation, from 0 (bottom edge) to 2 times the default speed (top edge). |
| `w` | Wind | Sets the wind velocity. The center of the window is no wind. Each edge is a speed of 1. |

A right click moves the nearest emitter to the cursor, in all click modes. The default click mode is `a`.

The commands that move or resize an object use the point on the plane z = 0 under the cursor. If you orbit the camera to an edge-on view of this plane, these commands do not work.

### Bezier animation

The Bezier animation moves the newest emitter and the newest attractor on smooth, closed curves. It also changes the mass of the attractor. If there is no attractor, the animation adds one.

A file of keyframes controls the curves. Each line of the file is one keyframe with 7 numbers:

1. The emitter position: x, y, z
2. The attractor position: x, y, z
3. The attractor mass

The curves go near the keyframes, but not through them. Each curve is a closed quadratic B-spline. At the default speed, the program goes from one keyframe to the next in 50 steps.

To start the animation with [params.txt](params.txt), press `B` in the window. The program reads `params.txt` from the current directory. To use a different file, start the program with `-b FILE`.

### Threads

With `-t`, the program starts three threads: one each for the attractors, the emitters, and the spheres. Each thread removes the oldest object in its list. Then it adds an object with a random position, radius, and mass, and waits:

- Attractors: 1 to 2 seconds
- Emitters: 2 to 4 seconds
- Spheres: 5 to 6 seconds

## Known limitations

- The control panel shows the keys and click modes. It has no controls other than the Quit button.
- Without `-t`, the scene has no attractors and no spheres at the start. Only the drag force acts on the particles. To add an attractor or a sphere, use the mouse.
- With `-t`, the threads replace the objects at intervals. The threads also replace the objects that you move or resize with the mouse.
- When the Bezier animation is on, it sets the position of the newest emitter and attractor at each step. The mouse and the threads cannot move these two objects.

## Credits

Christoph Borst wrote the pseudo-Gaussian random number generator, from an original by Donald H. House. It is `fastgauss` in [particle_utils.cpp](particle_utils.cpp).
