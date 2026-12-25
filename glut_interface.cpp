#include "glut_interface.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <iostream>

using namespace std;

ParticleUtils *p_system = 0;

GlutInterface::~GlutInterface(){
}

GlutInterface::GlutInterface(int argc, char **args, ParticleUtils * particle_system){
	glutInit(&argc, args);
	p_system = particle_system;
	disabled_control = false;
}

void GlutInterface::initialize(int &window_id){
	int x_pos = -1, y_pos = -1;
	
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	if(x_pos == -1){x_pos = (glutGet(GLUT_SCREEN_WIDTH) / 2) - (p_system->get_window_width() / 2);}
	if(y_pos == -1){y_pos = (glutGet(GLUT_SCREEN_HEIGHT) / 2) - (p_system->get_window_height() / 2);}	
	glutInitWindowPosition(x_pos, y_pos);  
	glutInitWindowSize(p_system->get_window_width(), p_system->get_window_height());  
	this->window_id = glutCreateWindow("Particle System");
	glutSetCursor(GLUT_CURSOR_INFO);
	glEnable(GL_DEPTH_TEST); 
	glEnable(GL_LIGHT0);
	glShadeModel(GL_SMOOTH);
	glClearColor(0,0,0,0);
	window_id = this->window_id;
}

void GlutInterface::register_callbacks(){
	if(!disabled_control){
		glutDisplayFunc(display);
		glutReshapeFunc(reshape);
		glutKeyboardFunc(key);
		glutSpecialFunc(special);
		glutMouseFunc(mouse);
		glutMotionFunc(motion);
		glutIdleFunc(idle);
	}
	else{
		cerr << "[Error] GlutInterface::register_callbacks(): disabled_control == true.\nUse GluiTools::register_callbacks() instead.\n";
		exit(0);
	}
}

void GlutInterface::start(){
	if(!disabled_control){
		glutMainLoop(); 		// start main glut event loop
	}
	else{
		cerr << "[Error] GlutInterface::start(): disabled_control == true.\nUse GluiTools::start() instead.\n";
		exit(0);
	}
}

int GlutInterface::get_window_id(){
	return window_id;
}

void GlutInterface::disable_control(){
	disabled_control = true;
}

void GlutInterface::display(){
	p_system->display();
}

void GlutInterface::reshape(int x, int y){
	p_system->reshape(x,y);
}

void GlutInterface::mouse(int button, int state, int x, int y){ 
	p_system->mouse(button, state, x, y);
}

void GlutInterface::motion(int x, int y){
	p_system->motion(x, y);
}

void GlutInterface::key(unsigned char key, int x, int y){
	p_system->key(key,x,y);
}

void GlutInterface::special(int key, int x, int y){
	p_system->special_key(key, x, y);
}

void GlutInterface::idle(){
	p_system->idle();
}

