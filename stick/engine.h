#ifndef _engine_
#define _engine_

#include <vector>
#include "character.h"
//#include "ai.h"
//#include "timer.h"

using namespace std;

class engine
{
	private:
		character* maincritter;
		vector<character>* othercritters;
		vector<pointline>* worldline;			//only need the player layer
		vector<pointcircle>* worldcircle;		//only need the player layer
		double finalxpos,finalypos;
//		ai aihandler;
		bool exit;
		//ai X;
		double lxview,uxview,lyview,uyview;

	public:
		engine()
		{
			
			exit=true;
		}

		void initializeitems(character*,vector<pointline>*,vector<pointcircle>*);

		void initializeai(vector<character>*);	//give ai character info
		void initializemulti(character*);			//give other character

		void setobjective(double,double);	//1 for single, 2 for multi
												//x and y for final pos single, or -1's for multi
	

		void setview(double,double,double,double);

		void updateitems(double,int);	//animate

		bool gameover() {
			return exit; }

		/*AI STUFF*/
		void terrain_analyzer();
		//vector for storing high y values
		vector<int> y_hi;
		//vector for storing vertical lines
		vector<int> verts;
		/**********/
	
};

#endif