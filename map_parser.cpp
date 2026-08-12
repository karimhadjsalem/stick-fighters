#include <vector>
#include <string>
#include <fstream>
#include "character.h"

using namespace std;

void parse(string mapname)
{
	string tmp;
	vector<pointline> flines;
	vector<pointcircle> fcircles;

	vector<pointline> blines;
	vector<pointcircle> bcircles;

	character mcritter;
	vector<character> ocritters;

	int playerflag;

	double yhigh=0.0;

	ifstream input;
	input.open(mapname.c_str());

	if (input.fail())
		return;

	getline(input,tmp);
	if (tmp[0]=='0')
		playerflag=0;
	else
		playerflag=1;

	//foreground
	while (!input.eof())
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

			flines.push_back(tmpline);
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

			flines.push_back(l4);
			flines.push_back(l1);
			flines.push_back(l3);
			flines.push_back(l2);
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

			fcircles.push_back(tmpcircle);
		}

		if (tmp[0]=='*')
			break;
	}

	//background
	while (!input.eof())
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

	//players
	//must load maps differently for multi and single player
	//TODO: sandro and rob need to find a way to delegate player start locations for mutli-player
	if (playerflag==0)
	{
		while (!input.eof())
		{
			getline(input,tmp);

			if (tmp[0]==1)
			{
				string tmp2;
				int i=1;

				for (;i<tmp.size() && tmp[i]!=' ';i++)
					tmp2+=tmp[i];

				mcritter.xcenter=atof(tmp2.c_str());
				tmp2="";

				for (;i<tmp.size();i++)
					tmp2+=tmp[i];

				mcritter.ycenter=atof(tmp2.c_str());

				if (mcritter.ycenter>yhigh)
					yhigh=mcritter.ycenter;
			}
			if (tmp[0]==0)
			{
				string tmp2;
				character tcritter;
				int i=1;

				for (;i<tmp.size() && tmp[i]!=' ';i++)
					tmp2+=tmp[i];

				tcritter.xcenter=atof(tmp2.c_str());
				tmp2="";

				for (;i<tmp.size();i++)
					tmp2+=tmp[i];

				tcritter.ycenter=atof(tmp2.c_str());

				if (tcritter.ycenter>yhigh)
					yhigh=tcritter.ycenter;				

				ocritters.push_back(tcritter);
			}
		}
	}
	else if (playerflag==1)
	{}

	//post-processing of the y-coordinates
	yhigh+=2.0;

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

	for (i=0;i<ocritters.size();i++)
		ocritters[i].ycenter=abs(ocritters[i].ycenter-yhigh);
}