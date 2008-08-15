#include "particle.h"
#include <iostream>
#include <cassert>

using namespace std;

// release memory held by position pointer and velocity pointer
Particle::~Particle(){
	delete position;
	delete velocity;
}

// create a particle with default values
Particle::Particle(){
	position = (new gmtl::Point3f(0,0,0));
	velocity = (new gmtl::Vec3f(0,0,0));
	timeToLive = 0.0;
	mass = 0.0;
}

// create a particle with user specified values
// of position, velocity, time to live, and mass
Particle::Particle(const float &x_position, const float &y_position, const float &z_position, const float &x_velocity, const float &y_velocity, const float &z_velocity, const float &ttl, const float &mass){
	position = (new gmtl::Point3f(x_position, y_position, z_position));
	velocity = (new gmtl::Vec3f(x_velocity, y_velocity, z_velocity));
	timeToLive = ttl;
	this->mass = mass;
}

void Particle::set_all(const float &x_position, const float &y_position, const float &z_position, const float &x_velocity, const float &y_velocity, const float &z_velocity, const float &ttl, const float &mass){
	(*position)[0] = x_position;
	(*position)[1] = y_position;
	(*position)[2] = z_position;
	(*velocity)[0] = x_velocity;
	(*velocity)[1] = y_velocity;
	(*velocity)[2] = z_velocity;
	timeToLive = ttl;
	this->mass = mass;
}

// set position of particle
void Particle::set_position(const float &x_position, const float &y_position, const float &z_position){
	(*position)[0] = x_position;
	(*position)[1] = y_position;
	(*position)[2] = z_position;
}

// set position of particle
void Particle::set_position(const gmtl::Point3f &pos){
	(*position)[0] = pos[0];
	(*position)[1] = pos[1];
	(*position)[2] = pos[2];
}

// set velocity of particle
void Particle::set_velocity(const float &x_velocity, const float &y_velocity, const float &z_velocity){
	(*velocity)[0] = x_velocity;
	(*velocity)[1] = y_velocity;
	(*velocity)[2] = z_velocity;
}

// set velocity of particle
void Particle::set_velocity(const gmtl::Vec3f &vel){
	(*velocity)[0] = vel[0];
	(*velocity)[1] = vel[1];
	(*velocity)[2] = vel[2];
}

// set the time to live of the particle
void Particle::set_timeToLive(const float &ttl){
	assert (ttl >= 0.0);
	timeToLive = ttl;
}

// set the mass of the particle
void Particle::set_mass(const float &mass){
	this->mass = mass;
}

// decrements timeToLive by kill_amount
// returns true if particle is still "alive" and false if not.
bool Particle::kill_by(const float &kill_amount){
	if((timeToLive - kill_amount) > 0.0){
		timeToLive -= kill_amount;
		return true;
	}
	timeToLive = 0.0;
	return false;
}

// returns true if particle is still "alive" and false if not.
bool Particle::is_alive(){
	if(timeToLive > 0.0)
		return true;
	return false;
}

// gets position of the particle
gmtl::Point3f Particle::get_position(){
	return *position;
}

// gets velocity of the particle
gmtl::Vec3f Particle::get_velocity(){
	return *velocity;
}

// gets the time to live of the particle
float Particle::get_timeToLive(){
	return timeToLive;
}

// gets the mass of the particle
float Particle::get_mass(){
	return mass;
}

// gets the x component of this particle's position
float Particle::get_x_pos(){
	return (*position)[0];
}

// gets the y component of this particle's position
float Particle::get_y_pos(){
	return (*position)[1];
}

// gets the z component of this particle's position
float Particle::get_z_pos(){
	return (*position)[2];
}

// gets the x component of this particle's velocity
float Particle::get_x_vel(){
	return (*velocity)[0];
}

// gets the y component of this particle's velocity
float Particle::get_y_vel(){
	return (*velocity)[1];
}

// gets the z component of this particle's velocity
float Particle::get_z_vel(){
	return (*velocity)[2];
}

