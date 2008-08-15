#ifndef OBJECT_STACK_H
#define OBJECT_STACK_H

#include "object_node.h"
#include <gmtl/Sphere.h>

class ObjectStack{
	public:
		~ObjectStack();
		ObjectStack();
		bool		is_empty();
		int		get_count();
		void		pop();
		void		delete_at(int index);
		void		add(object_node);
		void		add(gmtl::Spheref);
		void		add(gmtl::Spheref, float mass);
		void		add(float ctr_x, float ctr_y, float ctr_z);
		void		add(float ctr_x, float ctr_y, float ctr_z, float radius);
		void		add(float ctr_x, float ctr_y, float ctr_z, float radius, float mass);
		object_node	get_top();
		gmtl::Spheref	get_top_sphere();
		float		get_top_mass();
		object_node&	get_at(int index);
		gmtl::Spheref	get_sphere_at(int index);
		float		get_mass_at(int index);
		void		set_at(int index, gmtl::Spheref);
		void		set_at(int index, gmtl::Spheref, float mass);
		void		set_at(int index, float ctr_x, float ctr_y, float ctr_z, float radius);
		void		set_at(int index, float ctr_x, float ctr_y, float ctr_z, float radius, float mass);
		void		print();
		
	private:
		int		count;
		object_node	*top;	
};

#endif

