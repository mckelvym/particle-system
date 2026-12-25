#ifndef GLUI_TOOLS_H
#define GLUI_TOOLS_H

#include "glut_interface.h"
#include <GL/glui.h>

class GluiTools{
	public:
		/***	Constructors		***/		

		~GluiTools();

		// creates a detached window
		GluiTools(GlutInterface * glut_interface);
		
		/***	Public Methods		***/
		void		initialize(int window_id, bool is_detached);
		void		register_callbacks();
		void		start();
		
	private:	
		/***	Private Methods		***/
		void		add_elements();
		void		animate();
		
		/*** 	Private Data Members	***/
		int		window_id;
		bool		detached_window;
		bool		animated;
		GLUI		*glui;
		GlutInterface	*glut_interface;
};

#endif

