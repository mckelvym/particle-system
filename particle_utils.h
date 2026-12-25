#ifndef PARTICLE_UTILS_H
#define PARTICLE_UTILS_H

#include "object_stack.h"
#include "particle.h"
#include "bezier_path.h"
#include <string>
#include <gmtl/Vec.h>
#include <gmtl/VecOps.h>
#include <gmtl/Point.h>
#include <pthread.h>

class ParticleUtils{
	public:
		/***	Constructors		***/
		
		~ParticleUtils();
		ParticleUtils();
		ParticleUtils(const int &num_particles);
		ParticleUtils(const int &window_width, const int &window_height);
		ParticleUtils(const int &num_particles, const int &window_width, const int &window_height);
		
		/***	Public Methods		***/
		void		display();
		void		idle();
		void		mouse(const int &button, const int &state, const int &x, const int &y);
		void		motion(const int &x, const int &y);
		void		key(unsigned char key, const int &x, const int &y);
		void		special_key(int key, const int &x, const int &y);
		void		reshape(const int &w, const int &h);
		void		resize(const int &num_particles);
		void		initialize(int window_id);
		int		get_particle_count();
		Particle*	get_particle(int index);
		ObjectStack*	get_attractor_stack();
		void		set_attractor_stack(ObjectStack * &attractor_stack);
		ObjectStack*	get_emitter_stack();
		void		set_emitter_stack(ObjectStack * &emitter_stack);
		ObjectStack*	get_sphere_stack();
		void		set_sphere_stack(ObjectStack * &sphere_stack);
		void		set_max_range(float range);
		float		get_max_range();
		void 		set_ejection_strength(float strength);
		float 		get_ejection_strength();
		void 		set_timeToLive_min(float ttlmin);
		float 		get_timeToLive_min();
		void 		set_timeToLive_delta(float ttldelta);
		float 		get_timeToLive_delta();
		float 		get_timeToLive_max();
		void 		set_time_step(float time_step);
		float 		get_time_step();
		void 		set_bounce_coefficient(float bounce);
		float 		get_bounce_coefficient();
		void 		set_wind_coefficient(float k2);
		float 		get_wind_coefficient();
		void		set_wind_velocity(gmtl::Vec3f w);
		gmtl::Vec3f	get_wind_velocity();
		int		get_window_id();
		void		set_window_id(int window_id);
		int		get_window_width();
		void		set_window_width(int window_width);
		int		get_window_height();
		void		set_window_height(int window_height);
		void		pause();
		void		resume();
		bool		paused();
		void		toggle_objects();
		gmtl::Point3f	get_particle_color_front();
		void		set_particle_color_front(const gmtl::Point3f &c);
		gmtl::Point3f	get_particle_color_back();
		void		set_particle_color_back(const gmtl::Point3f &c);
		gmtl::Point3f	get_attractor_color();
		void		set_attractor_color(const gmtl::Point3f &c);
		gmtl::Point3f	get_sphere_color();
		void		set_sphere_color(const gmtl::Point3f &c);
		
		pthread_mutex_t*	get_objects_mutex();
		void		set_bezier_file(const char * filename);
		bool		start_bezier();
		void		stop_bezier();

		void		update();
		
	private:	
		/***	Private Methods		***/
		
		void		set_defaults();
		void		update_bezier();
		void		draw_bezier();
		void		draw();
		void 		initialize(Particle * &particle);
		void 		update(Particle * &particle);
		void		checkObjects(Particle * &particle);
		gmtl::Vec3f	force(Particle * &p);
		float 		dist(const gmtl::Point3f &point1, const gmtl::Point3f &point2);
		int		get_new_emitter();
		float		fastgauss(const float &mean, const float &std);
		void		apply_click_mode(const int &x, const int &y);
		void		set_click_mode(char mode);
		const char*	get_click_mode_name();
		bool		screen_to_world(const int &x, const int &y, gmtl::Point3f &point);
		float		screen_fraction_x(const int &x);
		float		screen_fraction_y(const int &y);
		int		get_nearest(ObjectStack * stack, const gmtl::Point3f &point, bool to_surface);
		void		move_nearest(ObjectStack * stack, const gmtl::Point3f &point, float new_radius, float new_mass, const char * name);
		void		resize_nearest(ObjectStack * stack, const gmtl::Point3f &point, float min_radius, const char * name);
		/*** 	Private Data Members	***/
		
		Particle 	**particle_array;
		ObjectStack	*attractor_stack;
		ObjectStack	*emitter_stack;
		ObjectStack	*sphere_stack;
		int 		particle_count;
		float 		particle_ejection_strength;
		float		particle_ttl_min;
		float 		particle_ttl_delta;
		float		particle_mass_min;
		float 		particle_mass_delta;
		float 		time_step_delta;
		float		bounce_coefficient;
		float		wind_coefficient;
		gmtl::Vec3f 	wind_velocity;
		float		max_range;	
		int		current_emitter;
		int		window_id;
		int		window_width;
		int		window_height;
		bool		is_paused;
		bool		draw_orientation;
		bool		draw_objects;	
		gmtl::Point3f	particle_color_front;
		gmtl::Point3f	particle_color_back;
		float		color_speed;	// a particle at this speed or faster has the front color
		gmtl::Point3f	attractor_color;
		gmtl::Point3f	sphere_color;
		pthread_mutex_t	objects_mutex;	// guards the three object stacks against the animation threads
		char		click_mode;	// the command that a left click does (see key())
		bool		left_button_down;
		BezierPath	bezier;			// keyframes for the Bezier animation (see params.txt)
		std::string	bezier_file;
		bool		use_bezier;		// move the newest emitter and attractor on the curve
		bool		show_bezier;		// draw the keyframes and the curve
		float		bezier_position;	// position on the curve (see BezierPath)
		float		bezier_speed;		// increase of bezier_position for each update
		float		view_yaw;		// camera orbit around the y axis, degrees (arrow keys)
		float		view_pitch;		// camera orbit around the x axis, degrees, -90 to 90
		bool		have_view;		// view_* matrices are set (after the first display())
		double		view_modelview[16];	// matrices of the last display(), for screen_to_world()
		double		view_projection[16];
		int		view_viewport[4];
};

#endif



