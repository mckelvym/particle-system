#ifndef OBJECT_THREAD_H
#define OBJECT_THREAD_H

#include "particle_utils.h"
#include <pthread.h>

struct ObjectThreadPacket{
	ObjectStack	*object_stack;
	char		*stack_description;
	float		max_range;
	float		min_radius;
	float		delta_radius;
	float		min_mass;
	float		delta_mass;
	int		min_sleep;
	int		delta_sleep;
};

class ObjectThread{

	friend void* start_daemon(void *data);

	public:
		/***	Constructors		***/

		~ObjectThread();
		ObjectThread(ObjectStack * object_stack, char * stack_description);

		/***	Public Methods		***/
		void		set_packet(float max_range,
					float min_radius, float delta_radius,
					float min_mass, float delta_mass,
					int min_sleep, int delta_sleep);

		void		start();

	private:
		/***	Private Methods		***/

		/*** 	Private Data Members	***/
		pthread_mutex_t		mutex;
		ObjectThreadPacket	*object_thread_packet;
		bool			started;
};

#endif



