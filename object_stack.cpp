#include "object_stack.h"
#include <gmtl/Point.h>
#include <iostream>
#include <cassert>

using namespace std;

ObjectStack::~ObjectStack(){
	object_node * temp;
	while(top != NULL){
		temp = top;
		top = top->next;
		delete temp;
	}
}

ObjectStack::ObjectStack(){
	count = 0;
	top = NULL;
}		
		
bool ObjectStack::is_empty(){
	return (top == NULL);
}

int ObjectStack::get_count(){
	return count;
}

void ObjectStack::pop(){
	if(top != NULL){
		object_node * temp;
		temp = top;
		top = top->next;
		count--;
		delete temp;	
	}
}

void ObjectStack::delete_at(int index){
	if(index < count && index >= 0){
		object_node * temp = top;
		if(index == 0){
			top = top->next;
			count--;
			delete temp;
			return;
		}
		
		// walk to the node just before index, then unlink the node at index
		for(int i = 0; i < (index - 1); i++)
			temp = temp->next;
		object_node * temp2 = temp->next;
		temp->next = temp2->next;
		count--;
		delete temp2;
		return;
	}
	cerr << "[Warning] ObjectStack::delete_at(index): Expression (index < count && index >= 0) evaluated to false.\n";
}

void ObjectStack::add(object_node o){
	object_node * temp = new object_node(o);
	temp->next = top;
	top = temp;
	
	count++;
}

void ObjectStack::add(gmtl::Spheref s){
	object_node * temp = new object_node;
	temp->s = s;
	temp->mass = 0.0;
	temp->next = top;
	top = temp;
	temp = NULL;
	
	count++;
}

void ObjectStack::add(gmtl::Spheref s, float mass){
	object_node * temp = new object_node;
	temp->s = s;
	temp->mass = mass;
	temp->next = top;
	top = temp;
	temp = NULL;
	
	count++;
}

void ObjectStack::add(float ctr_x, float ctr_y, float ctr_z){
	object_node * temp = new object_node;
	gmtl::Point3f temp_p(ctr_x, ctr_y, ctr_z);
	gmtl::Spheref temp_s(temp_p, 0.0);
	
	temp->s = temp_s;
	temp->mass = 0.0;
	temp->next = top;
	top = temp;
	temp = NULL;
	
	count++;
}

void ObjectStack::add(float ctr_x, float ctr_y, float ctr_z, float radius){
	object_node * temp = new object_node;
	gmtl::Point3f temp_p(ctr_x, ctr_y, ctr_z);
	gmtl::Spheref temp_s(temp_p, radius);
	
	temp->s = temp_s;
	temp->mass = 0.0;
	temp->next = top;
	top = temp;
	temp = NULL;
	
	count++;
}

void ObjectStack::add(float ctr_x, float ctr_y, float ctr_z, float radius, float mass){
	object_node * temp = new object_node;
	gmtl::Point3f temp_p(ctr_x, ctr_y, ctr_z);
	gmtl::Spheref temp_s(temp_p, radius);
	
	temp->s = temp_s;
	temp->mass = mass;
	temp->next = top;
	top = temp;
	temp = NULL;
	
	count++;
}

object_node ObjectStack::get_top(){
	assert(top != NULL);
	return *top;
}

gmtl::Spheref ObjectStack::get_top_sphere(){
	assert(top != NULL);
	return top->s;
}

float ObjectStack::get_top_mass(){
	assert(top != NULL);
	return top->mass;
}

object_node& ObjectStack::get_at(int index){
	assert(index < count);
	assert(index >= 0);
	
	object_node * temp;
	temp = top;
	for(int i = 0; i < index; i++){
		temp = temp->next;
	}	
	return *temp;	
}

gmtl::Spheref ObjectStack::get_sphere_at(int index){
	assert(index >= 0);
	
	if(index >= count){
		return gmtl::Spheref(gmtl::Point3f(0.0, 0.0, 0.0), 0.0);
	}
	
	object_node * temp;
	temp = top;
	for(int i = 0; i < index; i++){
		temp = temp->next;
	}	
	return temp->s;	
}

float ObjectStack::get_mass_at(int index){
	assert(index < count);
	assert(index >= 0);
	
	object_node * temp;
	temp = top;
	for(int i = 0; i < index; i++){
		temp = temp->next;
	}	
	return temp->mass;	
}

void ObjectStack::set_at(int index, gmtl::Spheref s){
	assert(index < count);
	assert(index >= 0);
	
	object_node * temp;
	temp = top;
	for(int i = 0; i < index; i++){
		temp = temp->next;
	}
	temp->s = s;
	temp->mass = 0.0;
	temp = NULL;
}

void ObjectStack::set_at(int index, gmtl::Spheref s, float mass){
	assert(index < count);
	assert(index >= 0);
	
	object_node * temp;
	temp = top;
	for(int i = 0; i < index; i++){
		temp = temp->next;
	}
	temp->s = s;
	temp->mass = mass;
	temp = NULL;
}
		
void ObjectStack::set_at(int index, float ctr_x, float ctr_y, float ctr_z, float radius){
	assert(index < count);
	assert(index >= 0);
	
	object_node * temp;
	temp = top;
	for(int i = 0; i < index; i++){
		temp = temp->next;
	}
	gmtl::Point3f temp_p(ctr_x, ctr_y, ctr_z);
	gmtl::Spheref temp_s(temp_p, radius);
	temp->s = temp_s;
	temp->mass = 0.0;
	temp = NULL;
}

void ObjectStack::set_at(int index, float ctr_x, float ctr_y, float ctr_z, float radius, float mass){
	assert(index < count);
	assert(index >= 0);
	
	object_node * temp;
	temp = top;
	for(int i = 0; i < index; i++){
		temp = temp->next;
	}
	gmtl::Point3f temp_p(ctr_x, ctr_y, ctr_z);
	gmtl::Spheref temp_s(temp_p, radius);
	temp->s = temp_s;
	temp->mass = mass;
	temp = NULL;
}

void ObjectStack::print(){
	object_node * tmp = top;
	for(int i = 0; i < count; i++){
		cout << "Obj" << (i+1) << ": Ctr(" << tmp->s.mCenter[0] << "," << tmp->s.mCenter[1] << "," << tmp->s.mCenter[2] << ") r(" << tmp->s.mRadius << ") m(" << tmp->mass << ")\n";
		tmp = tmp->next;
	}
	tmp = NULL;
}
		


