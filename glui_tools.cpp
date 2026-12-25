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
	glutMouseFunc(glut_interface->mouse);
	glutMotionFunc(glut_interface->motion);
	GLUI_Master.set_glutIdleFunc(glut_interface->idle);
}

void GluiTools::start(){
	glutMainLoop(); 		// start main glut event loop
}

void GluiTools::add_elements(){
	glui->add_statictext("Example Text");
	//glui->add_button("Animate",0,(GLUI_Update_CB)animate);
	glui->add_button("Quit",0,(GLUI_Update_CB)exit);
}

void GluiTools::animate(){
	if(!animated){
		animated = true;
	}
}
