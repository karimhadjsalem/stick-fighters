#ifndef _bodypart_
#define _bodypart_


#include <gl\glaux.h>
#include <math.h>


#define pi 3.1415926535897932384626433832795

class bodypart
{
	public:
		double weight;
		double area;
		double xpos1;
		double ypos1;
		double xpos2;
		double ypos2;
		double length;
		double xvel;
		double yvel;

		bodypart()
		{}

		void computelength() {
			length=sqrt((xpos2-xpos1)*(xpos2-xpos1)+(ypos2-ypos1)*(ypos2-ypos1)); }

		void setlength(double definelength) {
			length=definelength; }
};

class rbpart:public bodypart
{
	public:
		double radius;
//		GLUquadricObj *quadric;

		rbpart():bodypart()
		{
//			quadratic=gluNewQuadric();
//			gluQuadricNormals(quadratic, GLU_SMOOTH);
//			gluQuadricTexture(quadratic, GL_TRUE);
		}

		~rbpart()
		{
//			gluDeleteQuadric(quadratic);
		}

		bool computeradius()
		{
			if ((area/pi)<0)
				return false;

			radius=sqrt(area/pi);
			return true;
		}

		bool computearea()
		{
			area=pi*radius*radius;
			return true;
		}
};

class sbpart:public bodypart
{
	public:
		double width;

		sbpart():bodypart()
		{}

		bool computewidth()
		{
			if (sqrt((xpos1-xpos2)*(xpos1-xpos2)+(ypos1-ypos2)*(ypos1-ypos2))!=0)
			{
				width=1.5*weight/sqrt((xpos1-xpos2)*(xpos1-xpos2)+(ypos1-ypos2)*(ypos1-ypos2));
				if (width>3.0)
					width=3.0;
				return true;
			}
			return false;
		}

		double getxlength()
		{
			return (xpos1+xpos2);
		}
};

class tbpart:public sbpart
{
	public:
		double xpos3;
		double ypos3;

		tbpart():sbpart()
		{}
};

#endif