#include "object_thread.h"
#include <iostream>
#include <cassert>
#include <cstdlib>
#include <ctime>

using namespace std;

// sleeps for the given number of microseconds (usleep is not required to accept >= 1 second)
static void sleep_microseconds(long microseconds){
	struct timespec ts;
	ts.tv_sec = microseconds / 1000000;
	ts.tv_nsec = (microseconds % 1000000) * 1000;
	nanosleep(&ts, NULL);
}

void* start_daemon(void *data){
	ObjectThreadPacket * obj = (ObjectThreadPacket *) data;
	
	cout << "Started \"" << obj->stack_description << "\" thread.\n";

	while(true) {
		// replace the oldest object with a new, randomly placed one
		pthread_mutex_lock(obj->mutex);
		if(!obj->object_stack->is_empty())
			obj->object_stack->delete_at(obj->object_stack->get_count()-1);
		obj->object_stack->add(
			(rand()/(float)RAND_MAX)*(obj->max_range*2)-obj->max_range,
			(rand()/(float)RAND_MAX)*(obj->max_range*2)-obj->max_range,
			0.0,
			(rand()/(float)RAND_MAX)*(obj->delta_radius)+obj->min_radius,
			(rand()/(float)RAND_MAX)*(obj->delta_mass)+obj->min_mass);
		pthread_mutex_unlock(obj->mutex);
			
		sleep_microseconds((long)((rand()/(float)RAND_MAX)*(obj->delta_sleep)) + obj->min_sleep);
	}
	
	pthread_exit(NULL);
}

ObjectThread::~ObjectThread(){
	delete object_thread_packet;
}

ObjectThread::ObjectThread(ObjectStack * object_stack, pthread_mutex_t * mutex, const char * stack_description){
	object_thread_packet = new ObjectThreadPacket;
	object_thread_packet->object_stack = object_stack;
	object_thread_packet->mutex = mutex;
	object_thread_packet->stack_description = stack_description;
	object_thread_packet->max_range = 25.0;
	object_thread_packet->min_radius = 0.2;
	object_thread_packet->delta_radius = 7.0;
	object_thread_packet->min_mass = 1.0;
	object_thread_packet->delta_mass = 14.0;
	object_thread_packet->min_sleep = 500000;
	object_thread_packet->delta_sleep = 1000000;
	started = false;
}

void ObjectThread::set_packet(float max_range,
	float min_radius, float delta_radius,
	float min_mass, float delta_mass,
	int min_sleep, int delta_sleep){
	assert(!started);
	object_thread_packet->max_range = max_range;
	object_thread_packet->min_radius = min_radius;
	object_thread_packet->delta_radius = delta_radius;
	object_thread_packet->min_mass = min_mass;
	object_thread_packet->delta_mass = delta_mass;
	object_thread_packet->min_sleep = min_sleep;
	object_thread_packet->delta_sleep = delta_sleep;	
}

void ObjectThread::start(){
	if(!started){
		started = true;
		pthread_t thread_id;
		pthread_create(&thread_id, NULL, start_daemon, (void *) object_thread_packet);
		pthread_detach(thread_id);
	}
}
