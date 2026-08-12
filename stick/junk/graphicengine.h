#ifndef _graphicengine_
#define _graphicengine_

#include "character.h"


class graphicengine
{
	public:
		graphicengine()
		{}

		//possibly some initialization

		//potentially move some of the OpenGL functions into here
			//GLPrint, etc.

		drawplayer(character*);

		drawline(pointline*);

		drawcircle(pointcircle*);
};

#endif