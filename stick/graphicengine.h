#ifndef _graphicengine_
#define _graphicengine_

#include "character.h"

struct pointline {
	double x1;
	double y1; 
	double x2;
	double y2; };

struct pointcircle {
	double r;
	double x;
	double y; };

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