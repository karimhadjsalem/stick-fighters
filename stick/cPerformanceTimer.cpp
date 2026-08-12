//#include "stdafx.h"
#include "cPerformanceTimer.h"
#include <windows.h>
#define WIN32_LEAN_AND_MEAN

cPerformanceTimer::cPerformanceTimer()
{
	QueryPerformanceCounter(&start);

	if ((double)start.QuadPart!=0.0)
		highperformance=true;
	else
	{
		highperformance=false;
		_ctime=GetTickCount();
	}
	HDC hdc = NULL;

	MAXDT = .1;
	int refreshrate=::GetDeviceCaps(hdc,VREFRESH);
	if (refreshrate==0)
		refreshrate=60;
	MINDT=1.0/(double)refreshrate;
	_cap=false;

}

cPerformanceTimer::cPerformanceTimer(bool capinterval)
{
	QueryPerformanceCounter(&start);

	if ((double)start.QuadPart!=0.0)
		highperformance=true;
	else
	{
		_ctime=GetTickCount();
		highperformance=false;		
	}
	HDC hdc = NULL;

	MAXDT = .1;
	int refreshrate=::GetDeviceCaps(hdc,VREFRESH);
	if (refreshrate==0)
		refreshrate=60;
	MINDT=1.0/(double)refreshrate;
	_cap=capinterval;
}

double cPerformanceTimer::tick()
{
	if (highperformance)
	{
		QueryPerformanceCounter(&end);
		dt=(double)end.QuadPart-(double)start.QuadPart;
		start=end;

		if (_cap==true)
		{
			while ((long)dt<(long)(MINDT*1000000))
			{
				QueryPerformanceCounter(&end);
				dt+=((double)end.QuadPart-(double)start.QuadPart);

				if ((long)dt>(long)(MINDT*1000000))
					start=end;
			}

			if ((long)dt>(long)(MAXDT*1000000))
				dt=MAXDT*1000000;
		}

		_dt=(double)dt/1000000.0;
	}
	else
	{
		double _tsystime=GetTickCount();
		_dt=_tsystime - _ctime;
		_ctime=_tsystime;

		if (_cap==true)
		{
			while (_dt<MINDT)
			{
				_tsystime=GetTickCount();
				_dt+=(_tsystime - _ctime);
				_ctime=_tsystime;
			}

			if (_dt>MAXDT)
				_dt=MAXDT;
		}

		_dt=_dt/1000.0;
	}

	return _dt;
}

void cPerformanceTimer::setcap(bool capinterval)
{
	_cap=capinterval;

	return;
}