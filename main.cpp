#include "glui_tools.h"
#include "glut_interface.h"
#include "particle_utils.h"
#include "object_thread.h"
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <libgen.h>
#include <iostream>

#include <GL/glui.h>

using namespace std;

char * app_name;
ParticleUtils 	* particle_system;
GlutInterface 	* glut_interface;
GluiTools	* glui_tools;
bool use_threads = false;
bool use_bezier = false;

bool cmp(const char * string1, const char * string2);
void show_usage();
void parse_args(int argc, char **args);
void signal_handler(int signal);

void do_setup();

int main(int argc, char **args){
	signal(SIGINT, signal_handler);	// register signal handler
	signal(SIGTERM, signal_handler);// register signal handler
	app_name = basename(args[0]);	// get the application name from argument
	particle_system = new ParticleUtils();
	parse_args(argc, args);		// parse command line arguments (sets window size on particle_system)
	if(use_bezier && !particle_system->start_bezier())	// read the keyframes before the windows open
		exit(1);

	glut_interface = new GlutInterface(argc, args, particle_system);
	glui_tools = new GluiTools(glut_interface);

	if(use_threads){
		do_setup();
	}
	int window_id;
	glut_interface->initialize(window_id);
	glui_tools->initialize(window_id, true);
	particle_system->initialize(window_id);

	glui_tools->register_callbacks();
	glui_tools->start();

	return 0;
}


void do_setup(){
	// set_packet(max_range, min_radius, delta_radius, min_mass, max_mass, min_sleep, max_sleep);
	ObjectThread * attractor_thread = new ObjectThread(particle_system->get_attractor_stack(), particle_system->get_objects_mutex(), "attractor_stack");
	attractor_thread->set_packet(particle_system->get_max_range(),1.0,5.0,1.0,14.0,1000000,1000000);

	ObjectThread * emitter_thread = new ObjectThread(particle_system->get_emitter_stack(), particle_system->get_objects_mutex(), "emitter_stack");
	emitter_thread->set_packet(particle_system->get_max_range(),0.0,0.0,0.0,0.0,2000000,2000000);

	ObjectThread * sphere_thread = new ObjectThread(particle_system->get_sphere_stack(), particle_system->get_objects_mutex(), "sphere_stack");
	sphere_thread->set_packet(particle_system->get_max_range(),2.0,6.0,0.0,0.0,5000000,1000000);

	attractor_thread->start();
	emitter_thread->start();
	sphere_thread->start();
}

// compares two strings for equality, returns true if they are the same
bool cmp(const char * string1, const char * string2){
	if(strcmp(string1,string2) == 0)
		return true;
	else return false;
}

// prints usage to the console for this program.
void show_usage(){
	cout << "\nUsage for " << app_name << ":\n";

	cout << "\n\t-h #\t\t Height of window.";
	cout << "\n\t-height #";

	cout << "\n\t-w #\t\t Width of window.";
	cout << "\n\t-width #";

	cout << "\n\t-t\t\t Run with animation threads.";
	cout << "\n\t-threads";

	cout << "\n\t-b FILE\t\t Start the Bezier animation with the keyframes in FILE.";
	cout << "\n\t-bezier FILE\t (Key B starts it with params.txt.)";

	cout << "\n\n";
}

// parses command line arguments
void parse_args(int argc, char **args){
	if(argc == 1){
	}
	for(int i = 0; i < argc; ++i) {
		if(cmp(args[i], "-help") || cmp(args[i], "--help") || cmp(args[i], "help") || cmp(args[i], "-?")){
			show_usage();
			exit(0);
		}
		else if(cmp(args[i], "-h") || cmp(args[i], "-height")){
			if(i+1 != argc)
				particle_system->set_window_height(atoi(args[++i]));
		}
		else if(cmp(args[i], "-w")|| cmp(args[i], "-width")){
			if(i+1 != argc)
				particle_system->set_window_width(atoi(args[++i]));
		}
		else if(cmp(args[i], "-t")|| cmp(args[i], "-threads")){
			use_threads = true;
		}
		else if(cmp(args[i], "-b")|| cmp(args[i], "-bezier")){
			if(i+1 != argc){
				particle_system->set_bezier_file(args[++i]);
				use_bezier = true;
			}
		}
	}
}

// handles kill signals from outside of the program.
void signal_handler(int signal){
	cout << "Received signal " << signal << " - Shutting down.\n";
	exit(0);
}

