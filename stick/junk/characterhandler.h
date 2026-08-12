#ifndef _characterhandler_
#define _characterhandler_

#include "character.h"

class characterhandler
{
	private:
		bool lpunch,rpunch,lkick,rkick,block; //bool values to see if already in action
		double movement[2];
		double larm[2];
		double rarm[2];
		double lleg[2];
		double rleg[2];


	public:
		characterhandler()
		{
			movement[0]=0.0;
			movement[1]=0.0;

			larm[0]=0.0;
			larm[1]=0.0;

			rarm[0]=0.0;
			rarm[1]=0.0;

			lleg[0]=0.0;
			lleg[1]=0.0;

			rleg[0]=0.0;
			rleg[1]=0.0;

			lpunch=false;
			rpunch=false;
			lkick=false;
			rkick=false;
		}

		character person();

		void punch(char);
		void kick(char);
		void move(char); //give direction r or l
		void duck();
		void jump();
		void block();
		void feelforce(character*); //for character interaction
		void feelforce(); //for gravity and outside physics

		void fall(); //for dying
};

#endif