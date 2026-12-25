#ifndef GLUT_INTERFACE_H
#define GLUT_INTERFACE_H

#include "particle_utils.h"

class GlutInterface{
	friend class GluiTools;

	public:
		/***	Constructors		***/		
		~GlutInterface();
		GlutInterface(int argc, char **args, ParticleUtils * particle_system);		

		/***	Public Methods		***/
		void		initialize(int &window_id);
		void		register_callbacks();
		void		start();
		int		get_window_id();
		void		disable_control();
		
	private:	
		/***	Private Methods		***/
		static void	display();	
		static void	reshape(int x, int y);
		static void	mouse(int button, int state, int x, int y);
		static void	motion(int x, int y);
		static void	key(unsigned char key, int x, int y);
		static void	special(int key, int x, int y);
		static void	idle();
		
		/*** 	Private Data Members	***/
		int		window_id;
		bool		disabled_control;
};

#endif

