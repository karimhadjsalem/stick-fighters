#ifndef _character_
#define _character_

#include "bodypart.h"
#include "joint.h"
#include <vector>
#include "timer.h"

using namespace std;

struct pointline {
	double x1;
	double y1; 
	double x2;
	double y2; };


struct pointcircle {
	double r;
	double x;
	double y; };

#define pi 3.1415926535897932384626433832795


class character
{
	private:
		double balance;
		double bodyweight;
		bool alive;
		joint lelbow,relbow,lknee,rknee,neck,lhip,rhip,lshoulder,rshoulder;
		joint* joints[9];
		double dt;
		double animate[8]; //used for keeping timings of animations (correspond to list of bools except _move)
		double reset[6]; //used to animate the resetting of the bodyparts (1=torso,2=head,3=larm,4=rarm,5=lleg,6=rleg)
				
		int ailevel;	//0 walking, 1 chuck norris, 2 easy, 3 med, 4 hard

		double abs(double d) {
			if (d<0)
				return -1*d;
			return d; }

		double getangle(sbpart*,sbpart*); //get angle between "bp1" and "bp2"
		double getangle(rbpart*,sbpart*); //get angle between "bp1" and "bp2"
		double getangle(sbpart*,rbpart*); //get angle between "bp1" and "bp2"
		double magnitude(sbpart*); //find the magnitude between two points
		double magnitude(rbpart*); //find the magnitude between point and center
		double dotproduct(sbpart*,sbpart*); //computes the dot product
		double dotproduct(rbpart*,sbpart*); //computes the dot product
		double dotproduct(sbpart*,rbpart*); //computes the dot product

		void moveto(double,double,char,sbpart*);
		void shiftto(double,double,char,sbpart*);
		void shifttot(double,double,char);
		void rotateto(double,double,sbpart*);
		void rotatetot(double,double);
		void rotateto(double,double,char);
		void movetot(double,double,char);

	public:
		rbpart head;
		sbpart luarm,llarm,ruarm,rlarm,luleg,llleg,ruleg,rlleg;
		tbpart torso;
		bool lpunch,rpunch,lkick,rkick,_block,_duck,_jump,_move,inair,lf,rf; //bool values to see if already in action
		double xcenter,ycenter;
		char direction; //left and right

		/*FOR AI STUFF*/
		double x_prox_pos;
		bool x_prox;
	    //for proximity timer
	    timer prox_time;
		bool new_time;
		int punches,kicks,ducks,jumps;
		void at_this_moment();
		/**************/

		character();
		void follows(sbpart*,double,double,char); //follow "square piece" to "x" and "y" location
		void followst(double,double,char); //follow "square piece" to "x" and "y" location for torso
		void followsh(double,double,char); //follow "round piece" to "x" and "y" location
		void computebalance(); //computer the current balance
		void computebodyweight(); //computes the current body weight
		void setbodysize();
		void setbodysize(double,double,double,double,double,double,double,double,double,double);
		void setweightupper(); //higher punch power
		void setweightbalanced(); //balanced
		void setweightlower(); //higher kick power
		void setweight(double,double,double,double,double,double,double,double,double,double);
		void intializecharacter();

		void punch(char);
		void kick(char);
		void move(char); //give direction r or l
		void duck();
		void jump();
		void block();
		void feelforce(character*); //for character interaction
		void feelforce(vector<pointline>*,vector<pointcircle>*,double,double,double,double); //for gravity and outside physics
		void fall(); //for dying

		double getbalance() {
			return balance; }

		void setdt(double _dt) {
			dt=_dt; }

		bool isalive() {
			return alive; }

		void setailevel(int level)
		{
			/*
			1-chuck norris
			2-easy
			3-medium
			4-difficult
			*/
			ailevel=level;
		}
		int getailevel()
		{
			return ailevel;
		}
};

#endif