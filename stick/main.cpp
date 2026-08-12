
#include <windows.h>		// Header File For Windows
#include <math.h>			// Header File For Windows Math Library
#include <stdio.h>			// Header File For Standard Input/Output
#include <gl\gl.h>			// Header File For The OpenGL32 Library
#include <gl\glu.h>			// Header File For The GLu32 Library
#include <gl\glaux.h>		// Header File For The Glaux Library
#include <stdarg.h>			// Header File For Variable Argument Routines
#include <string>
#include <fstream>
#include <string>
#include "ARB_multisample.h"
#include "engine.h"
#include "cPerformanceTimer.h"
//#include "array.h"
using namespace std;

GLuint	base;							// Base Display List For The Font Set
GLfloat	cnt1;							// 1st Counter Used To Move Text & For Coloring
GLfloat	cnt2;							// 2nd Counter Used To Move Text & For Coloring

HDC			hDC=NULL;		// Private GDI Device Context
HGLRC		hRC=NULL;		// Permanent Rendering Context
HWND		hWnd=NULL;		// Holds Our Window Handle
HINSTANCE	hInstance;		// Holds The Instance Of The Application

bool	keys[256];			// Array Used For The Keyboard Routine
bool	active=TRUE;		// Window Active Flag Set To TRUE By Default
bool	fullscreen=TRUE;	// Fullscreen Flag Set To Fullscreen Mode By Default
int		count, menu;		// Holds postion of which sub-menu, and menu item
int	init;					// Bool to tell if fuction has already been run
bool antialias;

engine gameeng;
vector<GLUquadricObj *>quadratics;

vector<pointline> flines;
vector<pointcircle> fcircles;

vector<pointline> blines;
vector<pointcircle> bcircles;

character mcritter;
vector<character> ocritters;

cPerformanceTimer timer(true);

LRESULT	CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);	// Declaration For WndProc

GLuint	texture[80];			// Storage For Textures
GLuint	loop;					// Generic Loop Variable

double ysize;
double xsize;

string map_file="map.txt";
int renum_press(int temp_val){
	if ((temp_val >= 33) && (temp_val <= 58)){ //letters A-Z
		return (temp_val + 32);
	}
	else if ((temp_val >= 59) && (temp_val <= 68)){ //#'s 0-9
		return (temp_val - 11);
	}
	else if (temp_val == 69){ //tab
		return (temp_val - 60);
	}
	else if (temp_val == 71){ //shift
		return (temp_val - 57);
	}
	else if (temp_val == 74){ //space
		return (temp_val - 42);
	}
	else return 0;
}
void parse(string mapname)
{
	string tmp;
	int playerflag;
	bool fbground = true;
	string sztmp;

	ifstream input;
	input.open(mapname.c_str());

	if (input.fail())
		return;

	getline(input,tmp);

	for(int i = 0; tmp[i] != ' ';i++)
		sztmp += tmp[i];
	
	xsize = atof(sztmp.c_str());
	i++;
	sztmp = "";

	for(; i < tmp.size();i++)
		sztmp += tmp[i];
	
	ysize = atof(sztmp.c_str());

	getline(input,tmp);
	getline(input,tmp);

	if (tmp[0]=='0')
		playerflag=0;
	else
		playerflag=1;
	getline(input,tmp);
	
	//foreground
	while (1)
	{
		getline(input,tmp);

		if (tmp[0]=='1')
		{
			pointline tmpline ;
			string tmp2;
			int i=2;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmp2="";
			i++;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];
			
			tmpline.x1=atof(tmp2.c_str());
			tmp2="";
			
			i++;
						
			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.y1= atof(tmp2.c_str());
			tmp2="";

			//if (tmpline.y1>yhigh)
			//	yhigh=tmpline.y1;
			
			i++;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.x2= atof(tmp2.c_str());
			tmp2="";

			for (;i<tmp.size();i++)
				tmp2+=tmp[i];

			tmpline.y2= atof(tmp2.c_str());

			//if (tmpline.y2>yhigh)
			//	yhigh=tmpline.y2;


			if(fbground)
				flines.push_back(tmpline);
			else
				blines.push_back(tmpline);
		}

		if (tmp[0]=='2')
		{
			pointline tmpline;
			string tmp2;
			int i=2;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmp2="";

			i++;
			
			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.x1=atof(tmp2.c_str());
			tmp2="";

			i++;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.y1=atof(tmp2.c_str());
			tmp2="";

		//	if (tmpline.y1>yhigh)
		//		yhigh=tmpline.y1;
			
			i++;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.x2=atof(tmp2.c_str());
			tmp2="";

			for (;i<tmp.size();i++)
				tmp2+=tmp[i];

			tmpline.y2=atof(tmp2.c_str());

		
	//		if (tmpline.y2>yhigh)
	//			yhigh=tmpline.y2;
			
			pointline l1, l2, l3, l4;
/*ATTEMPT TO FIX THE BOX COLLISION PROBLEM-JOSH CHANGED- THE COMMENTED OUT STUFF IS THE ORIGINAL*/
			l1.x1 = tmpline.x2;
			l1.y1 = tmpline.y2;
			l1.x2 = tmpline.x2;
			l1.y2 = tmpline.y1;

			l2.x1 = tmpline.x1;
			l2.y1 = tmpline.y2;
			l2.x2 = tmpline.x2;
			l2.y2 = tmpline.y2;
			
			l3.x1 = tmpline.x1;
			l3.y1 = tmpline.y2;
			l3.x2 = tmpline.x1;
			l3.y2 = tmpline.y1;
			
			l4.x1 = tmpline.x2;
			l4.y1 = tmpline.y1;
			l4.x2 = tmpline.x1;
			l4.y2 = tmpline.y1;

			if(fbground)
			{
				flines.push_back(l1);
				flines.push_back(l2);
				flines.push_back(l3);
				flines.push_back(l4);
			}
			else
			{
				blines.push_back(l1);
				blines.push_back(l2);
				blines.push_back(l3);
				blines.push_back(l4);
			}
		}
		if (tmp[0]=='3')
		{
			pointcircle tmpcircle;
			string tmp2;
			int i=2;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmp2="";

			i++;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpcircle.x= atof(tmp2.c_str());
			tmp2="";
			
			i++;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpcircle.y= atof(tmp2.c_str());
			tmp2="";
			
			for (;i<tmp.size();i++)
				tmp2+=tmp[i];

			tmpcircle.r=atof(tmp2.c_str());

	//		if (tmpcircle.y+tmpcircle.r>yhigh)
	//			yhigh=tmpcircle.y+tmpcircle.r;
			
			
			if(fbground)
				fcircles.push_back(tmpcircle);
			else
				bcircles.push_back(tmpcircle);
		}

		if (tmp[0]=='*' && fbground)
			fbground = false;
		else if(tmp[0]=='*' && fbground == false)
			break;
	}

	//background
/*	while (!input.eof())
	{
		getline(input,tmp);

		if (tmp[0]=='1')
		{
			pointline tmpline;
			string tmp2;
			int i=3;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.x1=atof(tmp2.c_str());
			tmp2="";

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.y1=atof(tmp2.c_str());
			tmp2="";

			if (tmpline.y1>yhigh)
				yhigh=tmpline.y1;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.x2=atof(tmp2.c_str());
			tmp2="";

			for (;i<tmp.size();i++)
				tmp2+=tmp[i];

			tmpline.y2=atof(tmp2.c_str());

			if (tmpline.y2>yhigh)
				yhigh=tmpline.y2;

			blines.push_back(tmpline);
		}

		if (tmp[0]=='2')
		{
			pointline tmpline;
			string tmp2;
			int i=3;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.x1=atof(tmp2.c_str());
			tmp2="";

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.y1=atof(tmp2.c_str());
			tmp2="";

			if (tmpline.y1>yhigh)
				yhigh=tmpline.y1;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpline.x2=atof(tmp2.c_str());
			tmp2="";

			for (;i<tmp.size();i++)
				tmp2+=tmp[i];

			tmpline.y2=atof(tmp2.c_str());

			if (tmpline.y2>yhigh)
				yhigh=tmpline.y2;

			pointline l1,l2,l3,l4;

			l1.x1=tmpline.x1;
			l1.y1=tmpline.y1;
			l1.x2=tmpline.x2;
			l1.y2=tmpline.y1;

			l2.x1=tmpline.x2;
			l2.y1=tmpline.y1;
			l2.x2=tmpline.x2;
			l2.y2=tmpline.y2;
			
			l3.x1=tmpline.x1;
			l3.y1=tmpline.y2;
			l3.x2=tmpline.x2;
			l3.y2=tmpline.y2;

			l4.x1=tmpline.x1;
			l4.y1=tmpline.y1;
			l4.x2=tmpline.x1;
			l4.y2=tmpline.y2;

			blines.push_back(l4);
			blines.push_back(l1);
			blines.push_back(l3);
			blines.push_back(l2);
		}

		if (tmp[0]=='3')
		{
			pointcircle tmpcircle;
			string tmp2;
			int i=3;

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpcircle.x=atof(tmp2.c_str());
			tmp2="";

			for (;i<tmp.size() && tmp[i]!=' ';i++)
				tmp2+=tmp[i];

			tmpcircle.y=atof(tmp2.c_str());
			tmp2="";

			for (;i<tmp.size();i++)
				tmp2+=tmp[i];

			tmpcircle.r=atof(tmp2.c_str());

			if (tmpcircle.y+tmpcircle.r>yhigh)
				yhigh=tmpcircle.y+tmpcircle.r;

			bcircles.push_back(tmpcircle);
		}

		if (tmp[0]=='*')
			break;
	}
*/
	//players
	//must load maps differently for multi and single player
	//TODO: sandro and rob need to find a way to delegate player start locations for mutli-player
	
	if (playerflag == 0)
	{
		while (1)
		{
			getline(input,tmp);

			if (tmp[0] == '1')
			{
				string tmp2;
				int i=2;

				for (;i<tmp.size() && tmp[i]!=' ';i++)
					tmp2+=tmp[i];

				if (tmp2=="0")
					mcritter.setweightupper();
				else if (tmp2=="1")
					mcritter.setweightbalanced();
				else
					mcritter.setweightlower();

				tmp2="";
				i++;

				
			//	UNCOMMENT THIS CODE WHEN A MAP IS MADE WITH THE NEW MAP EDITOR
				for (;i<tmp.size() && tmp[i]!=' ';i++)
						tmp2+=tmp[i];
				//skip this value, it only means something to the AI
				
				tmp2="";
				i++;


				for (;i<tmp.size() && tmp[i]!=' ';i++)
					tmp2+=tmp[i];

				mcritter.xcenter=atof(tmp2.c_str());
				tmp2="";

				for (;i<tmp.size();i++)
					tmp2+=tmp[i];

				mcritter.ycenter=atof(tmp2.c_str());

				//if (mcritter.ycenter>yhigh)
				//	yhigh=mcritter.ycenter;
			}
			if (tmp[0] == '0')
			{
					/*ERROR HERE STILL EXISTS WITH NEW MAP EDITOR,BUT CODE IS IN PLACE
					The xcenter and ycenter is messed up, its assigning the
					weight level of the body as the xcenter, and then the xcenter as the ycenter
					look at the normal player parsing to compare. But...fixing it seems to mess 
					things up bad, dont change it quite yet
					the correct version is directly below in the commented out area
				*/
				

					character tcritter;
					string tmp2;
					int i=2;

					for (;i<tmp.size() && tmp[i]!=' ';i++)
						tmp2+=tmp[i];

					if (tmp2=="0")
						tcritter.setweightupper();
					else if (tmp2=="1")
						tcritter.setweightbalanced();
					else
						tcritter.setweightlower();

					tmp2="";
					i++;

					for (;i<tmp.size() && tmp[i]!=' ';i++)
						tmp2+=tmp[i];
					
					if (tmp2=="0")
						tcritter.setailevel(1);
					else if (tmp2=="1")
						tcritter.setailevel(2);
					else
						tcritter.setailevel(1);


					tmp2="";
					i++;

					for (;i<tmp.size() && tmp[i]!=' ';i++)
						tmp2+=tmp[i];

					tcritter.xcenter=atof(tmp2.c_str());
					tmp2="";
					

					for (;i<tmp.size();i++)
						tmp2+=tmp[i];

					tcritter.ycenter=atof(tmp2.c_str());
					ocritters.push_back(tcritter);
				
			/*	string tmp2;
				character tcritter;
				int i=2;

				for (;i<tmp.size() && tmp[i]!=' ';i++)
					tmp2+=tmp[i];

				tcritter.xcenter=atof(tmp2.c_str());
				tmp2="";

				for (;i<tmp.size();i++)
					tmp2+=tmp[i];

				tcritter.ycenter=atof(tmp2.c_str());

				//if (tcritter.ycenter>yhigh)
				//	yhigh=tcritter.ycenter;				

				ocritters.push_back(tcritter);*/
			}
			if(tmp[0] == '*' || tmp[0] == ' ')
				break;
		}
	}
	else if (playerflag == 1)
	{}

	//post-processing of the y-coordinates
	/*yhigh+=2.0;

	for (int i=0;i<flines.size();i++)
	{
		flines[i].y1=abs(flines[i].y1-yhigh);
		flines[i].y2=abs(flines[i].y2-yhigh);
	}

	for (i=0;i<fcircles.size();i++)
		fcircles[i].y=abs(fcircles[i].y-yhigh);


	for (i=0;i<blines.size();i++)
	{
		blines[i].y1=abs(blines[i].y1-yhigh);
		blines[i].y2=abs(blines[i].y2-yhigh);
	}

	for (i=0;i<bcircles.size();i++)
		bcircles[i].y=abs(bcircles[i].y-yhigh);

	mcritter.ycenter=abs(mcritter.ycenter-yhigh);
*/
	for (i=0;i<ocritters.size();i++)
	{
//		ocritters[i].ycenter=abs(ocritters[i].ycenter-yhigh);
		ocritters[i].head.radius = 0.7f;
	
	}

	mcritter.head.radius = 0.7f;


	gameeng.initializeitems(&mcritter,&flines,&fcircles);
	gameeng.initializeai(&ocritters);
	
}

bool singleplayer()									
{

	if (antialias)
	{
		glEnable(GL_MULTISAMPLE_ARB);
		glEnable(GL_LINE_SMOOTH);
		glEnable(GL_BLEND);
	}

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	
	glLoadIdentity();
	glTranslatef(-mcritter.xcenter,-mcritter.ycenter,-50.0f);

	glBindTexture(GL_TEXTURE_2D, texture[32]);

	//Draw Background stuff
	for(int x = 0; x < blines.size(); x++)
	{
		glBegin (GL_LINES);
			glVertex3f(blines[x].x1,blines[x].y1,0.0f);
			glVertex3f(blines[x].x2,blines[x].y2,0.0f);
		glEnd();
	}
	for(x = 0; x < bcircles.size(); x++)
	{
		glTranslatef(bcircles[x].x,bcircles[x].y, 0.0f);
			gluDisk(quadratics[x],bcircles[x].r - 0.5f,bcircles[x].r,32,32);
		glTranslatef(-bcircles[x].x,-bcircles[x].y, 0.0f);
	}
	
	// draw "in game" stuff this will just take all of the objects
	// and draw them

	glBindTexture(GL_TEXTURE_2D, texture[79]);
	//First the main character
	//Draws the head
	glTranslatef(mcritter.head.xpos1,mcritter.head.ypos1,0.0f);
		gluDisk(quadratics[x++],mcritter.head.radius-0.1f,mcritter.head.radius+.01f,32,32);
	glTranslatef(-mcritter.head.xpos1,-mcritter.head.ypos1,0.0f);

	glLineWidth (mcritter.torso.width);	
	//Draws the lines for the body
	glBegin (GL_LINES);
		glVertex3f(mcritter.torso.xpos1, mcritter.torso.ypos1, 0.0f);
		glVertex3f(mcritter.torso.xpos2, mcritter.torso.ypos2, 0.0f);
	glEnd();

	glLineWidth (mcritter.luarm.width);
	glBegin (GL_LINES);
		glVertex3f(mcritter.luarm.xpos1, mcritter.luarm.ypos1, 0.0f);
		glVertex3f(mcritter.luarm.xpos2, mcritter.luarm.ypos2, 0.0f);
	glEnd ();

	glLineWidth (mcritter.llarm.width);
	glBegin (GL_LINES);
		glVertex3f(mcritter.llarm.xpos1, mcritter.llarm.ypos1, 0.0f);
		glVertex3f(mcritter.llarm.xpos2, mcritter.llarm.ypos2, 0.0f);
	glEnd ();

	glLineWidth (mcritter.ruarm.width);
	glBegin (GL_LINES);
		glVertex3f(mcritter.ruarm.xpos1, mcritter.ruarm.ypos1, 0.0f);
		glVertex3f(mcritter.ruarm.xpos2, mcritter.ruarm.ypos2, 0.0f);
	glEnd ();

	glLineWidth (mcritter.rlarm.width);
	glBegin (GL_LINES);
		glVertex3f(mcritter.rlarm.xpos1, mcritter.rlarm.ypos1, 0.0f);
		glVertex3f(mcritter.rlarm.xpos2, mcritter.rlarm.ypos2, 0.0f);
	glEnd ();

	glLineWidth (mcritter.luleg.width);
	glBegin (GL_LINES);
		glVertex3f(mcritter.luleg.xpos1, mcritter.luleg.ypos1, 0.0f);
		glVertex3f(mcritter.luleg.xpos2, mcritter.luleg.ypos2, 0.0f);
	glEnd ();

	glLineWidth (mcritter.llleg.width);
	glBegin (GL_LINES);
		glVertex3f(mcritter.llleg.xpos1, mcritter.llleg.ypos1, 0.0f);
		glVertex3f(mcritter.llleg.xpos2, mcritter.llleg.ypos2, 0.0f);
	glEnd ();

	glLineWidth (mcritter.ruleg.width);
	glBegin (GL_LINES);
		glVertex3f(mcritter.ruleg.xpos1, mcritter.ruleg.ypos1, 0.0f);
		glVertex3f(mcritter.ruleg.xpos2, mcritter.ruleg.ypos2, 0.0f);
	glEnd ();

	glLineWidth (mcritter.rlleg.width);
	glBegin (GL_LINES);
		glVertex3f(mcritter.rlleg.xpos1, mcritter.rlleg.ypos1, 0.0f);
		glVertex3f(mcritter.rlleg.xpos2, mcritter.rlleg.ypos2, 0.0f);
	glEnd ();
	
	int i = x;

	for(x = 0; x < ocritters.size(); x++)
	{
		//Draws the head
		glTranslatef(ocritters[x].head.xpos1,ocritters[x].head.ypos1,0.0f);
			gluDisk(quadratics[i+x],0.0f,ocritters[x].head.radius+.01f,32,32);
		glTranslatef(-ocritters[x].head.xpos1,-ocritters[x].head.ypos1,0.0f);
			
		//Draws the lines for the body
		glLineWidth (ocritters[x].torso.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].torso.xpos1, ocritters[x].torso.ypos1, 0.0f);
			glVertex3f(ocritters[x].torso.xpos2, ocritters[x].torso.ypos2, 0.0f);
		glEnd ();

		glLineWidth (ocritters[x].luarm.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].luarm.xpos1, ocritters[x].luarm.ypos1, 0.0f);
			glVertex3f(ocritters[x].luarm.xpos2, ocritters[x].luarm.ypos2, 0.0f);
		glEnd ();

		glLineWidth (ocritters[x].llarm.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].llarm.xpos1, ocritters[x].llarm.ypos1, 0.0f);
			glVertex3f(ocritters[x].llarm.xpos2, ocritters[x].llarm.ypos2, 0.0f);
		glEnd ();

		glLineWidth (ocritters[x].ruarm.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].ruarm.xpos1, ocritters[x].ruarm.ypos1, 0.0f);
			glVertex3f(ocritters[x].ruarm.xpos2, ocritters[x].ruarm.ypos2, 0.0f);
		glEnd ();

		glLineWidth (ocritters[x].rlarm.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].rlarm.xpos1, ocritters[x].rlarm.ypos1, 0.0f);
			glVertex3f(ocritters[x].rlarm.xpos2, ocritters[x].rlarm.ypos2, 0.0f);
		glEnd ();

		glLineWidth (ocritters[x].luleg.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].luleg.xpos1, ocritters[x].luleg.ypos1, 0.0f);
			glVertex3f(ocritters[x].luleg.xpos2, ocritters[x].luleg.ypos2, 0.0f);
		glEnd ();

		glLineWidth (ocritters[x].llleg.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].llleg.xpos1, ocritters[x].llleg.ypos1, 0.0f);
			glVertex3f(ocritters[x].llleg.xpos2, ocritters[x].llleg.ypos2, 0.0f);
		glEnd ();

		glLineWidth (ocritters[x].ruleg.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].ruleg.xpos1, ocritters[x].ruleg.ypos1, 0.0f);
			glVertex3f(ocritters[x].ruleg.xpos2, ocritters[x].ruleg.ypos2, 0.0f);
		glEnd ();

		glLineWidth (ocritters[x].rlleg.width);
		glBegin (GL_LINES);
			glVertex3f(ocritters[x].rlleg.xpos1, ocritters[x].rlleg.ypos1, 0.0f);
			glVertex3f(ocritters[x].rlleg.xpos2, ocritters[x].rlleg.ypos2, 0.0f);
		glEnd ();
	}
	
	i += x;

	for(x = 0; x < fcircles.size(); x++)
	{
		glTranslatef(fcircles[x].x,fcircles[x].y, 0.0f);
			gluDisk(quadratics[x+i],fcircles[x].r-0.5f,fcircles[x].r,32,32);
		glTranslatef(-fcircles[x].x,-fcircles[x].y, 0.0f);
	}

	for(x = 0; x < flines.size(); x++)
	{
		glBegin (GL_LINES);
			glVertex3f(flines[x].x1,flines[x].y1,0.0f);
			glVertex3f(flines[x].x2,flines[x].y2,0.0f);
		glEnd();
	}

	if (antialias)
	{
		glDisable(GL_MULTISAMPLE_ARB);
		glDisable(GL_LINE_SMOOTH);
		glDisable(GL_BLEND);
	}

	return TRUE;
}

AUX_RGBImageRec *LoadBMP(char *Filename)				// Loads A Bitmap Image
{
	FILE *File=NULL;									// File Handle

	if (!Filename){										// Make Sure A Filename Was Given
		return NULL;									// If Not Return NULL
	}

	File=fopen(Filename,"r");							// Check To See If The File Exists

	if (File){											// Does The File Exist?
		fclose(File);									// Close The Handle
		return auxDIBImageLoad(Filename);				// Load The Bitmap And Return A Pointer
	}

	return NULL;										// If Load Failed Return NULL
}
GLvoid KillFont(GLvoid)									// Delete The Font List
{
	glDeleteLists(base, 96);							// Delete All 96 Characters
}

GLvoid glPrint(const char *fmt, ...)					// Custom GL "Print" Routine
{
	char		text[256];								// Holds Our String
	va_list		ap;										// Pointer To List Of Arguments

	if (fmt == NULL)									// If There's No Text
		return;											// Do Nothing

	va_start(ap, fmt);									// Parses The String For Variables
	    vsprintf(text, fmt, ap);						// And Converts Symbols To Actual Numbers
	va_end(ap);											// Results Are Stored In Text

	glPushAttrib(GL_LIST_BIT);							// Pushes The Display List Bits
	glListBase(base - 32);								// Sets The Base Character to 32
	glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);	// Draws The Display List Text
	glPopAttrib();										// Pops The Display List Bits
}

GLvoid BuildFont(GLvoid)								// Build Our Bitmap Font
{
	HFONT	font;										// Windows Font ID
	HFONT	oldfont;									// Used For Good House Keeping

	base = glGenLists(96);								// Storage For 96 Characters

	font = CreateFont(	-24,							// Height Of Font
						0,								// Width Of Font
						0,								// Angle Of Escapement
						0,								// Orientation Angle
						FW_BOLD,						// Font Weight
						FALSE,							// Italic
						FALSE,							// Underline
						FALSE,							// Strikeout
						ANSI_CHARSET,					// Character Set Identifier
						OUT_TT_PRECIS,					// Output Precision
						CLIP_DEFAULT_PRECIS,			// Clipping Precision
						ANTIALIASED_QUALITY,			// Output Quality
						FF_DONTCARE|DEFAULT_PITCH,		// Family And Pitch
						"Bradley Hand ITC");					// Font Name

	oldfont = (HFONT)SelectObject(hDC, font);           // Selects The Font We Want
	wglUseFontBitmaps(hDC, 32, 96, base);				// Builds 96 Characters Starting At Character 32
	SelectObject(hDC, oldfont);							// Selects The Font We Want
	DeleteObject(font);									// Delete The Font
}
void draw_button(GLuint	texture, GLfloat BLx, GLfloat BLy, GLfloat BRx, GLfloat BRy, GLfloat TRx, GLfloat TRy, GLfloat TLx, GLfloat TLy)
{
	glBindTexture(GL_TEXTURE_2D, texture);

	glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex3f( BLx, BLy,  1.0f);		//BL
		glTexCoord2f(1.0f, 0.0f); glVertex3f( BRx, BRy,  1.0f);		//BR
		glTexCoord2f(1.0f, 1.0f); glVertex3f( TRx, TRy,  1.0f);		//TR
		glTexCoord2f(0.0f, 1.0f); glVertex3f( TLx, TLy,  1.0f);		//TL
	glEnd();
}
int LoadGLTextures()									// Load Bitmaps And Convert To Textures
{
	int Status=FALSE;									// Status Indicator
	AUX_RGBImageRec *TextureImage[80];					// Create Storage Space For The Textures
	memset(TextureImage,0,sizeof(void *)*80);           // Set The Pointer To NULL

	// Load The Bitmap, Check For Errors, If Bitmaps are Not Found Quit
	if ((TextureImage[0]=LoadBMP("Data/MainMenuBanner.bmp"))		/*Begin Main Menu	*/
		&&(TextureImage[1]=LoadBMP("Data/MainSinglePlayer.bmp"))
		&&(TextureImage[2]=LoadBMP("Data/MainMultiPlayer.bmp")) 
		&&(TextureImage[3]=LoadBMP("Data/MainLoadGame.bmp")) 
		&&(TextureImage[4]=LoadBMP("Data/MainSettings.bmp")) 
		&&(TextureImage[5]=LoadBMP("Data/MainVisualOptions.bmp"))
		&&(TextureImage[6]=LoadBMP("Data/MainExit.bmp"))
		&&(TextureImage[7]=LoadBMP("Data/StickMan.bmp"))
		&&(TextureImage[8]=LoadBMP("Data/VSResolution.bmp"))		/*End Main Menu		*/
		&&(TextureImage[9]=LoadBMP("Data/VSColorDepth.bmp"))		/*Begin VS Menu		*/
		&&(TextureImage[10]=LoadBMP("Data/VSAntiAliasing.bmp"))
		&&(TextureImage[11]=LoadBMP("Data/VSFullScreen.bmp"))		
		&&(TextureImage[12]=LoadBMP("Data/VS800x600.bmp"))		
		&&(TextureImage[13]=LoadBMP("Data/VS1024x768.bmp"))		
		&&(TextureImage[14]=LoadBMP("Data/VS1280x1024.bmp"))		
		&&(TextureImage[15]=LoadBMP("Data/VS16Bit.bmp"))
		&&(TextureImage[16]=LoadBMP("Data/VS24Bit.bmp"))
		&&(TextureImage[17]=LoadBMP("Data/VS32Bit.bmp"))
		&&(TextureImage[18]=LoadBMP("Data/VS1x.bmp"))		
		&&(TextureImage[19]=LoadBMP("Data/VS2x.bmp"))		
		&&(TextureImage[20]=LoadBMP("Data/VS4x.bmp"))				/*End VS Menu		*/
		&&(TextureImage[21]=LoadBMP("Data/Off.bmp"))
		&&(TextureImage[22]=LoadBMP("Data/On.bmp"))
		&&(TextureImage[23]=LoadBMP("Data/GSLeft.bmp"))				/*Begin GS Menu		*/
		&&(TextureImage[24]=LoadBMP("Data/GSRight.bmp"))
		&&(TextureImage[25]=LoadBMP("Data/GSJump.bmp"))
		&&(TextureImage[26]=LoadBMP("Data/GSDuck.bmp"))
		&&(TextureImage[27]=LoadBMP("Data/GSPunch.bmp"))
		&&(TextureImage[28]=LoadBMP("Data/GSKick.bmp"))
		&&(TextureImage[29]=LoadBMP("Data/GSBlock.bmp"))
		&&(TextureImage[30]=LoadBMP("Data/GS-Sound.bmp"))
		&&(TextureImage[31]=LoadBMP("Data/ButtonBG.bmp"))
		&&(TextureImage[32]=LoadBMP("Data/ButtonBGG.bmp"))			
		&&(TextureImage[33]=LoadBMP("Data/GS-A.bmp"))
		&&(TextureImage[34]=LoadBMP("Data/GS-B.bmp"))
		&&(TextureImage[35]=LoadBMP("Data/GS-C.bmp"))
		&&(TextureImage[36]=LoadBMP("Data/GS-D.bmp"))
		&&(TextureImage[37]=LoadBMP("Data/GS-E.bmp"))
		&&(TextureImage[38]=LoadBMP("Data/GS-F.bmp"))
		&&(TextureImage[39]=LoadBMP("Data/GS-G.bmp"))
		&&(TextureImage[40]=LoadBMP("Data/GS-H.bmp"))
		&&(TextureImage[41]=LoadBMP("Data/GS-I.bmp"))
		&&(TextureImage[42]=LoadBMP("Data/GS-J.bmp"))
		&&(TextureImage[43]=LoadBMP("Data/GS-K.bmp"))
		&&(TextureImage[44]=LoadBMP("Data/GS-L.bmp"))
		&&(TextureImage[45]=LoadBMP("Data/GS-M.bmp"))
		&&(TextureImage[46]=LoadBMP("Data/GS-N.bmp"))
		&&(TextureImage[47]=LoadBMP("Data/GS-O.bmp"))
		&&(TextureImage[48]=LoadBMP("Data/GS-P.bmp"))
		&&(TextureImage[49]=LoadBMP("Data/GS-Q.bmp"))
		&&(TextureImage[50]=LoadBMP("Data/GS-R.bmp"))
		&&(TextureImage[51]=LoadBMP("Data/GS-S.bmp"))
		&&(TextureImage[52]=LoadBMP("Data/GS-T.bmp"))
		&&(TextureImage[53]=LoadBMP("Data/GS-U.bmp"))
		&&(TextureImage[54]=LoadBMP("Data/GS-V.bmp"))
		&&(TextureImage[55]=LoadBMP("Data/GS-W.bmp"))
		&&(TextureImage[56]=LoadBMP("Data/GS-X.bmp"))
		&&(TextureImage[57]=LoadBMP("Data/GS-Y.bmp"))
		&&(TextureImage[58]=LoadBMP("Data/GS-Z.bmp"))
		&&(TextureImage[59]=LoadBMP("Data/GS-0.bmp"))
		&&(TextureImage[60]=LoadBMP("Data/GS-1.bmp"))
		&&(TextureImage[61]=LoadBMP("Data/GS-2.bmp"))
		&&(TextureImage[62]=LoadBMP("Data/GS-3.bmp"))
		&&(TextureImage[63]=LoadBMP("Data/GS-4.bmp"))
		&&(TextureImage[64]=LoadBMP("Data/GS-5.bmp"))
		&&(TextureImage[65]=LoadBMP("Data/GS-6.bmp"))
		&&(TextureImage[66]=LoadBMP("Data/GS-7.bmp"))
		&&(TextureImage[67]=LoadBMP("Data/GS-8.bmp"))
		&&(TextureImage[68]=LoadBMP("Data/GS-9.bmp"))
		&&(TextureImage[69]=LoadBMP("Data/GS-Tab.bmp"))
		&&(TextureImage[70]=LoadBMP("Data/GS-Caps.bmp"))
		&&(TextureImage[71]=LoadBMP("Data/GS-Shift.bmp"))
		&&(TextureImage[72]=LoadBMP("Data/GS-Ctrl.bmp"))
		&&(TextureImage[73]=LoadBMP("Data/GS-Alt.bmp"))
		&&(TextureImage[74]=LoadBMP("Data/GS-Space.bmp"))		/*End GS Menu		*/
		&&(TextureImage[75]=LoadBMP("Data/SettingsTitle.bmp"))
		&&(TextureImage[76]=LoadBMP("Data/VisualOptionsTitle.bmp"))
		&&(TextureImage[77]=LoadBMP("Data/Left.bmp"))
		&&(TextureImage[78]=LoadBMP("Data/Right.bmp"))
		&&(TextureImage[79]=LoadBMP("Data/black.bmp"))
		){		
	
		Status=TRUE;                            // Set The Status To TRUE
		glGenTextures(80, &texture[0]);          // Create Textures

		for (loop=0; loop<80; loop++){
			glBindTexture(GL_TEXTURE_2D, texture[loop]);
			glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
			glTexImage2D(GL_TEXTURE_2D, 0, 3, TextureImage[loop]->sizeX, TextureImage[loop]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, TextureImage[loop]->data);
		}
	}
	for (loop=0; loop<80; loop++){
		if (TextureImage[loop])	{						// If Texture Exists
			if (TextureImage[loop]->data){				// If Texture Image Exists
				free(TextureImage[loop]->data);			// Free The Texture Image Memory
			}
			
			free(TextureImage[loop]);					// Free The Image Structure
		}
	}

	return Status;										// Return The Status
}
int DrawGLSceneMain(int cnt)									// Here's where first menu screen is drawn
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Clear The Screen And The Depth Buffer
	glLoadIdentity();									// Reset The View
	glTranslatef(0.0f,0.0f,-10.0f);

	draw_button(texture[0], -3.5f,  2.25f, 3.5f,  2.25f, 3.5f,  3.5f,  -3.5f,  3.5f);
	draw_button(texture[1], -1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.5f,  -1.0f,  1.5f);
	draw_button(texture[2], -1.0f,  0.25f, 1.0f,  0.25f, 1.0f,  0.75f, -1.0f,  0.75f);
	draw_button(texture[3], -1.0f, -0.5f,  1.0f, -0.5f,  1.0f,  0.0f,  -1.0f,  0.0f);
	draw_button(texture[4], -1.0f, -1.25f, 1.0f, -1.25f, 1.0f, -.75f,  -1.0f, -.75f);
	draw_button(texture[5], -1.0f, -2.0f,  1.0f, -2.0f,  1.0f, -1.5f,  -1.0f, -1.5f);
	draw_button(texture[6], -1.0f, -2.75f, 1.0f, -2.75f, 1.0f, -2.25f, -1.0f, -2.25f);

	switch(cnt){
		case(1):
			draw_button(texture[7], -1.75f,  1.0f,  -1.25f,  1.0f,  -1.25f,  1.5f,  -1.75f,  1.5f);
			break;
		case(2):
			draw_button(texture[7], -1.75f,  0.25f, -1.25f,  0.25f, -1.25f,  0.75f, -1.75f,  0.75f);
			break;
		case(3):
			draw_button(texture[7], -1.75f, -0.5f,  -1.25f, -0.5f,  -1.25f,  0.0f,  -1.75f,  0.0f);
			break;
		case(4):
			draw_button(texture[7], -1.75f, -1.25f, -1.25f, -1.25f, -1.25f, -.75f,  -1.75f, -.75f);
			break;
		case(5):
			draw_button(texture[7], -1.75f, -2.0f,  -1.25f, -2.0f,  -1.25f, -1.5f,  -1.75f, -1.5f);
			break;
		case(6):
			draw_button(texture[7], -1.75f, -2.75f, -1.25f, -2.75f, -1.25f, -2.25f, -1.75f, -2.25f);
			break;
		default:
			break;
	}

	return TRUE;										// Keep Going
}
int DrawGLSceneGS(int cnt, int left, int right, int jump, int duck, int punch, int kick, int block, int sound) // Here's where Game Settings menu screen is drawn
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);					// Clear The Screen And The Depth Buffer
	glLoadIdentity();													// Reset The View
	glTranslatef(0.0f,0.0f,-10.0f);	
	
	draw_button(texture[23], -3.00f,  1.70f, -1.00f,  1.70f, -1.00f,  2.20f, -3.00f,  2.20f);
	draw_button(texture[24], -3.00f,  1.05f, -1.00f,  1.05f, -1.00f,  1.55f, -3.00f,  1.55f);
	draw_button(texture[25], -3.00f,  0.40f, -1.00f,  0.40f, -1.00f,  0.90f, -3.00f,  0.90f);
	draw_button(texture[26], -3.00f, -0.25f, -1.00f, -0.25f, -1.00f,  0.25f, -3.00f,  0.25f);
	draw_button(texture[27], -3.00f, -0.90f, -1.00f, -0.90f, -1.00f, -0.40f, -3.00f, -0.40f);
	draw_button(texture[28], -3.00f, -1.55f, -1.00f, -1.55f, -1.00f, -1.05f, -3.00f, -1.05f);
	draw_button(texture[29], -3.00f, -2.20f, -1.00f, -2.20f, -1.00f, -1.70f, -3.00f, -1.70f);
	draw_button(texture[30], -3.00f, -2.85f, -1.00f, -2.85f, -1.00f, -2.35f, -3.00f, -2.35f);
	draw_button(texture[6] , -1.50f, -3.50f,  0.50f, -3.50f,  0.50f, -3.00f, -1.50f, -3.00f);

	draw_button(texture[left] , 0.00f,  1.70f, 2.00f,  1.70f, 2.00f,  2.20f, 0.00f,  2.20f);
	draw_button(texture[right], 0.00f,  1.05f, 2.00f,  1.05f, 2.00f,  1.55f, 0.00f,  1.55f);
	draw_button(texture[jump] , 0.00f,  0.40f, 2.00f,  0.40f, 2.00f,  0.90f, 0.00f,  0.90f);
	draw_button(texture[duck] , 0.00f, -0.25f, 2.00f, -0.25f, 2.00f,  0.25f, 0.00f,  0.25f);
	draw_button(texture[punch], 0.00f, -0.90f, 2.00f, -0.90f, 2.00f, -0.40f, 0.00f, -0.40f);
	draw_button(texture[kick] , 0.00f, -1.55f, 2.00f, -1.55f, 2.00f, -1.05f, 0.00f, -1.05f);
	draw_button(texture[block], 0.00f, -2.20f, 2.00f, -2.20f, 2.00f, -1.70f, 0.00f, -1.70f);

	draw_button(texture[77], -0.75f,  1.70f, -0.25f,  1.70f, -0.25f,  2.20f, -0.75f,  2.20f);
	draw_button(texture[78],  2.25f,  1.70f,  2.75f,  1.70f,  2.75f,  2.20f,  2.25f,  2.20f);
	draw_button(texture[77], -0.75f,  1.05f, -0.25f,  1.05f, -0.25f,  1.55f, -0.75f,  1.55f);
	draw_button(texture[78],  2.25f,  1.05f,  2.75f,  1.05f,  2.75f,  1.55f,  2.25f,  1.55f);
	draw_button(texture[77], -0.75f,  0.40f, -0.25f,  0.40f, -0.25f,  0.90f, -0.75f,  0.90f);
	draw_button(texture[78],  2.25f,  0.40f,  2.75f,  0.40f,  2.75f,  0.90f,  2.25f,  0.90f);
	draw_button(texture[77], -0.75f, -0.25f, -0.25f, -0.25f, -0.25f,  0.25f, -0.75f,  0.25f);
	draw_button(texture[78],  2.25f, -0.25f,  2.75f, -0.25f,  2.75f,  0.25f,  2.25f,  0.25f);
	draw_button(texture[77], -0.75f, -0.90f, -0.25f, -0.90f, -0.25f, -0.40f, -0.75f, -0.40f);
	draw_button(texture[78],  2.25f, -0.90f,  2.75f, -0.90f,  2.75f, -0.40f,  2.25f, -0.40f);
	draw_button(texture[77], -0.75f, -1.55f, -0.25f, -1.55f, -0.25f, -1.05f, -0.75f, -1.05f);
	draw_button(texture[78],  2.25f, -1.55f,  2.75f, -1.55f,  2.75f, -1.05f,  2.25f, -1.05f);
	draw_button(texture[77], -0.75f, -2.20f, -0.25f, -2.20f, -0.25f, -1.70f, -0.75f, -1.70f);
	draw_button(texture[78],  2.25f, -2.20f,  2.75f, -2.20f,  2.75f, -1.70f,  2.25f, -1.70f);
	draw_button(texture[77], -0.75f, -2.85f, -0.25f, -2.85f, -0.25f, -2.35f, -0.75f, -2.35f);
	draw_button(texture[78],  2.25f, -2.85f,  2.75f, -2.85f,  2.75f, -2.35f,  2.25f, -2.35f);

	if (sound == 0){draw_button(texture[21], 0.00f, -2.85f, 2.00f, -2.85f, 2.00f, -2.35f, 0.00f, -2.35f); }
	else if (sound == 1){draw_button(texture[22], 0.00f, -2.85f, 2.00f, -2.85f, 2.00f, -2.35f, 0.00f, -2.35f); }

	switch(cnt){
		case(1):
			draw_button(texture[7], -3.75f,  1.70f, -3.25f,  1.70f, -3.25f,  2.20f, -3.75f,  2.20f);
			break;
		case(2):
			draw_button(texture[7], -3.75f,  1.05f, -3.25f,  1.05f, -3.25f,  1.55f, -3.75f,  1.55f);
			break;
		case(3):
			draw_button(texture[7], -3.75f,  0.40f, -3.25f,  0.40f, -3.25f,  0.90f, -3.75f,  0.90f);
			break;
		case(4):
			draw_button(texture[7], -3.75f, -0.25f, -3.25f, -0.25f, -3.25f,  0.25f, -3.75f,  0.25f);
			break;
		case(5):
			draw_button(texture[7], -3.75f, -0.90f, -3.25f, -0.90f, -3.25f, -0.40f, -3.75f, -0.40f);
			break;
		case(6):
			draw_button(texture[7], -3.75f, -1.55f, -3.25f, -1.55f, -3.25f, -1.05f, -3.75f, -1.05f);
			break;
		case(7):
			draw_button(texture[7], -3.75f, -2.20f, -3.25f, -2.20f, -3.25f, -1.70f, -3.75f, -1.70f);
			break;
		case(8):
			draw_button(texture[7], -3.75f, -2.85f, -3.25f, -2.85f, -3.25f, -2.35f, -3.75f, -2.35f);
			break;
		case(9):
			draw_button(texture[7], -3.75f, -3.50f, -3.25f, -3.50f, -3.25f, -3.00f, -3.75f, -3.00f);
			break;
		default:
			break;
	}
/*
	glBindTexture(GL_TEXTURE_2D, texture[32]);							// Texture used for font color
	glEnable(GL_BLEND);													// Turn Blending On
	glDisable(GL_DEPTH_TEST);											// Turn Depth Testing Off;
	glRasterPos2f(-2.75f, -2.95f);										// Position The Text On The Screen
	glColor4f(1.0f,1.0f,1.0f,0.0f);										// Allow for transparent so to write on button
	glPrint("SOUND");													// Print GL Text To The Screen
*/
	return TRUE;										// Keep Going
}
int DrawGLSceneVS(int cnt, int res, int cd, int aa, int fs )									// Here's where Visual Settings menu screen is drawn
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Clear The Screen And The Depth Buffer
	glLoadIdentity();									// Reset The View
	glTranslatef(0.0f,0.0f,-10.0f);

	draw_button(texture[8] , -3.00f,  1.00f, -1.00f,  1.00f, -1.00f,  1.50f, -3.00f,  1.50f);
	draw_button(texture[9] , -3.00f,  0.25f, -1.00f,  0.25f, -1.00f,  0.75f, -3.00f,  0.75f);
	draw_button(texture[10], -3.00f, -0.50f, -1.00f, -0.50f, -1.00f,  0.00f, -3.00f,  0.00f);
	draw_button(texture[11], -3.00f, -1.25f, -1.00f, -1.25f, -1.00f, -0.75f, -3.00f, -0.75f);
	draw_button(texture[6] , -1.50f, -2.00f,  0.50f, -2.00f,  0.50f, -1.50f, -1.50f, -1.50f);

	draw_button(texture[77], -0.75f,  1.00f, -0.25f,  1.00f, -0.25f,  1.50f, -0.75f,  1.50f);
	draw_button(texture[78],  2.25f,  1.00f,  2.75f,  1.00f,  2.75f,  1.50f,  2.25f,  1.50f);
	draw_button(texture[77], -0.75f,  0.25f, -0.25f,  0.25f, -0.25f,  0.75f, -0.75f,  0.75f);
	draw_button(texture[78],  2.25f,  0.25f,  2.75f,  0.25f,  2.75f,  0.75f,  2.25f,  0.75f);
	draw_button(texture[77], -0.75f, -0.50f, -0.25f, -0.50f, -0.25f,  0.00f, -0.75f,  0.00f);
	draw_button(texture[78],  2.25f, -0.50f,  2.75f, -0.50f,  2.75f,  0.00f,  2.25f,  0.00f);
	draw_button(texture[77], -0.75f, -1.25f, -0.25f, -1.25f, -0.25f, -0.75f, -0.75f, -0.75f);
	draw_button(texture[78],  2.25f, -1.25f,  2.75f, -1.25f,  2.75f, -0.75f,  2.25f, -0.75f);

	if (fs == 0){			draw_button(texture[21],  0.00f, -1.25f,  2.00f, -1.25f,  2.00f, -0.75f,  0.00f, -0.75f); }
	else if (fs == 1){		draw_button(texture[22],  0.00f, -1.25f,  2.00f, -1.25f,  2.00f, -0.75f,  0.00f, -0.75f); }
	if (aa == 0){			draw_button(texture[21],  0.00f, -0.50f,  2.00f, -0.50f,  2.00f,  0.00f,  0.00f,  0.00f); }
	else if (aa == 1){		draw_button(texture[22],  0.00f, -0.50f,  2.00f, -0.50f,  2.00f,  0.00f,  0.00f,  0.00f); }
	if (cd == 16){			draw_button(texture[15],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	else if (cd == 24){		draw_button(texture[16],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	else if (cd == 32){		draw_button(texture[17],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	if (res == 800){		draw_button(texture[12],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }
	else if (res == 1024){	draw_button(texture[13],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }	
	else if (res == 1280){	draw_button(texture[14],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }

	switch(cnt){
		case(1):
			draw_button(texture[7], -3.75f,  1.00f, -3.25f,  1.00f, -3.25f,  1.50f, -3.75f,  1.50f);
			break;
		case(2):
			draw_button(texture[7], -3.75f,  0.25f, -3.25f,  0.25f, -3.25f,  0.75f, -3.75f,  0.75f);
			break;
		case(3):
			draw_button(texture[7], -3.75f, -0.50f, -3.25f, -0.50f, -3.25f,  0.00f, -3.75f,  0.00f);
			break;
		case(4):
			draw_button(texture[7], -3.75f, -1.25f, -3.25f, -1.25f, -3.25f, -0.75f, -3.75f, -0.75f);
			break;
		case(5):
			draw_button(texture[7], -3.75f, -2.00f, -3.25f, -2.00f, -3.25f, -1.50f, -3.75f, -1.50f);
			break;
		default:
			break;
	}

	return TRUE;										// Keep Going
}
int DrawGLSceneClear(GLvoid)									// Here's where first menu screen is drawn
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Clear The Screen And The Depth Buffer
	glLoadIdentity();									// Reset The View
	glTranslatef(0.0f,0.0f,-10.0f);
	return TRUE;										// Keep Going
}
int read_vconfig(int vs)			//reads the config file, vs denotes which visual setting is it looking for.
{
	ifstream iconfig;
	string temp = "";
	iconfig.open("vconfig.sn");
	int resX, resY, bits, aa, fs;
	if ((!iconfig) || (iconfig.eof()) ){
		switch (vs){
		case 0:
			return 800;
		case 1:
			return 600;
		case 2:
			return 16;
		case 3:
			return 0;
		case 4:
			return 0;
		default:
			return 0;
		}
	}
	else{
		switch (vs){
		case 0:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "resolx"){
					iconfig >>temp;
					if ((temp != "800") && (temp != "1024") && (temp != "1280")){
						resX = 800;
					}
					else resX = atoi(temp.c_str());

					return resX;
				}
				else resX = 800;
			}
			return resX;
			break;
		case 1:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "resolx"){
					iconfig >>temp;
					if ((temp != "800") && (temp != "1024") && (temp != "1280")){
						resY = 600;
					}
					else if (temp == "800"){
						resY = 600;
					}
					else if (temp == "1024"){
						resY = 768;
					}
					else if (temp == "1280"){
						resY = 1024;
					}
					return resY;
				}
				else resY = 600;
			}
			return resY;
			break;
		case 2:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "depth"){
					iconfig >>temp;
					if ((temp != "16") && (temp != "24") && (temp != "32")){
						bits = 16;
					}
					else bits = atoi(temp.c_str());

					return bits;
				}				
				else bits = 16;
			}
			return bits;
			break;
		case 3:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "aalias"){
					iconfig >>temp;
					if ((temp != "0") && (temp != "1")){
						aa = 0;
					}
					else aa = atoi(temp.c_str());
					return aa;
				}			
				else aa = 0;
			}
			return aa;
			break;
		case 4:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "fullscreen"){
					iconfig >>temp;
					if ((temp != "0") && (temp != "1")){
						fs = 0;
					}
					else fs = atoi(temp.c_str());
					return fs;
				}			
				else fs = 0;
			}
			return fs;
			break;
		default:
			break;
		}
	}
	return 0;
}

void write_vconfig(int res, int cd, int aa, int fs)
{
	ofstream oconfig;
	oconfig.open("vconfig.sn");

	oconfig <<"resolx " <<res <<endl;
	oconfig <<"depth " <<cd <<endl;
	oconfig <<"aalias " <<aa <<endl;
	oconfig <<"fullscreen " <<fs <<endl;

	oconfig.close();
}

int read_sconfig(int gs)			//reads the config file, vs denotes which visual setting is it looking for.
{
	ifstream iconfig;
	string temp = "";
	iconfig.open("sconfig.sn");
	int l, r, j, d, p, k, b, s;

	if ((!iconfig) || (iconfig.eof()) ){
		switch (gs){
		case 0:				//left
			return 0;
		case 1:				//right
			return 0;
		case 2:				//jump
			return 0;
		case 3:				//duck
			return 0;
		case 4:				//punch
			return 0;
		case 5:				//kick
			return 0;
		case 6:				//block
			return 0;
		case 7:				//sound
			return 0;
		default:
			return 0;
		}
	}
	else{
		switch (gs){
		case 0:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "left"){
					iconfig >>temp;
					l = atoi(temp.c_str());
				}
			}
			return l;
			break;
		case 1:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "right"){
					iconfig >>temp;
					r = atoi(temp.c_str());
				}
			}
			return r;
			break;
		case 2:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "jump"){
					iconfig >>temp;
					j = atoi(temp.c_str());
				}
			}
			return j;
			break;
		case 3:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "duck"){
					iconfig >>temp;
					d = atoi(temp.c_str());
				}
			}
			return d;
			break;
		case 4:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "punch"){
					iconfig >>temp;
					p = atoi(temp.c_str());
				}
			}
			return p;
			break;
		case 5:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "kick"){
					iconfig >>temp;
					k = atoi(temp.c_str());
				}
			}
			return k;
			break;
		case 6:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "block"){
					iconfig >>temp;
					b = atoi(temp.c_str());
				}
			}
			return b;
			break;
		case 7:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "sound"){
					iconfig >>temp;
					if (temp == "0"){ s = 0;}
					else if (temp == "1"){ s = 1;}
					else s = 0;
				}			
			}
			return s;
			break;
		default:
			break;
		}
	}
	return 0;
}


void write_sconfig(int le, int ri, int ju, int du, int pu, int ki, int bl, int so)
{
	ofstream oconfig;
	oconfig.open("sconfig.sn");

	oconfig <<"left " <<le <<endl;
	oconfig <<"right " <<ri <<endl;
	oconfig <<"jump " <<ju <<endl;
	oconfig <<"duck " <<du <<endl;
	oconfig <<"punch " <<pu <<endl;
	oconfig <<"kick " <<ki <<endl;
	oconfig <<"block " <<bl <<endl;
	oconfig <<"sound " <<so <<endl;

	oconfig.close();
}
bool itob(int alpha)
{
	if (alpha == 0)
		return FALSE;
	else if (alpha == 1)
		return TRUE;
	else
		return FALSE;
}

int menu_item(bool key[256], int counter, int& count){			//depending on which submenu, keep track of rollover.
	if ((keys[VK_DOWN]) || (keys['S'])){
		count++;
		if ((counter==1) && (count==7)) count=1;		//if in main-menu rollover
		if ((counter==4) && (count==10)) count=1;		//if in GS-menu rollover
		if ((counter==5) && (count==6)) count=1;		//if in VS-menu rollover
		keys[VK_DOWN]=FALSE;
		keys['S']=FALSE;
	}
	else if ((keys[VK_UP]) || (keys['W'])){
		count--;
		if ((counter==1) && (count==0)) count=6;		//if in main-menu rollunder
		if ((counter==4) && (count==0)) count=9;		//if in GS-menu rollunder
		if ((counter==5) && (count==0)) count=5;		//if in VS-menu rollunder
		keys[VK_UP]=FALSE;
		keys['W']=FALSE;
	}
	return count;
}
int setting_item(bool key[256], int counter, int count, int& set){			//depending on which submenu, and suboption keep track of rollover.
	if ((keys[VK_LEFT]) || (keys['A'])){
		set--;
		if ((counter==4) && (count==1) && (set<=0)) set=42;		//if in GS-menu Left rollover
		if ((counter==4) && (count==2) && (set<=0)) set=42;		//if in GS-menu Right rollover
		if ((counter==4) && (count==3) && (set<=0)) set=42;		//if in GS-menu jump rollover
		if ((counter==4) && (count==4) && (set<=0)) set=42;		//if in GS-menu duck rollover
		if ((counter==4) && (count==5) && (set<=0)) set=42;		//if in GS-menu punch rollover
		if ((counter==4) && (count==6) && (set<=0)) set=42;		//if in GS-menu kick rollover
		if ((counter==4) && (count==7) && (set<=0)) set=42;		//if in GS-menu block rollover
		if ((counter==4) && (count==8) && (set!=0)) set=1;		//if in GS-menu sound rollover
		if ((counter==5) && (count==1) && (set<=0)) set=3;		//if in VS-menu resolution rollover
		if ((counter==5) && (count==2) && (set<=0)) set=3;		//if in VS-menu depth rollover
		if ((counter==5) && (count==3) && (set<=0)) set=2;		//if in VS-menu AA rollover
		if ((counter==5) && (count==4) && (set<=0)) set=2;		//if in VS-menu FS rollover
		keys[VK_LEFT]=FALSE;
		keys['A']=FALSE;
	}
	else if ((keys[VK_RIGHT]) || (keys['D'])){
		set++;
		if ((counter==4) && (count==1) && (set>=43)) set=1;		//if in GS-menu Left rollunder
		if ((counter==4) && (count==2) && (set>=43)) set=1;		//if in GS-menu right rollunder
		if ((counter==4) && (count==3) && (set>=43)) set=1;		//if in GS-menu jump rollunder
		if ((counter==4) && (count==4) && (set>=43)) set=1;		//if in GS-menu duck rollunder
		if ((counter==4) && (count==5) && (set>=43)) set=1;		//if in GS-menu punch rollunder
		if ((counter==4) && (count==6) && (set>=43)) set=1;		//if in GS-menu kick rollunder
		if ((counter==4) && (count==7) && (set>=43)) set=1;		//if in GS-menu block rollunder
		if ((counter==4) && (count==8) && (set!=1)) set=0;		//if in GS-menu sound rollunder
		if ((counter==5) && (count==1) && (set>=4)) set=1;		//if in VS-menu resolution rollunder
		if ((counter==5) && (count==2) && (set>=4)) set=1;		//if in VS-menu depth rollunder
		if ((counter==5) && (count==3) && (set>=3)) set=1;		//if in VS-menu AA rollunder
		if ((counter==5) && (count==4) && (set>=3)) set=1;		//if in VS-menu FS rollunder
		keys[VK_RIGHT]=FALSE;
		keys['D']=FALSE;
	}
	return set;
}
GLvoid ReSizeGLScene(GLsizei width, GLsizei height)		// Resize And Initialize The GL Window
{
	if (height==0)										// Prevent A Divide By Zero By
	{
		height=1;										// Making Height Equal One
	}

	glViewport(0,0,width,height);						// Reset The Current Viewport

	glMatrixMode(GL_PROJECTION);						// Select The Projection Matrix
	glLoadIdentity();									// Reset The Projection Matrix

	// Calculate The Aspect Ratio Of The Window
	gluPerspective(45.0f,(GLfloat)width/(GLfloat)height,0.1f,100.0f);

	glMatrixMode(GL_MODELVIEW);							// Select The Modelview Matrix
	glLoadIdentity();									// Reset The Modelview Matrix
}

int InitGL(GLvoid)										// All Setup For OpenGL Goes Here
{
	if (!LoadGLTextures()){								// Jump To Texture Loading Routine ( NEW )
		return FALSE;									// If Texture Didn't Load Return FALSE
	}

	glEnable(GL_TEXTURE_2D);							// Enable Texture Mapping ( NEW )
	glShadeModel(GL_SMOOTH);							// Enable Smooth Shading
	glClearColor(1.0f, 1.0f, 1.0f, 0.5f);				// Black Background
	glClearDepth(1.0f);									// Depth Buffer Setup
	glEnable(GL_DEPTH_TEST);							// Enables Depth Testing
	glDepthFunc(GL_LEQUAL);								// The Type Of Depth Testing To Do
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);	// Really Nice Perspective Calculations
	glHint(GL_LINE_SMOOTH_HINT,GL_NICEST);
	glEnable(GL_COLOR_MATERIAL);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//	glEnable(GL_BLEND);

	BuildFont();										// Build The Font
	return TRUE;										// Initialization Went OK
}

GLvoid KillGLWindow(GLvoid)								// Properly Kill The Window
{
	if (fullscreen)										// Are We In Fullscreen Mode?
	{
		ChangeDisplaySettings(NULL,0);					// If So Switch Back To The Desktop
		ShowCursor(TRUE);								// Show Mouse Pointer
	}

	if (hRC)											// Do We Have A Rendering Context?
	{
		if (!wglMakeCurrent(NULL,NULL))					// Are We Able To Release The DC And RC Contexts?
		{
			MessageBox(NULL,"Release Of DC And RC Failed.","SHUTDOWN ERROR",MB_OK | MB_ICONINFORMATION);
		}

		if (!wglDeleteContext(hRC))						// Are We Able To Delete The RC?
		{
			MessageBox(NULL,"Release Rendering Context Failed.","SHUTDOWN ERROR",MB_OK | MB_ICONINFORMATION);
		}
		hRC=NULL;										// Set RC To NULL
	}

	if (hDC && !ReleaseDC(hWnd,hDC))					// Are We Able To Release The DC
	{
		MessageBox(NULL,"Release Device Context Failed.","SHUTDOWN ERROR",MB_OK | MB_ICONINFORMATION);
		hDC=NULL;										// Set DC To NULL
	}

	if (hWnd && !DestroyWindow(hWnd))					// Are We Able To Destroy The Window?
	{
		MessageBox(NULL,"Could Not Release hWnd.","SHUTDOWN ERROR",MB_OK | MB_ICONINFORMATION);
		hWnd=NULL;										// Set hWnd To NULL
	}

	if (!UnregisterClass("OpenGL",hInstance))			// Are We Able To Unregister Class
	{
		MessageBox(NULL,"Could Not Unregister Class.","SHUTDOWN ERROR",MB_OK | MB_ICONINFORMATION);
		hInstance=NULL;									// Set hInstance To NULL
	}
	
	KillFont();
}

/*	This Code Creates Our OpenGL Window.  Parameters Are:					*
*	title			- Title To Appear At The Top Of The Window				*
*	width			- Width Of The GL Window Or Fullscreen Mode				*
*	height			- Height Of The GL Window Or Fullscreen Mode			*
*	bits			- Number Of Bits To Use For Color (8/16/24/32)			*
*	fullscreenflag	- Use Fullscreen Mode (TRUE) Or Windowed Mode (FALSE)	*/

BOOL CreateGLWindow(char* title, int width, int height, int bits, int fullscreen)
{
	GLuint		PixelFormat;			
	WNDCLASS	wc;						
	DWORD		dwExStyle;				
	DWORD		dwStyle;				
	RECT		WindowRect;				
	WindowRect.left=(long)0;		
	WindowRect.right=(long)width;	
	WindowRect.top=(long)0;			
	WindowRect.bottom=(long)height;	

	ZeroMemory(&wc, sizeof(WNDCLASS));

	hInstance			= GetModuleHandle(NULL);		
	wc.style			= CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wc.lpfnWndProc		= (WNDPROC) WndProc;					
	wc.cbClsExtra		= 0;								
	wc.cbWndExtra		= 0;								
	wc.hInstance		= hInstance;						
	wc.hIcon			= LoadIcon(NULL, IDI_WINLOGO);		
	wc.hCursor			= LoadCursor(NULL, IDC_ARROW);		
	wc.hbrBackground	= NULL;							
	wc.lpszMenuName		= NULL;								
	wc.lpszClassName	= "OpenGL";							

	if (!RegisterClass(&wc))								
	{
		MessageBox(NULL,"Failed To Register The Window Class.","ERROR",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;										
	}
	
	if (fullscreen==1)
	{
		DEVMODE dmScreenSettings;							
		memset(&dmScreenSettings,0,sizeof(dmScreenSettings));
		dmScreenSettings.dmSize=sizeof(dmScreenSettings);		
		dmScreenSettings.dmPelsWidth	= width;			
		dmScreenSettings.dmPelsHeight	= height;			
		dmScreenSettings.dmBitsPerPel	= bits;				
		dmScreenSettings.dmFields=DM_BITSPERPEL|DM_PELSWIDTH|DM_PELSHEIGHT;
			
		if (ChangeDisplaySettings(&dmScreenSettings,CDS_FULLSCREEN)!=DISP_CHANGE_SUCCESSFUL)
		{
			if (MessageBox(NULL,"The Requested Fullscreen Mode Is Not Supported By\nYour Video Card. Use Windowed Mode Instead?","QuadNet",MB_YESNO|MB_ICONEXCLAMATION)==IDYES)
			{
				fullscreen=0;
			}
			else
			{
				MessageBox(NULL,"Program Will Now Close.","ERROR",MB_OK|MB_ICONSTOP);
				return FALSE;						
			}
		}
	}

	if (fullscreen==1)
	{
		dwExStyle=WS_EX_APPWINDOW;
		dwStyle=WS_POPUP;
		ShowCursor(FALSE);
	}
	else
	{
		dwExStyle=WS_EX_APPWINDOW | WS_EX_WINDOWEDGE;
		dwStyle=WS_OVERLAPPEDWINDOW;
	}

	AdjustWindowRectEx(&WindowRect, dwStyle, FALSE, dwExStyle);	

	hWnd=CreateWindowEx(	dwExStyle,						
								"OpenGL",					
								title,						
								dwStyle |					
								WS_CLIPSIBLINGS |			
								WS_CLIPCHILDREN,			
								0, 0,						
								WindowRect.right-WindowRect.left,
								WindowRect.bottom-WindowRect.top,
								NULL,							
								NULL,							
								hInstance,						
								NULL);

	if (!(hWnd))							
	{
		KillGLWindow();							
		MessageBox(NULL,"Window Creation Error.","ERROR",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;							
	}

	static	PIXELFORMATDESCRIPTOR pfd=			
	{
		sizeof(PIXELFORMATDESCRIPTOR),			
		1,										
		PFD_DRAW_TO_WINDOW |					
		PFD_SUPPORT_OPENGL |					
		PFD_DOUBLEBUFFER,						
		PFD_TYPE_RGBA,							
		bits,									
		0, 0, 0, 0, 0, 0,						
		0,										
		0,										
		0,										
		0, 0, 0, 0,								
		16,										
		0,										
		0,										
		PFD_MAIN_PLANE,							
		0,										
		0, 0, 0									
	};
	
	if (!(hDC=GetDC(hWnd)))						
	{
		KillGLWindow();							
		MessageBox(NULL,"Can't Create A GL Device Context.","ERROR",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;							
	}

	//anti-aliasing
	if(antialias && !arbMultisampleSupported)
	{
		PixelFormat = ChoosePixelFormat (hDC, &pfd);
		if (PixelFormat == 0)
		{
			// Failed
			ReleaseDC (hWnd,hDC);
			hDC = 0;
			DestroyWindow (hWnd);
			hWnd = 0;
			return FALSE;
		}

	}
	else
	{
		PixelFormat = arbMultisampleFormat;
	}
	//end anti-aliasing

	if (!(PixelFormat=ChoosePixelFormat(hDC,&pfd)))	
	{
		KillGLWindow();								
		MessageBox(NULL,"Can't Find A Suitable PixelFormat.","ERROR",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;							
	}

	if(!SetPixelFormat(hDC,PixelFormat,&pfd))	
	{
		KillGLWindow();							
		MessageBox(NULL,"Can't Set The PixelFormat.","ERROR",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;							
	}

	if (!(hRC=wglCreateContext(hDC)))			
	{
		KillGLWindow();						
		MessageBox(NULL,"Can't Create A GL Rendering Context.","ERROR",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;							
	}

	if(!wglMakeCurrent(hDC,hRC))				
	{
		KillGLWindow();						
		MessageBox(NULL,"Can't Activate The GL Rendering Context.","ERROR",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;							
	}

	//anti-aliasing
	if(antialias && !arbMultisampleSupported && CHECK_FOR_MULTISAMPLE)
	{
	
		if(InitMultisample(wc.hInstance,hWnd,pfd))
		{
			
			KillGLWindow();
			if (CreateGLWindow(title,width,height,32,fullscreen))
				return TRUE;
			
			return FALSE;
		}
	}
	//end anti-aliasing

	ShowWindow(hWnd,SW_SHOW);				
	SetForegroundWindow(hWnd);				
	SetFocus(hWnd);								
	ReSizeGLScene(width, height);				

	if(!InitGL())
	{
		KillGLWindow();
		MessageBox(NULL,"Initialization Failed.","ERROR",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;
	}

	return TRUE;							
}

LRESULT CALLBACK WndProc(	HWND	hWnd,			// Handle For This Window
						 UINT	uMsg,			// Message For This Window
						 WPARAM	wParam,			// Additional Message Information
						 LPARAM	lParam)			// Additional Message Information
{
	switch (uMsg)									// Check For Windows Messages
	{
	case WM_ACTIVATE:							// Watch For Window Activate Message
		{
			if (!HIWORD(wParam))					// Check Minimization State
			{
				active=TRUE;						// Program Is Active
			}
			else
			{
				active=FALSE;						// Program Is No Longer Active
			}

			return 0;								// Return To The Message Loop
		}

	case WM_SYSCOMMAND:							// Intercept System Commands
		{
			switch (wParam)							// Check System Calls
			{
			case SC_SCREENSAVE:					// Screensaver Trying To Start?
			case SC_MONITORPOWER:				// Monitor Trying To Enter Powersave?
				return 0;							// Prevent From Happening
			}
			break;									// Exit
		}

	case WM_CLOSE:								// Did We Receive A Close Message?
		{
			PostQuitMessage(0);						// Send A Quit Message
			return 0;								// Jump Back
		}

	case WM_KEYDOWN:							// Is A Key Being Held Down?
		{
			keys[wParam] = TRUE;					// If So, Mark It As TRUE
			return 0;								// Jump Back
		}

	case WM_KEYUP:								// Has A Key Been Released?
		{
			keys[wParam] = FALSE;					// If So, Mark It As FALSE
			return 0;								// Jump Back
		}

	case WM_SIZE:								// Resize The OpenGL Window
		{
			ReSizeGLScene(LOWORD(lParam),HIWORD(lParam));  // LoWord=Width, HiWord=Height
			return 0;								// Jump Back
		}
	}

	// Pass All Unhandled Messages To DefWindowProc
	return DefWindowProc(hWnd,uMsg,wParam,lParam);
}

int WINAPI WinMain(	HINSTANCE	hInstance,			// Instance
				   HINSTANCE	hPrevInstance,		// Previous Instance
				   LPSTR		lpCmdLine,			// Command Line Parameters
				   int			nCmdShow)			// Window Show State
{
	MSG		msg;									// Windows Message Structure
	BOOL	done=FALSE;								// Bool Variable To Exit Loop
	count = 1;
	int move(0);
/**********************/
/* 
  Begin my code 
 */
	// Create Our OpenGL Window
	int GS[7];
	int set, r, c, a, f;							// used to identify visual and game settings
	int left, right, jump, duck, punch, kick, block, sound; // used to identify visual and game settings
	left = read_sconfig(0);
	right = read_sconfig(1);
	jump = read_sconfig(2);
	duck = read_sconfig(3);
	punch = read_sconfig(4); 
	kick = read_sconfig(5);
	block = read_sconfig(6);
	antialias=read_vconfig(3);
	
	if (!CreateGLWindow( "Stick Ninja - The Next 2D Action Hero",read_vconfig(0),read_vconfig(1),read_vconfig(2),itob(read_vconfig(4))))
	{
		return 0;									// Quit If Window Was Not Created
	}

	while(!done)									// Loop That Runs While done=FALSE
	{
		if (PeekMessage(&msg,NULL,0,0,PM_REMOVE))	// Is There A Message Waiting?
		{
			if (msg.message==WM_QUIT)				// Have We Received A Quit Message?
			{
				done=TRUE;							// If So done=TRUE
			}
			else									// If Not, Deal With Window Messages
			{
				TranslateMessage(&msg);				// Translate The Message
				DispatchMessage(&msg);				// Dispatch The Message
			}
		}
		else										// If There Are No Messages
		{
			// Draw The Scene.  Watch For ESC Key And Quit Messages From DrawGLScene()

			if (active && !DrawGLSceneMain(count)){	// Active?  Was There A Quit Received?
				if (MessageBox(NULL,"Are you sure you want to exit the game?", "EXIT?",MB_YESNO|MB_ICONQUESTION)==IDYES){
					done=TRUE; 						// ESC or DrawGLScene Signalled A Quit
				}
				keys[VK_ESCAPE]=FALSE;
			}
			else{									// Not Time To Quit, Update Screen
				SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
			}
			menu = 1;
			count = menu_item(keys, menu, count);
			
			if (keys[VK_RETURN]){
				switch(count){
					case(1):									//Single Player 
 						if (MessageBox(NULL,"Ready for a single player bout?", "SP?",MB_YESNO|MB_ICONQUESTION)==IDYES)
						{
							parse(map_file);
							for(int i = 0; i < fcircles.size() + bcircles.size() + ocritters.size()+1; i++)
							{
								quadratics.push_back(gluNewQuadric());
								gluQuadricNormals(quadratics[i], GLU_SMOOTH);
								gluQuadricTexture(quadratics[i], GL_TRUE);
							}
							
							int ttemp(0);

							/*if(gameeng.gameover())
							{
								if(MessageBox(NULL,"", "Why is game over?",MB_YESNO|MB_ICONQUESTION) == IDYES)
									break;
							}
							else
							{
								if(MessageBox(NULL,"", "GAME NOT OVER",MB_YESNO|MB_ICONQUESTION) == IDYES)
									ttemp++;
							}*/

							while (!done && !gameeng.gameover())
							{
								if (!singleplayer())
								{
									MessageBox(NULL,"Error: Clear.","CLEAR",MB_OK|MB_ICONEXCLAMATION);
								}
								else
								{									// Not Time To Quit, Update Screen
									SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
								}

								if (PeekMessage(&msg,NULL,0,0,PM_REMOVE))
								{	// Is There A Message Waiting?
									if (msg.message==WM_QUIT)
									{				// Have We Received A Quit Message?
										done=TRUE;							// If So done=TRUE
									}
									else
									{									// If Not, Deal With Window Messages
										TranslateMessage(&msg);				// Translate The Message
										DispatchMessage(&msg);				// Dispatch The Message
									}
								}
								else
								{										// If There Are No Messages								
									if (keys[VK_ESCAPE])
									{
										if (MessageBox(NULL,"Exit SP?", "Exit SP?",MB_YESNO|MB_ICONQUESTION)==IDYES)
										{
											done = TRUE;
										}
										keys[VK_RETURN]=FALSE;
										keys[VK_ESCAPE]=FALSE;
									}
									//1 - punch
									//2 - kick
									//4 - jump
									//8 - duck
									//16 - block
									//32 - left
									//64 - right
									if(keys[renum_press(left)]) //Left
									{
										move += 32;	
										keys[renum_press(left)] = false;
									}
									if(keys[renum_press(right)]) //Right
									{
										move += 64;
										keys[renum_press(right)] = false;
									}
									if(keys[renum_press(jump)]) //Jump
									{
										move += 4;
										keys[renum_press(jump)] = false;
									}
									if(keys[renum_press(duck)]) // Duck
									{
										move += 8;
										keys[renum_press(duck)] = false;
									}
									if(keys[renum_press(punch)]) //Punch
									{	
										move += 1;
										keys[renum_press(punch)] = false;
									}
									if(keys[renum_press(kick)]) //Kick
									{
										move += 2;
										keys[renum_press(kick)] = false;
									}
									if(keys[renum_press(block)]) //Block
									{
										move += 16;
										keys[renum_press(block)] = false;
									}
								}//ok so that works I'm just retarded... =P
								 //I'm going to run a quick test or 2
								gameeng.setview(mcritter.xcenter-22,mcritter.xcenter+22,
												mcritter.ycenter-15,mcritter.ycenter+15);
								gameeng.updateitems(timer.tick(),move);

								move = 0;

							}
							done=FALSE;
							
							if (!DrawGLSceneMain(count))
							{	
								MessageBox(NULL,"Error: Redraw.","REDRAW",MB_OK|MB_ICONEXCLAMATION);
							}
							else
							{									// Not Time To Quit, Update Screen
								SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
							}

							for(int x = 0; x < quadratics.size(); x++)
							{
								gluDeleteQuadric(quadratics[x]);
								quadratics.pop_back();
							}
						}
						break;
					case(2): /* Not Complete */					//Multi-player 
						if (MessageBox(NULL,"", "MP?",MB_YESNO|MB_ICONQUESTION)==IDYES){
							while (!done){
								if (!DrawGLSceneClear()){
									MessageBox(NULL,"Error: Clear.","CLEAR",MB_OK|MB_ICONEXCLAMATION);
								}
								else{									// Not Time To Quit, Update Screen
									SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
								}

								if (PeekMessage(&msg,NULL,0,0,PM_REMOVE)){	// Is There A Message Waiting?
									if (msg.message==WM_QUIT){				// Have We Received A Quit Message?
										done=TRUE;							// If So done=TRUE
									}
									else{									// If Not, Deal With Window Messages
										TranslateMessage(&msg);				// Translate The Message
										DispatchMessage(&msg);				// Dispatch The Message
									}
								}
								else{										// If There Are No Messages								
									if (keys[VK_ESCAPE]){
										if (MessageBox(NULL,"", "Exit SP?",MB_YESNO|MB_ICONQUESTION)==IDYES){
											done = TRUE;
										}
										keys[VK_RETURN]=FALSE;
										keys[VK_ESCAPE]=FALSE;
									}
								}
							}
							done=FALSE;
							if (!DrawGLSceneMain(count)){	
								MessageBox(NULL,"Error: Redraw.","REDRAW",MB_OK|MB_ICONEXCLAMATION);
							}
							else{									// Not Time To Quit, Update Screen
								SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
							}
						}
						break;
					case(3): /* Not Complete */					//Load Game
						if (MessageBox(NULL,"Pick a map to load", "LG?",MB_YESNO|MB_ICONQUESTION)==IDYES){
							
							OPENFILENAME ofn;
							char szFileName[MAX_PATH] = "";

							ZeroMemory(&ofn, sizeof(ofn));
							ofn.lStructSize = sizeof(ofn); // SEE NOTE BELOW
							// ofn.hwndOwner = hwnd;
							ofn.lpstrFilter = "Map Text Files (*.txt)|*.txt|Map Files (*.snm)|*.snm|All Files (*.*)|*.*||";
							ofn.lpstrFile = szFileName;
							ofn.nMaxFile = MAX_PATH;
							ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
							ofn.lpstrDefExt = "txt";
							if(GetOpenFileName(&ofn))
							{
							//return string(szFileName);
								map_file=string(szFileName);
							}



						}
						break;
					case(4): /* Not Complete */					//Game settings
						keys[VK_RETURN]=FALSE;


						count = 1;
						set = 1;
						left = read_sconfig(0);
						right = read_sconfig(1);
						jump = read_sconfig(2);
						duck = read_sconfig(3);
						punch = read_sconfig(4); 
						kick = read_sconfig(5);
						block = read_sconfig(6);
						sound = read_sconfig(7);
						GS[0] = left;
						GS[1] = right;
						GS[2] = jump;
						GS[3] = duck;
						GS[4] = punch;
						GS[5] = kick;
						GS[6] = block;
						while (!done){
							
							if (!DrawGLSceneGS(count, left, right, jump, duck, punch, kick, block, sound) ){
								MessageBox(NULL,"Error: Clear.","CLEAR",MB_OK|MB_ICONEXCLAMATION);
							}
							else{									// Not Time To Quit, Update Screen
								SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
							}
							
							menu = 4;
							count = menu_item(keys, menu, count);				// Moves pointer up or down

							if (PeekMessage(&msg,NULL,0,0,PM_REMOVE)){	// Is There A Message Waiting?
								if (msg.message==WM_QUIT){				// Have We Received A Quit Message?
									done=TRUE;							// If So done=TRUE
								}
								else{									// If Not, Deal With Window Messages
									TranslateMessage(&msg);				// Translate The Message
									DispatchMessage(&msg);				// Dispatch The Message
								}
							}
							else{										// If There Are No Messages													
								if ((keys[VK_LEFT]) || (keys[VK_RIGHT]) ){
									int temp = setting_item(keys, menu, count, set);
									switch(count){
										case(1):
											left = temp;
											left +=32;
											GS[0] = left;
											break;
										case(2):
											right = temp;
											right +=32;
											GS[1] = right;
											break;
										case(3):
											jump = temp;
											jump +=32;
											GS[2] = jump;
											break;
										case(4):
											duck = temp;
											duck +=32;
											GS[3] = duck;
											break;
										case(5):
											punch = temp;
											punch +=32;
											GS[4] = punch;
											break;
										case(6):
											kick = temp;
											kick +=32;
											GS[5] = kick;
											break;
										case(7):
											block = temp;
											block +=32;
											GS[6] = block;
											break;
										case(8):
											if (temp==0){sound = 0;}
											else if (temp==1){sound = 1;}
											break;
									}
									
								}
								else if ((keys[VK_RETURN]) && (count==9)){
									if (MessageBox(NULL,"Would you like to save your changes before exiting?", "Save Changes?",MB_YESNO|MB_ICONQUESTION)==IDYES){
										bool same = false;
										int x=0; int y=0; int temp=0;
										while (x != 7){
											temp = GS[x];
											if ((x!=y) && (GS[y]==temp))
												same = true;
											if (y==6){ 
												x++; 
												y=0;
											}
											y++;
										}
										if (same!= true){
											done = TRUE;
											write_sconfig(left, right, jump, duck, punch, kick, block, sound);
											//MessageBox(NULL,"Changes will not take effect until the program is restarted.","CHANGES",MB_OK | MB_ICONINFORMATION);
										}
										else MessageBox(NULL,"Some of your keys are the same please make the appropriate changes.","Game Settings",MB_OK | MB_ICONINFORMATION);
										keys[VK_RETURN]=FALSE;
									}
									else{
										done = TRUE;
									}
									keys[VK_RETURN]=FALSE;
									keys[VK_ESCAPE]=FALSE;
									count = 1;
								}
							}
						}
						done=FALSE;
						if (!DrawGLSceneMain(count)){	
							MessageBox(NULL,"Error: Redraw.","REDRAW",MB_OK|MB_ICONEXCLAMATION);
						}
						else{									// Not Time To Quit, Update Screen
							SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
						}
						break;


					case(5): /* Complete */						//Visual options
						keys[VK_RETURN]=FALSE;
						count = 1;
						set = 1;
						r = read_vconfig(0);
						c = read_vconfig(2);
						a = read_vconfig(3);
						f = read_vconfig(4);
						while (!done){
							
							if (!DrawGLSceneVS(count, r, c, a, f) ){
								MessageBox(NULL,"Error: Clear.","CLEAR",MB_OK|MB_ICONEXCLAMATION);
							}
							else{									// Not Time To Quit, Update Screen
								SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
							}
							
							menu = 5;
							count = menu_item(keys, menu, count);				// Moves pointer up or down

							if (PeekMessage(&msg,NULL,0,0,PM_REMOVE)){	// Is There A Message Waiting?
								if (msg.message==WM_QUIT){				// Have We Received A Quit Message?
									done=TRUE;							// If So done=TRUE
								}
								else{									// If Not, Deal With Window Messages
									TranslateMessage(&msg);				// Translate The Message
									DispatchMessage(&msg);				// Dispatch The Message
								}
							}
							else{										// If There Are No Messages								
								if ((keys[VK_LEFT]) || (keys[VK_RIGHT]) ){
									int temp = setting_item(keys, menu, count, set);
									switch(count){
										case(1):
											if (temp==1){r = 800;}
											else if (temp==2){r = 1024;}
											else if (temp==3){r = 1280;}
											break;
										case(2):
											if (temp==1){c = 16;}
											else if (temp==2){c = 24;}
											else if (temp==3){c = 32;}
											break;
										case(3):
											if (temp==1){a = 0;}
											else if (temp==2){a = 1;}
											break;
										case(4):
											if (temp==1){f = 0;}
											else if (temp==2){f = 1;}
											break;
									}
								}
								else if ((keys[VK_RETURN]) && (count==5)){
									if (MessageBox(NULL,"Would you like to save your changes before exiting?", "Save Changes?",MB_YESNO|MB_ICONQUESTION)==IDYES){
										done = TRUE;
										write_vconfig(r, c, a, f);
										antialias=a;
										keys[VK_RETURN]=FALSE;
										MessageBox(NULL,"Changes will not take effect until the program is restarted.","CHANGES",MB_OK | MB_ICONINFORMATION);
									}
									else{
										done = TRUE;
									}
									keys[VK_RETURN]=FALSE;
									keys[VK_ESCAPE]=FALSE;
									count = 1;
								}
							}
						}
						done=FALSE;
						if (!DrawGLSceneMain(count)){	
							MessageBox(NULL,"Error: Redraw.","REDRAW",MB_OK|MB_ICONEXCLAMATION);
						}
						else{									// Not Time To Quit, Update Screen
							SwapBuffers(hDC);					// Swap Buffers (Double Buffering)
						}
						break;
					case(6): /* Complete */									//Exit
						if (MessageBox(NULL,"Are you sure you want to exit the game?", "EXIT?",MB_YESNO|MB_ICONQUESTION)==IDYES){
							done=TRUE; 						// Selected exit to signal a quit
						}
						break;
				}
				keys[VK_RETURN]=FALSE;
			}
/*
  End my code
 */
/**********************/

			if (keys[VK_F1])						// Is F1 Being Pressed?
			{
				keys[VK_F1]=FALSE;					// If So Make Key FALSE
				KillGLWindow();						// Kill Our Current Window
				fullscreen=!fullscreen;				// Toggle Fullscreen / Windowed Mode
				// Recreate Our OpenGL Window
				if (!CreateGLWindow("Stick Ninja - The Next 2D Action Hero",read_vconfig(0),read_vconfig(1),read_vconfig(2),fullscreen))
				{
					return 0;						// Quit If Window Was Not Created
				}
			}
		}

	}

	// Shutdown
	KillGLWindow();									// Kill The Window
	return (msg.wParam);							// Exit The Program
}


