#ifndef _joint_
#define _joint_

#include "bodypart.h"

class joint
{
	private:
		double maxangle;
		double minangle;
		bool isround;

	public:
		sbpart* part1;
		sbpart* part2;
		rbpart* part3;
		
		joint()
		{
			part1=NULL;
			part2=NULL;
			part3=NULL;
		}

		void setjoint(double max,double min) {
			maxangle=max;
			minangle=min; }

		double getmaxangle() {
			return maxangle; }

		double getminangle() {
			return minangle; }

		bool round() {
			if (!part3)
				isround=true;
			else
				isround=false;
			return isround; }
};

#endif