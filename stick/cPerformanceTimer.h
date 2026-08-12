#ifndef _cPerformanceTimer_
#define _cPerformanceTimer_

#include <windows.h>

class cPerformanceTimer
{
	private:
		bool highperformance;

		//basic timer info
		double _ctime;
		double _dt;
		double MINDT;
		double MAXDT;
		bool _cap;

		//performance timer info
		LARGE_INTEGER start;
		LARGE_INTEGER end;
		double dt;

	public:
		cPerformanceTimer();
		cPerformanceTimer(bool capinterval);
		double tick();
		void setcap(bool capinterval);
};
#endif
