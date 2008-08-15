#ifndef PARTICLE_H
#define PARTICLE_H

#include <gmtl/Point.h>
#include <gmtl/Vec.h>

class Particle{
	public:
		~Particle();
		Particle();
		Particle(const float &x_position, const float &y_position, 
				const float &z_position, const float &x_velocity, 
				const float &y_velocity, const float &z_velocity, 
				const float &ttl, const float &mass);
		void		set_all(const float &x_position, const float &y_position, 
				const float &z_position, const float &x_velocity, 
				const float &y_velocity, const float &z_velocity, 
				const float &ttl, const float &mass);
		void 		set_position(const float &x_position, const float &y_position, const float &z_position);
		void 		set_position(const gmtl::Point3f &);
		void 		set_velocity(const float &x_velocity, const float &y_velocity, const float &z_velocity);
		void		set_velocity(const gmtl::Vec3f &);
		void 		set_timeToLive(const float &ttl);
		void		set_mass(const float &mass);
		bool		kill_by(const float &kill_amount);
		bool		is_alive();
		gmtl::Point3f 	get_position();
		gmtl::Vec3f	get_velocity();
		float		get_timeToLive();
		float		get_mass();
		float		get_x_pos();
		float		get_y_pos();
		float		get_z_pos();
		float		get_x_vel();
		float		get_y_vel();
		float		get_z_vel();
	private:
		gmtl::Point3f	* position;
		gmtl::Vec3f	* velocity;
		float		timeToLive;
		float		mass;
};

#endif

