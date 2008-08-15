#ifndef OBJECT_NODE_H
#define OBJECT_NODE_H

#include <gmtl/Sphere.h>

struct object_node{
	gmtl::Spheref s;
	float mass;
	object_node * next;
};

#endif
