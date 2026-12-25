#include "particle_utils.h"
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <iostream>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

using namespace std;

ParticleUtils::~ParticleUtils(){
	for(int i = 0; i < particle_count; i++){
		delete particle_array[i];
	}
	delete[] particle_array;
	delete attractor_stack;
	delete emitter_stack;
	delete sphere_stack;
}

ParticleUtils::ParticleUtils(){
	set_defaults();
	particle_array = new Particle*[particle_count];
	for(int i = 0; i < particle_count; i++){
		particle_array[i] = new Particle();
	}
}

ParticleUtils::ParticleUtils(const int &num_particles){
	assert(num_particles > 0);
	set_defaults();
	particle_count = num_particles;
	particle_array = new Particle*[particle_count];
	for(int i = 0; i < particle_count; i++){
		particle_array[i] = new Particle();
	}
}

ParticleUtils::ParticleUtils(const int &window_width, const int &window_height){
	set_defaults();
	set_window_width(window_width);
	set_window_height(window_height);
	particle_array = new Particle*[particle_count];
	for(int i = 0; i < particle_count; i++){
		particle_array[i] = new Particle();
	}
}

ParticleUtils::ParticleUtils(const int &num_particles, const int &window_width, const int &window_height){
	assert(num_particles > 0);
	set_defaults();
	set_window_width(window_width);
	set_window_height(window_height);
	particle_count = num_particles;
	particle_array = new Particle*[particle_count];
	for(int i = 0; i < particle_count; i++){
		particle_array[i] = new Particle();
	}
}

void ParticleUtils::set_defaults(){
	pthread_mutex_init(&objects_mutex, NULL);
	click_mode = 'a';
	left_button_down = false;
	bezier_file = "params.txt";
	use_bezier = false;
	show_bezier = false;
	bezier_position = 0.0;
	view_yaw = 0.0;
	view_pitch = 0.0;
	have_view = false;
	bezier_speed = 0.02;		// t_inc of the CMPS 415 version: 50 updates for each segment
	attractor_stack = new ObjectStack();
	emitter_stack = new ObjectStack();
	sphere_stack = new ObjectStack();
	particle_count = 2000;	
	particle_ejection_strength = 0.4;
	particle_ttl_min = 200;
	particle_ttl_delta = 700;
	particle_mass_min = 1.0;
	particle_mass_delta = 2.0;
	time_step_delta = 0.9;
	bounce_coefficient = 0.9;
	wind_coefficient = 0.1;	
	wind_velocity[0] = -0.01;
	wind_velocity[1] = 0.01;
	wind_velocity[2] = 0.0;
	max_range = 25.0;	
	current_emitter = 0;
	window_id = -1;
	window_width = 700;
	window_height = 700;
	is_paused = false;
	draw_orientation = false;
	draw_objects = true;
	particle_color_front[0] = 1.0;
	particle_color_front[1] = 1.0;
	particle_color_front[2] = 1.0;
	particle_color_back[0] = 0.5;
	particle_color_back[1] = 0.5;
	particle_color_back[2] = 1.0;
	color_speed = 1.0;	// about the 90th percentile of particle speed with one attractor
	sphere_color[0] = 0.0;
	sphere_color[1] = 1.0;
	sphere_color[2] = 0.0;
	attractor_color[0] = 1.0;
	attractor_color[1] = 0.0;
	attractor_color[2] = 0.0;
}

void ParticleUtils::display(){
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-max_range, max_range, -max_range, max_range, -max_range*2, max_range*2);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();  
	gluLookAt(0.0, 0.0, max_range, 0.0, 0.0, 0.0, 0.0, max_range, 0.0);
	// orbit the camera around the origin: turn the scene the opposite way
	glRotatef(view_pitch, 1, 0, 0);
	glRotatef(view_yaw, 0, 1, 0);
	glGetDoublev(GL_MODELVIEW_MATRIX, view_modelview);
	glGetDoublev(GL_PROJECTION_MATRIX, view_projection);
	glGetIntegerv(GL_VIEWPORT, view_viewport);
	have_view = true;
	pthread_mutex_lock(&objects_mutex);
	draw();
	pthread_mutex_unlock(&objects_mutex);   
	glutSwapBuffers();
}

void ParticleUtils::idle(){
	if(glutGetWindow() != window_id)
		glutSetWindow(window_id);
	
	if(!is_paused){
		pthread_mutex_lock(&objects_mutex);
		update();
		pthread_mutex_unlock(&objects_mutex);
	}

	glutPostRedisplay();
}

// Mouse commands, ported from the CMPS 415 version (mouseFunc and keyboardFunc in assignment5.cpp).
// A key selects the click mode (see key()). A left click, or a drag with the left button,
// does the command of the current mode. A right click moves the nearest emitter.
void ParticleUtils::mouse(const int &button, const int &state, const int &x, const int &y){
	if(button == GLUT_LEFT_BUTTON){
		left_button_down = (state == GLUT_DOWN);
		if(left_button_down)
			apply_click_mode(x, y);
	}
	else if(button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN){
		gmtl::Point3f point;
		if(!screen_to_world(x, y, point)){
			cout << "The view is edge-on to the plane z = 0. Turn the view to click on it.\n";
			return;
		}
		pthread_mutex_lock(&objects_mutex);
		move_nearest(emitter_stack, point, 0.0, 0.0, "emitter");
		pthread_mutex_unlock(&objects_mutex);
	}
}

void ParticleUtils::motion(const int &x, const int &y){
	if(left_button_down)
		apply_click_mode(x, y);
}

void ParticleUtils::apply_click_mode(const int &x, const int &y){
	const float attractor_radius_min = 0.1;	// limits from the CMPS 415 version
	const float bounce_max = 2.0;
	const float drag_max = 2.0;
	const float attractor_mass_max = 15.0;
	const float time_step_min = 0.01;
	const float time_step_max = 3.0;
	const float wind_max = 1.0;
	const float bezier_speed_max = 0.04;	// twice the default speed

	// the commands that use a position put it on the plane z = 0 under the cursor
	gmtl::Point3f point;
	if(strchr("abers", click_mode) != NULL && !screen_to_world(x, y, point)){
		cout << "The view is edge-on to the plane z = 0. Turn the view to click on it.\n";
		return;
	}

	pthread_mutex_lock(&objects_mutex);
	switch(click_mode){
		case 'a':
			move_nearest(attractor_stack, point, 3.0, 3.0, "attractor");
			break;
		case 'b':
			resize_nearest(attractor_stack, point, attractor_radius_min, "attractor");
			break;
		case 'c':
			bounce_coefficient = bounce_max * screen_fraction_y(y);
			cout << "Restitution coefficient: " << bounce_coefficient << endl;
			break;
		case 'e':
			move_nearest(emitter_stack, point, 0.0, 0.0, "emitter");
			break;
		case 'k':
			wind_coefficient = drag_max * screen_fraction_y(y);
			cout << "Drag coefficient: " << wind_coefficient << endl;
			break;
		case 'm':
			// a negative mass pushes the particles away
			if(attractor_stack->is_empty()){
				cout << "No attractor. Press 'a' and click to add one.\n";
			}
			else{
				object_node &a = attractor_stack->get_at(get_nearest(attractor_stack, point, false));
				a.mass = attractor_mass_max * screen_fraction_x(x);
				cout << "Attractor mass: " << a.mass << endl;
			}
			break;
		case 'r':
			resize_nearest(sphere_stack, point, 0.0, "sphere");
			break;
		case 's':
			move_nearest(sphere_stack, point, 4.0, 0.0, "sphere");
			break;
		case 't':
			time_step_delta = time_step_max * screen_fraction_y(y);
			if(time_step_delta < time_step_min)
				time_step_delta = time_step_min;
			cout << "Time step: " << time_step_delta << endl;
			break;
		case 'T':
			bezier_speed = bezier_speed_max * screen_fraction_y(y);
			cout << "Animation speed: " << bezier_speed << endl;
			break;
		case 'w':
			wind_velocity.set(wind_max * screen_fraction_x(x), wind_max * (2.0f*screen_fraction_y(y) - 1.0f), 0.0);
			cout << "Wind velocity: " << wind_velocity[0] << ", " << wind_velocity[1] << endl;
			break;
	}
	pthread_mutex_unlock(&objects_mutex);
}

void ParticleUtils::set_click_mode(char mode){
	click_mode = mode;
	string title = string("Particle System - click: ") + get_click_mode_name();
	glutSetWindowTitle(title.c_str());
	cout << "Click mode: " << get_click_mode_name() << endl;
}

const char* ParticleUtils::get_click_mode_name(){
	switch(click_mode){
		case 'a': return "move attractor";
		case 'b': return "resize attractor";
		case 'c': return "restitution coefficient";
		case 'e': return "move emitter";
		case 'k': return "drag coefficient";
		case 'm': return "attractor mass";
		case 'r': return "resize sphere";
		case 's': return "move sphere";
		case 't': return "time step";
		case 'T': return "animation speed";
		case 'w': return "wind";
	}
	return "none";
}

// converts window coordinates (origin at the top left) to the point on the plane z = 0 under
// the cursor. Returns false if the view is edge-on to the plane.
bool ParticleUtils::screen_to_world(const int &x, const int &y, gmtl::Point3f &point){
	if(!have_view){
		point.set(((2*max_range)/window_width)*(x - window_width/2.0f),
			((-2*max_range)/window_height)*(y - window_height/2.0f), 0.0);
		return true;
	}
	// window coordinates to viewport coordinates (origin at the bottom left)
	double vx = view_viewport[0] + x * (double)view_viewport[2] / window_width;
	double vy = view_viewport[1] + view_viewport[3] - y * (double)view_viewport[3] / window_height;
	double near_p[3], far_p[3];
	gluUnProject(vx, vy, 0.0, view_modelview, view_projection, view_viewport, &near_p[0], &near_p[1], &near_p[2]);
	gluUnProject(vx, vy, 1.0, view_modelview, view_projection, view_viewport, &far_p[0], &far_p[1], &far_p[2]);
	double dz = far_p[2] - near_p[2];
	if(fabs(dz) < 1e-6 * max_range)
		return false;
	double t = -near_p[2] / dz;
	point.set(near_p[0] + t*(far_p[0] - near_p[0]), near_p[1] + t*(far_p[1] - near_p[1]), 0.0);
	return true;
}

// -1 at the left edge of the window, 1 at the right edge
float ParticleUtils::screen_fraction_x(const int &x){
	float f = (2.0f*x - window_width) / window_width;
	return f < -1.0f ? -1.0f : (f > 1.0f ? 1.0f : f);
}

// 0 at the bottom edge of the window, 1 at the top edge
float ParticleUtils::screen_fraction_y(const int &y){
	float f = (float)(window_height - y) / window_height;
	return f < 0.0f ? 0.0f : (f > 1.0f ? 1.0f : f);
}

// index of the object nearest to point: nearest center, or nearest surface if to_surface.
// The stack must not be empty.
int ParticleUtils::get_nearest(ObjectStack * stack, const gmtl::Point3f &point, bool to_surface){
	int nearest = 0;
	float nearest_dist = 0.0;
	for(int i = 0; i < stack->get_count(); i++){
		gmtl::Spheref s = stack->get_sphere_at(i);
		float d = dist(point, s.mCenter);
		if(to_surface)
			d = fabs(d - s.mRadius);
		if(i == 0 || d < nearest_dist){
			nearest = i;
			nearest_dist = d;
		}
	}
	return nearest;
}

// moves the nearest object to point; if the stack is empty, adds an object there
void ParticleUtils::move_nearest(ObjectStack * stack, const gmtl::Point3f &point, float new_radius, float new_mass, const char * name){
	if(stack->is_empty()){
		stack->add(point[0], point[1], point[2], new_radius, new_mass);
		cout << "New " << name << ": " << point[0] << ", " << point[1] << endl;
		return;
	}
	stack->get_at(get_nearest(stack, point, false)).s.mCenter = point;
	cout << "Moved " << name << ": " << point[0] << ", " << point[1] << endl;
}

// sets the radius of the object with the nearest surface to the distance from its center to point
void ParticleUtils::resize_nearest(ObjectStack * stack, const gmtl::Point3f &point, float min_radius, const char * name){
	if(stack->is_empty()){
		cout << "No " << name << " to resize.\n";
		return;
	}
	object_node &o = stack->get_at(get_nearest(stack, point, true));
	o.s.mRadius = dist(point, o.s.mCenter);
	if(o.s.mRadius < min_radius)
		o.s.mRadius = min_radius;
	cout << "Resized " << name << ": radius " << o.s.mRadius << endl;
}

void ParticleUtils::key(unsigned char key, const int &x, const int &y){	
	if(key == 'o')
		toggle_objects();
	else if(key == 'p')
		is_paused = !is_paused;
	else if(key == 'q')
		exit(0);        
	else if(key == '2'){
		pthread_mutex_lock(&objects_mutex);
		if(!sphere_stack->is_empty())
			sphere_stack->delete_at(sphere_stack->get_count()-1);
		pthread_mutex_unlock(&objects_mutex);
	}
	else if(key == '3'){
		pthread_mutex_lock(&objects_mutex);
		sphere_stack->add(rand()%((int)max_range*2) - 25, rand()%((int)max_range*2) - 25, 0, 4.0);
		pthread_mutex_unlock(&objects_mutex);
	}
	else if(key == 'B'){
		if(use_bezier)
			stop_bezier();
		else
			start_bezier();
	}
	else if(key == 'P')
		show_bezier = !show_bezier;
	else if(key == 'x')
		draw_orientation = !draw_orientation;
	else if(key == '0'){
		view_yaw = 0.0;
		view_pitch = 0.0;
	}
	else if(key != 0 && strchr("abcekmrstTw", key) != NULL)
		set_click_mode(key);
}

// the arrow keys orbit the camera around the origin
void ParticleUtils::special_key(int key, const int &x, const int &y){
	const float step = 5.0;	// degrees
	if(key == GLUT_KEY_LEFT)
		view_yaw += step;
	else if(key == GLUT_KEY_RIGHT)
		view_yaw -= step;
	else if(key == GLUT_KEY_UP)
		view_pitch += step;
	else if(key == GLUT_KEY_DOWN)
		view_pitch -= step;
	else
		return;
	if(view_yaw >= 360.0f) view_yaw -= 360.0f;
	if(view_yaw < 0.0f) view_yaw += 360.0f;
	if(view_pitch > 90.0f) view_pitch = 90.0f;
	if(view_pitch < -90.0f) view_pitch = -90.0f;
}

void ParticleUtils::reshape(const int &w, const int &h){
	int x,y;
	    	
	glViewport(x = 0, y = 0, window_width = w, window_height = h);
}

// resize function
// deletes all old particles and releases memory to heap
// sets the new particle count
// allocate space for all of the particles
// create all of the particles with particle default constructor
void ParticleUtils::resize(const int &num_particles){
	assert(num_particles > 0);
	for(int i = 0; i < particle_count; i++){
		delete particle_array[i];
	}
	delete[] particle_array;
	particle_count = num_particles;
	particle_array = new Particle*[particle_count];
	for(int i = 0; i < particle_count; i++){
		particle_array[i] = new Particle();
	}
}

void ParticleUtils::initialize(int window_id){
	this->window_id = window_id;
	glutSetWindow(window_id);
	set_click_mode(click_mode);	// show the click mode in the window title
	pthread_mutex_lock(&objects_mutex);
	if(emitter_stack->is_empty()){
		emitter_stack->add(0,0,0);
	}
	for(int i = 0; i < particle_count; i++){
		initialize(particle_array[i]);
	}
	pthread_mutex_unlock(&objects_mutex);
}

void ParticleUtils::update(){
	if(use_bezier)
		update_bezier();

	// move the simulation ahead one step
	for(int i = 0; i < particle_count; i++){
	        update(particle_array[i]);     
	}
}

void ParticleUtils::set_bezier_file(const char * filename){
	bezier_file = filename;
}

// starts the Bezier animation. Reads the keyframes from bezier_file the first time.
bool ParticleUtils::start_bezier(){
	if(!bezier.is_loaded()){
		string error;
		if(!bezier.load(bezier_file.c_str(), error)){
			cerr << "[Error] Bezier animation: " << error << endl;
			return false;
		}
		cout << "Read " << bezier.get_count() << " keyframes from " << bezier_file << endl;
	}
	use_bezier = true;
	cout << "Bezier animation: on\n";
	return true;
}

void ParticleUtils::stop_bezier(){
	use_bezier = false;
	cout << "Bezier animation: off\n";
}

// moves the newest emitter and the newest attractor along the curve, and sets the mass of
// the attractor. Adds an attractor if there is none. The caller holds objects_mutex.
void ParticleUtils::update_bezier(){
	if(emitter_stack->is_empty())
		emitter_stack->add(0, 0, 0);
	if(attractor_stack->is_empty())
		attractor_stack->add(0, 0, 0, 3.0, 0.0);	// radius of the CMPS 415 attractor

	emitter_stack->get_at(0).s.mCenter = bezier.get_emitter(bezier_position);
	object_node &attractor = attractor_stack->get_at(0);
	attractor.s.mCenter = bezier.get_attractor(bezier_position);
	attractor.mass = bezier.get_mass(bezier_position);

	bezier_position += bezier_speed;
	if(bezier_position >= bezier.get_count())
		bezier_position -= bezier.get_count();
}

// draws the keyframes (emitter: yellow, attractor: red) and the curves (gray)
void ParticleUtils::draw_bezier(){
	if(!bezier.is_loaded())
		return;
	for(int i = 0; i < bezier.get_count(); i++){
		gmtl::Point3f e = bezier.get_emitter_keyframe(i);
		gmtl::Point3f a = bezier.get_attractor_keyframe(i);
		glColor3f(1.0, 1.0, 0.0);
		glPushMatrix();
		glTranslatef(e[0], e[1], e[2]);
		glutSolidSphere(0.4, 10, 10);
		glPopMatrix();
		glColor3f(attractor_color[0], attractor_color[1], attractor_color[2]);
		glPushMatrix();
		glTranslatef(a[0], a[1], a[2]);
		glutSolidSphere(0.4, 10, 10);
		glPopMatrix();
	}
	const int steps = 20;	// line segments for each curve segment
	glColor3f(0.5, 0.5, 0.5);
	for(int curve = 0; curve < 2; curve++){
		glBegin(GL_LINE_LOOP);
		for(int i = 0; i < bezier.get_count()*steps; i++){
			gmtl::Point3f p = (curve == 0) ? bezier.get_emitter(i/(float)steps) : bezier.get_attractor(i/(float)steps);
			glVertex3f(p[0], p[1], p[2]);
		}
		glEnd();
	}
}

pthread_mutex_t* ParticleUtils::get_objects_mutex(){
	return &objects_mutex;
}

int ParticleUtils::get_particle_count(){
	return particle_count;
}

Particle* ParticleUtils::get_particle(int index){
	assert(index < particle_count);
	assert(index >= 0);
	return particle_array[index];
}

ObjectStack* ParticleUtils::get_attractor_stack(){
	return attractor_stack;
}

void ParticleUtils::set_attractor_stack(ObjectStack * &attractor_stack){
	if(!(this->attractor_stack == attractor_stack)){
		delete this->attractor_stack;
		this->attractor_stack = attractor_stack;
	}
	else{
		cerr << "[Warning] ParticleUtils::set_attractor_stack(): this->attractor_stack == attractor_stack\n";
	}
}

ObjectStack* ParticleUtils::get_emitter_stack(){
	return emitter_stack;
}

void ParticleUtils::set_emitter_stack(ObjectStack * &emitter_stack){
	if(!(this->emitter_stack == emitter_stack)){
		delete this->emitter_stack;
		this->emitter_stack = emitter_stack;
	}
	else{
		cerr << "[Warning] ParticleUtils::set_emitter_stack(): this->emitter_stack == emitter_stack\n";
	}
}

ObjectStack* ParticleUtils::get_sphere_stack(){
	return sphere_stack;
}

void ParticleUtils::set_sphere_stack(ObjectStack * &sphere_stack){
	if(!(this->sphere_stack == sphere_stack)){
		delete this->sphere_stack;
		this->sphere_stack = sphere_stack;
	}
	else{
		cerr << "[Warning] ParticleUtils::set_sphere_stack(): this->sphere_stack == sphere_stack\n";
	}
}

void ParticleUtils::set_max_range(float range){
	assert(range > 0);
	max_range = range;
}

float ParticleUtils::get_max_range(){
	return max_range;
}		


void ParticleUtils::set_ejection_strength(float strength){
	assert(strength > 0.0);
	particle_ejection_strength = strength;
}

float ParticleUtils::get_ejection_strength(){
	return particle_ejection_strength;
}

void ParticleUtils::set_timeToLive_min(float ttlmin){
	assert(ttlmin > 0.0);
	particle_ttl_min = ttlmin;
}

float ParticleUtils::get_timeToLive_min(){
	return particle_ttl_min;
}

void ParticleUtils::set_timeToLive_delta(float ttldelta){
	assert(ttldelta > 0.0);
	particle_ttl_delta = ttldelta;
}

float ParticleUtils::get_timeToLive_delta(){
	return particle_ttl_delta;
}

float ParticleUtils::get_timeToLive_max(){
	return particle_ttl_delta + particle_ttl_min;
}

void ParticleUtils::set_time_step(float time_step){
	assert(time_step > 0.0);
	time_step_delta = time_step;
}

float ParticleUtils::get_time_step(){
	return time_step_delta;
}

void ParticleUtils::set_bounce_coefficient(float bounce){
	assert(bounce > 0.0);
	bounce_coefficient = bounce;
}

float ParticleUtils::get_bounce_coefficient(){
	return bounce_coefficient;
}

void ParticleUtils::set_wind_coefficient(float k2){
	assert(k2 >= 0.0);
	wind_coefficient = k2;
}

float ParticleUtils::get_wind_coefficient(){
	return wind_coefficient;
}
	
void ParticleUtils::set_wind_velocity(gmtl::Vec3f w){
	wind_velocity = w;
	gmtl::normalize(wind_velocity);
}

gmtl::Vec3f ParticleUtils::get_wind_velocity(){
	return wind_velocity;
}
	
int ParticleUtils::get_window_id(){
	return window_id;
}

void ParticleUtils::set_window_id(int window_id){
	this->window_id = window_id;
}

int ParticleUtils::get_window_width(){
	return window_width;
}

void ParticleUtils::set_window_width(int window_width){
	assert(window_width > 0);
	this->window_width = window_width;
}

int ParticleUtils::get_window_height(){
	return window_height;
}

void ParticleUtils::set_window_height(int window_height){
	assert(window_height > 0);
	this->window_height = window_height;
}

gmtl::Point3f ParticleUtils::get_particle_color_front(){
	return particle_color_front;
}

void ParticleUtils::set_particle_color_front(const gmtl::Point3f &c){
	particle_color_front[0] = c[0];
	particle_color_front[1] = c[1];
	particle_color_front[2] = c[2];
}

gmtl::Point3f ParticleUtils::get_particle_color_back(){
	return particle_color_back;
}

void ParticleUtils::set_particle_color_back(const gmtl::Point3f &c){
	particle_color_back[0] = c[0];
	particle_color_back[1] = c[1];
	particle_color_back[2] = c[2];
}		

gmtl::Point3f ParticleUtils::get_attractor_color(){
	return attractor_color;
}

void ParticleUtils::set_attractor_color(const gmtl::Point3f &c){
	attractor_color[0] = c[0];
	attractor_color[1] = c[1];
	attractor_color[2] = c[2];
}

gmtl::Point3f ParticleUtils::get_sphere_color(){
	return sphere_color;
}

void ParticleUtils::set_sphere_color(const gmtl::Point3f &c){
	sphere_color[0] = c[0];
	sphere_color[1] = c[1];
	sphere_color[2] = c[2];
}

void ParticleUtils::pause(){
	is_paused = true;
}

void ParticleUtils::resume(){
	is_paused = false;
}

bool ParticleUtils::paused(){
	return is_paused;	
}

void ParticleUtils::toggle_objects(){
	draw_objects = !draw_objects;
}

void ParticleUtils::draw(){
	// draw lines for the particles   
	glBegin(GL_LINES);
	for(int i = 0; i < particle_count; i++){
		// the faster the particle, the nearer the front color is to particle_color_front (white);
		// slow particles are all particle_color_back (blue)
		float f = gmtl::length(particle_array[i]->get_velocity()) / color_speed;
		if(f > 1.0f)
			f = 1.0f;
		gmtl::Point3f front = particle_color_back + f*(particle_color_front - particle_color_back);

		// "forward" portion of particle
		glColor3f(front[0], front[1], front[2]);
		glVertex3f(particle_array[i]->get_x_pos(), particle_array[i]->get_y_pos(), particle_array[i]->get_z_pos());
		
		// tail portion
		glColor3f(particle_color_back[0], particle_color_back[1], particle_color_back[2]);
		glVertex3f(particle_array[i]->get_x_pos()-particle_array[i]->get_x_vel(), 
			particle_array[i]->get_y_pos()-particle_array[i]->get_y_vel(), 
			particle_array[i]->get_z_pos()-particle_array[i]->get_z_vel());                    
	}
	glEnd(); 

	// draws the spheres, emitter_position, attractor
	if(draw_objects){
		gmtl::Spheref tmp_sphere;
		
		glColor3f(sphere_color[0], sphere_color[1], sphere_color[2]);
   		for(int i = 0; i < sphere_stack->get_count(); i++){
   			tmp_sphere = sphere_stack->get_sphere_at(i);
   			glPushMatrix();
   			glTranslatef(tmp_sphere.mCenter[0], tmp_sphere.mCenter[1], tmp_sphere.mCenter[2]);
   			glRotatef(0.0, 1, 1, 1);
			glutWireSphere(tmp_sphere.mRadius, 20, 20);
			glPopMatrix();
   		}
   		      	
		glColor3f(attractor_color[0], attractor_color[1], attractor_color[2]);        		
   		for(int i = 0; i < attractor_stack->get_count(); i++){
   			tmp_sphere = attractor_stack->get_sphere_at(i);
   			glPushMatrix();
   			glTranslatef(tmp_sphere.mCenter[0], tmp_sphere.mCenter[1], tmp_sphere.mCenter[2]);
   			glRotatef(0.0, 1, 1, 1);
			glutWireSphere(tmp_sphere.mRadius, 20, 20);
			glPopMatrix();
   		}
  	}  	
	
	if(show_bezier)
		draw_bezier();

	if(draw_orientation){
		glBegin (GL_LINES);
	                glColor3f (0.0, 0.0, 1.0); // blue                                      
	                glVertex3f (0, 0, 0);
	                glVertex3f (0, 0, 10); // z axis                                       

	                glColor3f (0.0, 1.0, 0.0); // green                                     
	                glVertex3f (0, 0, 0);
	                glVertex3f (0, 10, 0); // y axis                                       

	                glColor3f (1.0, 0.0, 0.0); // red                                       
	                glVertex3f (0, 0, 0);
	                glVertex3f (10, 0, 0); // x axis                                       
	        glEnd ();
	}
}

void ParticleUtils::initialize(Particle * &particle){
	
	//float theta1 = 360*fastgauss(0.0, 1.0);
	//float x_pos = particle_ejection_radius*gmtl::Math::cos(gmtl::Math::deg2Rad(theta1));
	//float y_pos = particle_ejection_radius*gmtl::Math::sin(gmtl::Math::deg2Rad(theta1));
	//float z_pos = fastgauss(0.0, 0.2);
	float ejection_range = fastgauss(0.0,1.0)*particle_ejection_strength;
	float theta2 = 360*fastgauss(0.0, 1.0);
	float x_pos = 0.0, y_pos = 0.0, z_pos = 0.0;
	float x_vel = ejection_range*gmtl::Math::cos(gmtl::Math::deg2Rad(theta2));
	float y_vel = ejection_range*gmtl::Math::sin(gmtl::Math::deg2Rad(theta2));
	float z_vel = fastgauss(0.0, 0.01);
	float ttl = (rand()/(float)RAND_MAX)*particle_ttl_delta + particle_ttl_min;
	float mass = (rand()/(float)RAND_MAX)*particle_mass_delta + particle_mass_min;
	
	int emitter = get_new_emitter() - 1;
	
	if(emitter != -1){
		gmtl::Point3f e_pos = emitter_stack->get_sphere_at(emitter).mCenter;
		particle->set_all(x_pos+e_pos[0], y_pos+e_pos[1], z_pos+e_pos[2], x_vel, y_vel, z_vel, ttl, mass);
	}
}



// this moves the particle along one time interval,
// checks if it is time to die
// checks if it is near the attractor
// checks if it collides with the sphere
void ParticleUtils::update(Particle * &particle){
     	//p = p + time_step_delta*Deriv(p)
     	Particle * particle_derivative = new Particle();
 	    
     	// position is actually velocity in this derivative state
     	particle_derivative->set_position(time_step_delta * particle->get_velocity());
     
     	// velocity is actually acceleration in this derivative state
     	// a = f/m, m is mass, f in net force on the particle
	particle_derivative->set_velocity(time_step_delta*(force(particle)/particle->get_mass()));	
    	
    	particle->set_position(particle->get_position() + particle_derivative->get_position());
    	particle->set_velocity(particle->get_velocity() + particle_derivative->get_velocity());
    	 
    				
	delete particle_derivative;
    	if(!particle->kill_by(time_step_delta)){
		initialize(particle);     
		return;
	}

	checkObjects(particle);
}

void ParticleUtils::checkObjects(Particle * &particle){

	// check if a particle is too far off the map
	gmtl::Point3f tmp(0.0,0.0,0.0);
	gmtl::Spheref sphere;
	if(dist(particle->get_position(), tmp) >= (max_range*1.42)){
		initialize(particle);
		return;
	}
	
	if(!attractor_stack->is_empty()){
		for(int i = 0; i < attractor_stack->get_count(); i++){
			sphere = attractor_stack->get_sphere_at(i);
			if(dist(particle->get_position(), sphere.mCenter) <= sphere.mRadius){
				initialize(particle);
				return;
			}
		}
	}
	
	// check if we collide with any spheres and do something about it
	
	if(!sphere_stack->is_empty()){
		for(int i = 0; i < sphere_stack->get_count(); i++){
			sphere = sphere_stack->get_sphere_at(i);
			if(dist(particle->get_position(), sphere.mCenter) < sphere.mRadius){
				gmtl::Vec3f n(particle->get_x_pos()-sphere.mCenter[0], 
					particle->get_y_pos()-sphere.mCenter[1], 
					particle->get_z_pos()-sphere.mCenter[2]);
				gmtl::normalize(n);

				float dot = gmtl::dot(n, particle->get_velocity());
				if(dot < 0){
					
					// the velocity component normal to the surface
					gmtl::Vec3f v_n = dot * n;
					// the tangential velocity to the surface
					gmtl::Vec3f v_t = particle->get_velocity() - v_n;
					// new velocity of the particle, bounce_coefficient is the restitution coefficient
					gmtl::Vec3f v_new = v_t - bounce_coefficient * v_n;

					particle->set_velocity(v_new);
					
				}
			}
		}
	}


}

gmtl::Vec3f ParticleUtils::force(Particle * &p){
	// k1*m*d / r^2         -    k2(v - wind_velocity)
	// k1 and k2 affect strength
	// d is a normalized vector pointing from p to attractor
	// r is distance between p and attractor
	// wind_velocity is wind velocity

	gmtl::Vec3f forces(0.0, 0.0, 0.0);
	gmtl::Point3f pos = p->get_position();
	float r = 0.0;
	if(!attractor_stack->is_empty()){
		for(int i = 0; i < attractor_stack->get_count(); i++){
			object_node tmp = attractor_stack->get_at(i);
			gmtl::Vec3f d(tmp.s.mCenter[0]-pos[0], tmp.s.mCenter[1]-pos[1], tmp.s.mCenter[2]-pos[2]);
			gmtl::normalize(d);

			r = dist(pos,tmp.s.mCenter);
			forces += (tmp.mass*p->get_mass()*d)/(r*r);
		}
	}
	// drag toward the wind velocity: applied once, whatever the number of attractors
	// (the original single-attractor form was k1*m*d/r^2 - k2*(v - wind_velocity))
	forces -= wind_coefficient*(p->get_velocity() - wind_velocity);

	return forces;
}


// calculates distance between two points
float ParticleUtils::dist(const gmtl::Point3f &point1, const gmtl::Point3f &point2){
      return sqrt( pow(point1[0]-point2[0], 2) + pow(point1[1]-point2[1], 2) + pow(point1[2]-point2[2], 2) );
}

int ParticleUtils::get_new_emitter(){
	if(emitter_stack->is_empty()){
		cerr << "[Error] ParticleUtils::get_new_emitter(): this->emitter_stack->is_empty() == true, No emitters defined!\n";
		return 0;
	}	
	if(current_emitter < emitter_stack->get_count()){
		return ++current_emitter;
	}
	else{
		return current_emitter = 1;
	}
}

// Pseudo-Gaussian pseudo-random generator
// by Christoph Borst - Tuesday, 14 November 2006, 07:48 PM
// Originally by Donald H. House.
// Here's a random-number function that takes a mean and standard deviation.
float ParticleUtils::fastgauss(const float &mean, const float &std){
	#define RESOLUTION 2500
	static float lookup[RESOLUTION+1];

	#define itblmax    20    
	/* length - 1 of table describing F inverse */
	#define didu    40.0    
	/* time_step_delta table position / time_step_delta ind. variable           itblmax / 0.5 */

	static float tbl[] =
	{0.00000E+00, 6.27500E-02, 1.25641E-01, 1.89000E-01,
	2.53333E-01, 3.18684E-01, 3.85405E-01, 4.53889E-01,
	5.24412E-01, 5.97647E-01, 6.74375E-01, 7.55333E-01,
	8.41482E-01, 9.34615E-01, 1.03652E+00, 1.15048E+00,
	1.28167E+00, 1.43933E+00, 1.64500E+00, 1.96000E+00,
	3.87000E+00};

  	static int hereb4;
  
	float u, di, time_step_delta, result;
	int i, index, minus = 1;

	if(!hereb4){
		for (i = 0; i <= RESOLUTION; i++){
			if ((u = i/(float)RESOLUTION) > 0.5){
				minus = 0;
				u -= 0.5;
			}

			/* interpolate gaussian random number using table */

			index = (int)(di = (didu * u));
			di -= (float)index;
			time_step_delta =  tbl[index] + (tbl[index + 1] - tbl[index]) * di;
			lookup[i] = (minus ? -time_step_delta : time_step_delta);
		}

		srand(time(NULL));
		hereb4 = 1;
	}

	i = rand()/(RAND_MAX/RESOLUTION)+1;
	if (i > RESOLUTION)
		i = RESOLUTION;
	return(mean + std * lookup[i]);
}
