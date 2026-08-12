//Joshua Faustman 
//Stupid AI for Stick Ninja
#ifndef _ai_
#define _ai_

//#include <stdlib.h>
//#include <string>
//#include <vector>
#include "timer.h"

using namespace std;
#include "engine.h"


struct Range {
       double xpos1;
	   double xpos2;
};

 
class ai{
		
	private:
		
		//stores number of player's movements for probability analysis
		int punches,kicks,ducks,jumps;
	
		//will store prefferred locations of the player
		Range preferred_loc;
	    double last_x;
		vector<double> xlocs;

		//will store the findings of the terrain analyzer
		Range advantage[20];
		
		//for proximity timer
	    timer prox_time;
		bool new_time;

		//vector for storing high y values
		vector<int> y_hi;
		//vector for storing vertical lines
		vector<int> verts;
	
		vector<pointline> worldline;
		vector<pointcircle> worldcircle;

	public:
		//ai(vector<pointline> worldlines,	vector<pointcircle> worldcircles);
		ai();
		//will record if a player is punching, kicking etc, and the x coord of where they are
		void at_this_moment(character* player);
	
		//runs the chuck norris AI
		void chuck_norris(character cpu, character* player, double dt);
		//runs the easy AI
		void easy_AI(character cpu, character* player, double dt);
		//runs the medium AI
		void medium_AI(character cpu, character* player, double dt);
		//runs the difficult AI
		void difficult_AI(character cpu, character* player, double dt);

		
		//helper functions
		/*??PUT THE TERRAIN ANALYZER INTO THE ENGINE CLASS??*/
		void terrain_analyzer(vector<pointline> worldline,vector<pointcircle> worldcircle);
		/**************************************************/
		
		void store_favored_locs(double screen_size);
		bool is_onscreen(character x){
			//TODO: check ycenter too JUST SO WE KNOW
			if (x.xcenter<50 && x.xcenter>0)
				return true;
			else return false;
		
		}
 
};



#endif

