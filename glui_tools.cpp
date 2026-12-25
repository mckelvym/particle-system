#include "glui_tools.h"

using namespace std;

GluiTools::~GluiTools(){
	delete glui;
}

GluiTools::GluiTools(GlutInterface * glut_interface){
	this->glut_interface = glut_interface;
	window_id = -1;
	detached_window = true;
	animated = false;
	glut_interface->disable_control();
}

void GluiTools::initialize(int window_id, bool is_detached){
	detached_window = is_detached;
	this->window_id = window_id;
	if(detached_window)
		glui = GLUI_Master.create_glui("Control Panel");
	else
		glui = GLUI_Master.create_glui_subwindow(window_id, GLUI_SUBWINDOW_TOP);
	glui->set_main_gfx_window(window_id);

	add_elements();
}

void GluiTools::register_callbacks(){
	glutSetWindow(window_id);	// register the callbacks on the main window, not the GLUI window
	glutDisplayFunc(glut_interface->display);
	glutReshapeFunc(glut_interface->reshape);
	glutKeyboardFunc(glut_interface->key);
	glutSpecialFunc(glut_interface->special);
	glutMouseFunc(glut_interface->mouse);
	glutMotionFunc(glut_interface->motion);
	GLUI_Master.set_glutIdleFunc(glut_interface->idle);
}

void GluiTools::start(){
	glutMainLoop(); 		// start main glut event loop
}

// one line of the usage text in the control panel
struct UsageLine{
	const char *key;
	const char *effect;
};

static const UsageLine key_lines[] = {
	{"p", "Pause or continue the simulation"},
	{"o", "Show or hide the spheres and attractors"},
	{"3", "Add a sphere at a random position"},
	{"2", "Remove the oldest sphere"},
	{"B", "Start or stop the Bezier animation"},
	{"P", "Show or hide the Bezier keyframes and curves"},
	{"Arrows", "Orbit the camera around the origin"},
	{"0", "Reset the camera"},
	{"x", "Show or hide the axis lines"},
	{"q", "Quit"},
};

static const UsageLine click_lines[] = {
	{"a", "Move attractor (adds one if there is none)"},
	{"b", "Resize attractor"},
	{"m", "Attractor mass: left -15 to right 15"},
	{"e", "Move emitter"},
	{"s", "Move sphere (adds one if there is none)"},
	{"r", "Resize sphere"},
	{"c", "Restitution: bottom 0 to top 2"},
	{"k", "Drag: bottom 0 to top 2"},
	{"t", "Time step: bottom 0.01 to top 3"},
	{"T", "Animation speed: bottom 0 to top 2x"},
	{"w", "Wind: no wind at the center"},
	{"Right", "Move emitter (in all modes)"},
};

static const UsageLine option_lines[] = {
	{"-t", "Start the threads that move the objects"},
	{"-b FILE", "Start the Bezier animation with FILE"},
	{"-w N", "Window width"},
	{"-h N", "Window height"},
};

// adds a rollout with the keys in one column and the effects in a second column
static void add_usage(GLUI *glui, const char *title, const char *note, const UsageLine *lines, int count, bool open){
	GLUI_Rollout *rollout = glui->add_rollout(title, open);
	if(note != NULL)
		glui->add_statictext_to_panel(rollout, note);
	GLUI_Panel *table = glui->add_panel_to_panel(rollout, "", GLUI_PANEL_NONE);
	for(int i = 0; i < count; i++)
		glui->add_statictext_to_panel(table, lines[i].key);
	glui->add_column_to_panel(table, false);
	for(int i = 0; i < count; i++)
		glui->add_statictext_to_panel(table, lines[i].effect);
}

#define COUNT(array) ((int)(sizeof(array)/sizeof(array[0])))

void GluiTools::add_elements(){
	add_usage(glui, "Keys", NULL, key_lines, COUNT(key_lines), true);
	add_usage(glui, "Click modes", "Press a key, then click or drag in the window.", click_lines, COUNT(click_lines), true);
	add_usage(glui, "Command line", NULL, option_lines, COUNT(option_lines), false);
	glui->add_button("Quit",0,(GLUI_Update_CB)exit);
}

void GluiTools::animate(){
	if(!animated){
		animated = true;
	}
}
