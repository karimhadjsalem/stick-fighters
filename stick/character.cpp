#include "character.h"
#include <math.h>

/*********************************/
//PRIVATE
double character::getangle(sbpart* p1,sbpart* p2)
{
/*	double m1,m2,a;

	m1=magnitude(p1);

	if (abs(m1)<0.0001)
		return 0.0;

	m2=magnitude(p2);

	if (abs(m2)<0.0001)
		return 0.0;

	a=acos(dotproduct(p1,p2)/(m1*m2));
	
	while (a>2*pi)
		a-=2*pi;

	while (a<0)
		a+=2*pi;

	return a;
	*/
	
	double angle1,angle2,a;

	//p1
	if (abs(p1->xpos1-p1->xpos2)<0.001)
		if (p1->ypos1>p1->ypos2)
			angle1=3*pi/2;
		else
			angle1=pi/2;
	else
	{
		angle1=atan((p1->ypos2-p1->ypos1)/(p1->xpos2-p1->xpos1));

		if (p1->xpos2-p1->xpos1>0)
			angle1+=pi;
	}

	//p2
	if (abs(p2->xpos1-p2->xpos2)<0.001)
		if (p2->ypos1>p2->ypos2)
			angle2=3*pi/2;
		else
			angle2=pi/2;
	else
	{
		angle2=atan((p2->ypos2-p2->ypos1)/(p2->xpos2-p2->xpos1));

		if (p2->xpos2-p2->xpos1>0)
			angle2+=pi;
	}

	a=angle1-angle2;

	while (a>2*pi)
		a-=pi;

	while (a<0)
		a+=pi;

	return a;
}

//NOTE: there are differences between the getangle functions
//		this is because of a switch in head coordinates
double character::getangle(rbpart* p1,sbpart* p2)
{
	double angle1,angle2,a;

	//p1
	if (abs(p1->xpos2-p1->xpos1)<0.001)
		if (p1->ypos2>p1->ypos1)
			angle1=3*pi/2;
		else
			angle1=pi/2;
	else
	{
		angle1=atan((p1->ypos1-p1->ypos2)/(p1->xpos1-p1->xpos2));

		if (p1->xpos1-p1->xpos2>0)
			angle1+=pi;
	}

	//p2
	if (abs(p2->xpos1-p2->xpos2)<0.001)
		if (p2->ypos1>p2->ypos2)
			angle2=3*pi/2;
		else
			angle2=pi/2;
	else
	{
		angle2=atan((p2->ypos2-p2->ypos1)/(p2->xpos2-p2->xpos1));

		if (p2->xpos2-p2->xpos1>0)
			angle2+=pi;
	}

	a=angle1-angle2;

	while (a>2*pi)
		a-=pi;

	while (a<0)
		a+=pi;

	return a;
}

//NOTE: there are differences between the getangle functions
//		this is because of a switch in head coordinates
double character::getangle(sbpart* p1,rbpart* p2)
{
	double angle1,angle2,a;

	//p1
	if (abs(p1->xpos1-p1->xpos2)<0.001)
		if (p1->ypos1>p1->ypos2)
			angle1=3*pi/2;
		else
			angle1=pi/2;
	else
	{
		angle1=atan((p1->ypos2-p1->ypos1)/(p1->xpos2-p1->xpos1));

		if (p1->xpos2-p1->xpos1>0)
			angle1+=pi;
	}

	//p2
	if (abs(p2->xpos2-p2->xpos1)<0.001)
		if (p2->ypos2>p2->ypos1)
			angle2=3*pi/2;
		else
			angle2=pi/2;
	else
	{
		angle2=atan((p2->ypos1-p2->ypos2)/(p2->xpos1-p2->xpos2));

		if (p2->xpos1-p2->xpos2>0)
			angle2+=pi;
	}

	a=angle1-angle2;

	while (a>2*pi)
		a-=pi;

	while (a<0)
		a+=pi;

	return a;
}

double character::magnitude(sbpart* p)
{
	return sqrt((p->xpos1-p->xpos2)*(p->xpos1-p->xpos2)
			  + (p->ypos1-p->ypos2)*(p->ypos1-p->ypos2));
}

double character::magnitude(rbpart* p)
{
	return sqrt((p->xpos1-p->xpos2)*(p->xpos1-p->xpos2)
			  + (p->ypos1-p->ypos2)*(p->ypos1-p->ypos2));
}

double character::dotproduct(sbpart* p1,sbpart* p2)
{
	//xpos1 and ypos1 are always the pivot points
	return (((p1->xpos2-p1->xpos1)*(p2->xpos2-p2->xpos1))
		  + ((p1->ypos2-p1->ypos1)*(p2->ypos2-p2->ypos1)));
}

double character::dotproduct(rbpart* p1,sbpart* p2)
{
	//xpos1 and ypos1 are always the pivot points
	return (((p1->xpos2-p1->xpos1)*(p2->xpos2-p2->xpos1))
		  + ((p1->ypos2-p1->ypos1)*(p2->ypos2-p2->ypos1)));
}

double character::dotproduct(sbpart* p1,rbpart* p2)
{
	//xpos1 and ypos1 are always the pivot points
	return (((p1->xpos2-p1->xpos1)*(p2->xpos2-p2->xpos1))
		  + ((p1->ypos2-p1->ypos1)*(p2->ypos2-p2->ypos1)));
}

void character::moveto(double xpos,double ypos,char fb,sbpart* part)
{
//	double len;
	double angle1, angle2;
	
	if (fb=='b')
	{
		//rotate
		if (abs(part->xpos1-part->xpos2)<0.001)
			if (part->ypos1>part->ypos2)
				angle1=3*pi/2;
			else
				angle1=pi/2;
		else
		{
			angle1=atan((part->ypos2-part->ypos1)/(part->xpos2-part->xpos1));

			if (part->xpos2-part->xpos1>0)
				angle1+=pi;
		}

		if (abs(xpos-part->xpos2)<0.001)
			if (ypos>part->ypos2)
				angle2=3*pi/2;
			else
				angle2=pi/2;
		else
		{
			angle2=atan((part->ypos2-ypos)/(part->xpos2-xpos));

			if (part->xpos2-xpos>0)
				angle2+=pi;
		}
		rotateto(angle1,angle2,part);

		//shift
		shiftto(xpos,ypos,fb,part);

		return;
	}

	//rotate
	if (abs(part->xpos1-part->xpos2)<0.001)
		if (part->ypos1>part->ypos2)
			angle1=3*pi/2;
		else
			angle1=pi/2;
	else
	{
		angle1=atan((part->ypos2-part->ypos1)/(part->xpos2-part->xpos1));

		if (part->xpos2-part->xpos1>0)
			angle1+=pi;
	}

	if (abs(xpos-part->xpos1)<0.001)
		if (part->ypos1>ypos)
			angle2=3*pi/2;
		else
			angle2=pi/2;
	else
	{
		angle2=atan((ypos-part->ypos1)/(xpos-part->xpos1));

		if (xpos-part->xpos1>0)
			angle2+=pi;
	}
//*JOSH Wednesday night
//*i found that the shiftto was causing some problems when
//*i was debugging
	
	rotateto(angle1,angle2,part);

	//shift
	shiftto(xpos,ypos,fb,part);
}

void character::shiftto(double xpos,double ypos,char fb,sbpart* part)
{
	if (fb=='b')
	{
		part->xpos2=xpos-part->xpos1+part->xpos2;
		part->ypos2=ypos-part->ypos1+part->ypos2;
		part->xpos1=xpos;
		part->ypos1=ypos;

		return;
	}
	//JOSH Wednesday night
//	i just added in the else if (fb=='t')
	else if (fb=='t'){
		part->xpos1=xpos-part->xpos2+part->xpos1;
		part->ypos1=ypos-part->ypos2+part->ypos1;
		part->xpos2=xpos;
		part->ypos2=ypos;
	}
	//previously this is what was here: basically no if else statement, i changed nothing else
	/*
		part->xpos1=xpos-part->xpos2+part->xpos1;
		part->ypos1=ypos-part->ypos2+part->ypos1;
		part->xpos2=xpos;
		part->ypos2=ypos;
	*/
}

void character::shifttot(double xpos,double ypos,char tbm)
{
	if (tbm=='t')
	{
		torso.xpos2=xpos-torso.xpos1+torso.xpos2;
		torso.ypos2=ypos-torso.ypos1+torso.ypos2;
		torso.xpos1=xpos;
		torso.ypos1=ypos;
		torso.xpos3=(torso.xpos1-torso.xpos2)*3.0/4.0 + torso.xpos2; //3/4 of the way up the body
		torso.ypos3=(torso.ypos1-torso.ypos2)*3.0/4.0 + torso.ypos2;

		return;
	}
	if (tbm=='b')
	{
		torso.xpos1=xpos-torso.xpos2+torso.xpos1;
		torso.ypos1=ypos-torso.ypos2+torso.ypos1;
		torso.xpos2=xpos;
		torso.ypos2=ypos;
		torso.xpos3=(torso.xpos1-torso.xpos2)*3.0/4.0 + torso.xpos2; //3/4 of the way up the body
		torso.ypos3=(torso.ypos1-torso.ypos2)*3.0/4.0 + torso.ypos2;

		return;
	}

	torso.xpos2=(xpos-torso.xpos1)*-3.0/4.0+torso.xpos2;
	torso.ypos2=(ypos-torso.ypos1)*-3.0/4.0+torso.ypos2;
	torso.xpos1=(xpos-torso.xpos1)*1.0/4.0+torso.xpos2;
	torso.ypos1=(ypos-torso.ypos1)*1.0/4.0+torso.ypos2;

	torso.xpos3=xpos;
	torso.ypos3=ypos;
}

void character::rotateto(double originalangle,double desiredangle,sbpart* part)
{
	double tmpx,tmpy;
	tmpx=(part->xpos2-part->xpos1)*cos(desiredangle-originalangle)-(part->ypos2-part->ypos1)*sin(desiredangle-originalangle)+part->xpos1;
	tmpy=(part->xpos2-part->xpos1)*sin(desiredangle-originalangle)+(part->ypos2-part->ypos1)*cos(desiredangle-originalangle)+part->ypos1;
	
	part->xpos2=tmpx;
	part->ypos2=tmpy;
}

void character::rotatetot(double originalangle,double desiredangle)
{
	double tmpx,tmpy;
	tmpx=(torso.xpos2-torso.xpos1)*cos(desiredangle-originalangle)-(torso.ypos2-torso.ypos1)*sin(desiredangle-originalangle)+torso.xpos1;
	tmpy=(torso.xpos2-torso.xpos1)*sin(desiredangle-originalangle)+(torso.ypos2-torso.ypos1)*cos(desiredangle-originalangle)+torso.ypos1;
	
	torso.xpos2=tmpx;
	torso.ypos2=tmpy;

	torso.xpos3=(torso.xpos1-torso.xpos2)*3.0/4.0 + torso.xpos2; //3/4 of the way up the body
	torso.ypos3=(torso.ypos1-torso.ypos2)*3.0/4.0 + torso.ypos2;
}

void character::rotateto(double xpos,double ypos,char tb)
{
	double angle1, angle2;
	double tmpx,tmpy;

	if (tb=='t')
	{
		//rotate
		if (abs(head.xpos1-head.xpos2)<0.001)
			if (head.ypos1<head.ypos2)
				angle1=3*pi/2;
			else
				angle1=pi/2;
		else
		{
			angle1=atan((head.ypos2-head.ypos1)/(head.xpos2-head.xpos1));

			if (head.xpos2-head.xpos1>0)
				angle1+=pi;
		}

		if (abs(xpos-head.xpos2)<0.001)
			if (ypos<head.ypos2)
				angle2=3*pi/2;
			else
				angle2=pi/2;
		else
		{
			angle2=atan((head.ypos2-ypos)/(head.xpos2-xpos));

			if (head.xpos2-xpos>0)
				angle2+=pi;
		}

		tmpx=(head.xpos2-head.xpos1)*cos(angle2-angle1)-(head.ypos2-head.ypos1)*sin(angle2-angle1)+head.xpos1;
		tmpy=(head.xpos2-head.xpos1)*sin(angle2-angle1)+(head.ypos2-head.ypos1)*cos(angle2-angle1)+head.ypos1;
		
		head.xpos2=tmpx;
		head.ypos2=tmpy;

		//shift
		head.xpos2=xpos-head.xpos1+head.xpos2;
		head.ypos2=ypos-head.ypos1+head.ypos2;
		head.xpos1=xpos;
		head.ypos1=ypos;

		return;
	}

	//rotate
	if (abs(head.xpos1-head.xpos2)<0.001)
		if (head.ypos1<head.ypos2)
			angle1=3*pi/2;
		else
			angle1=pi/2;
	else
	{
		angle1=atan((head.ypos2-head.ypos1)/(head.xpos2-head.xpos1));

		if (head.xpos2-head.xpos1>0)
			angle1+=pi;
	}

	if (abs(xpos-head.xpos1)<0.001)
		if (head.ypos1<ypos)
			angle2=3*pi/2;
		else
			angle2=pi/2;
	else
	{
		angle2=atan((ypos-head.ypos1)/(xpos-head.xpos1));

		if (xpos-head.xpos1>0)
			angle2+=pi;
	}

	tmpx=(head.xpos2-head.xpos1)*cos(angle2-angle1)-(head.ypos2-head.ypos1)*sin(angle2-angle1)+head.xpos1;
	tmpy=(head.xpos2-head.xpos1)*sin(angle2-angle1)+(head.ypos2-head.ypos1)*cos(angle2-angle1)+head.ypos1;
	
	head.xpos2=tmpx;
	head.ypos2=tmpy;

	//shift
	head.xpos1=tmpx-head.xpos2+head.xpos1;
	head.ypos1=tmpy-head.ypos2+head.ypos1;
	head.xpos2=tmpx;
	head.ypos2=tmpy;
}


void character::movetot(double xpos,double ypos,char tbm)
{
	double angle1, angle2;
	double tmpx,tmpy;

	if (tbm=='t')
	{
		//rotate
		if (abs(torso.xpos1-torso.xpos2)<0.001)
			if (torso.ypos1<torso.ypos2)
				angle1=3*pi/2;
			else
				angle1=pi/2;
		else
		{
			angle1=atan((torso.ypos2-torso.ypos1)/(torso.xpos2-torso.xpos1));

			if (torso.xpos2-torso.xpos1>0)
				angle1+=pi;
		}

		if (abs(xpos-torso.xpos2)<0.001)
			if (ypos<torso.ypos2)
				angle2=3*pi/2;
			else
				angle2=pi/2;
		else
		{
			angle2=atan((torso.ypos2-ypos)/(torso.xpos2-xpos));

			if (torso.xpos2-xpos>0)
				angle2+=pi;
		}

		tmpx=(torso.xpos2-torso.xpos1)*cos(angle2-angle1)-(torso.ypos2-torso.ypos1)*sin(angle2-angle1)+torso.xpos1;
		tmpy=(torso.xpos2-torso.xpos1)*sin(angle2-angle1)+(torso.ypos2-torso.ypos1)*cos(angle2-angle1)+torso.ypos1;
		
		torso.xpos2=tmpx;
		torso.ypos2=tmpy;
		
		//shift
		shifttot(xpos,ypos,tbm);

		return;
	}

	if (tbm=='b')
	{
		//rotate
		if (abs(torso.xpos1-torso.xpos2)<0.001)
			if (torso.ypos1<torso.ypos2)
				angle1=3*pi/2;
			else
				angle1=pi/2;
		else
		{
			angle1=atan((torso.ypos2-torso.ypos1)/(torso.xpos2-torso.xpos1));

			if (torso.xpos2-torso.xpos1>0)
				angle1+=pi;
		}

		if (abs(xpos-torso.xpos1)<0.001)
			if (torso.ypos1<ypos)
				angle2=3*pi/2;
			else
				angle2=pi/2;
		else
		{
			angle2=atan((ypos-torso.ypos1)/(xpos-torso.xpos1));

			if (xpos-torso.xpos1>0)
				angle2+=pi;
		}

		tmpx=(torso.xpos2-torso.xpos1)*cos(angle2-angle1)-(torso.ypos2-torso.ypos1)*sin(angle2-angle1)+torso.xpos1;
		tmpy=(torso.xpos2-torso.xpos1)*sin(angle2-angle1)+(torso.ypos2-torso.ypos1)*cos(angle2-angle1)+torso.ypos1;
		
		torso.xpos2=tmpx;
		torso.ypos2=tmpy;

		//shift
		shifttot(xpos,ypos,tbm);

		return;
	}

	//middle
	//rotate
	if (abs(torso.xpos1-torso.xpos2)<0.001)
		if (torso.ypos1<torso.ypos2)
			angle1=3*pi/2;
		else
			angle1=pi/2;
	else
	{
		angle1=atan((torso.ypos2-torso.ypos1)/(torso.xpos2-torso.xpos1));

		if (torso.xpos2-torso.xpos1>0)
			angle1+=pi;
	}

	if (abs(xpos-torso.xpos2)<0.001)
		if (ypos<torso.ypos2)
			angle2=3*pi/2;
		else
			angle2=pi/2;
	else
	{
		angle2=atan((torso.ypos2-ypos)/(torso.xpos2-xpos));

		if (torso.xpos2-xpos>0)
			angle2+=pi;
	}

	tmpx=(torso.xpos2-torso.xpos1)*cos(angle2-angle1)-(torso.ypos2-torso.ypos1)*sin(angle2-angle1)+torso.xpos1;
	tmpy=(torso.xpos2-torso.xpos1)*sin(angle2-angle1)+(torso.ypos2-torso.ypos1)*cos(angle2-angle1)+torso.ypos1;
	
	torso.xpos2=tmpx;
	torso.ypos2=tmpy;
	
	//shift
	shifttot(xpos,ypos,tbm);

	return;
}


//END PRIVATE
/*********************************/
/*********************************/
//PUBLIC
character::character()
{
	lpunch=false;
	rpunch=false;
	lkick=false;
	rkick=false;
	_block=false;
	_duck=false;
	_jump=false;
	_move=false;
	
	x_prox=false;
	x_prox_pos=0.0;

	direction='r';
}

void character::follows(sbpart* part,double xpos,double ypos,char fb)
{
	//upper part
	if (part==&luarm || part==&ruarm || part==&luleg || part==&ruleg)
	{
		joint* jtmp[2];

		for (int i=0;i<9;i++)
		{
			if (part==joints[i]->part1)
			{
				jtmp[0]=joints[i]; //means this is a torso joint
				//break;
			}
			if (part==joints[i]->part2)
			{
				jtmp[1]=joints[i]; //is the other joint
				//break;
			}
		}

		if (fb=='f')
		{
			if (abs(part->xpos2-xpos)<.001 && abs(part->ypos2-ypos)<.001)
				return;

			moveto(xpos,ypos,fb,part);
			shiftto(part->xpos2,part->ypos2,'b',jtmp[1]->part1);

/*			if (part==&luarm || part==&ruarm)
				shifttot(part->xpos1,part->ypos1,'m');
			else
				shifttot(part->xpos1,part->ypos1,'b');*/

			if (part==&luarm || part==&ruarm)
				followst(part->xpos1,part->ypos1,'m');
			else
				followst(part->xpos1,part->ypos1,'b');

			if (getangle(jtmp[0]->part1,jtmp[0]->part2) > jtmp[0]->getmaxangle())
			{
//					if (part==&luarm || part==&ruarm)
//						followst(part->xpos1,part->ypos1,'m');
//					else
//						followst(part->xpos1,part->ypos1,'b');

				rotatetot(getangle(jtmp[0]->part1,jtmp[0]->part2),jtmp[0]->getmaxangle());
				if (part==&luarm || part==&ruarm)
					followst(part->xpos1,part->ypos1,'m');
				else
					followst(part->xpos1,part->ypos1,'b');

				return;
			}
			else if(getangle(jtmp[0]->part1,jtmp[0]->part2) < jtmp[0]->getminangle())
			{
				rotatetot(getangle(jtmp[0]->part1,jtmp[0]->part2),jtmp[0]->getminangle());
				if (part==&luarm || part==&ruarm)
					followst(part->xpos1,part->ypos1,'m');
				else
					followst(part->xpos1,part->ypos1,'b');
				return;
			}
		}
		else
		{
			if (abs(part->xpos1-xpos)<.001 && abs(part->ypos1-ypos)<.001)
				return;

			moveto(xpos,ypos,fb,part);
			shiftto(part->xpos2,part->ypos2,'b',jtmp[1]->part1);

			if (getangle(jtmp[1]->part1,jtmp[1]->part2) > jtmp[1]->getmaxangle())
			{
				//rotate the front part of the outer piece
				rotateto(getangle(jtmp[1]->part1,jtmp[1]->part2),jtmp[1]->getmaxangle(),jtmp[1]->part1);
				return;
			}
			else if(getangle(jtmp[1]->part1,jtmp[1]->part2) < jtmp[1]->getminangle())
			{
				//rotate the front part of the outer piece
				rotateto(getangle(jtmp[1]->part1,jtmp[1]->part2),jtmp[1]->getminangle(),jtmp[1]->part1);
				return;
			}
		}

		return;
	}

	//upper joint of the lower part
	if (fb=='b')
	{
		if (abs(part->xpos1-xpos)<.001 && abs(part->ypos1-ypos)<.001)
			return;

		for (int i=0;i<8;i++)
		{
			if (part==joints[i]->part1)
				break;
		}

		follows(joints[i]->part2,xpos,ypos,'f');

		return;
	}

	if (abs(part->xpos2-xpos)<.001 && abs(part->ypos2-ypos)<.001)
		return;

	//lower joint of the lower part
	//do the rotation
	moveto(xpos,ypos,'f',part);

	for (int i=0;i<8;i++)
	{
		if (part==joints[i]->part1)
			break;
	}

	//shift back into the joint
//	shiftto(joints[i]->part2->xpos2,joints[i]->part2->ypos2,'b',part);
	//follows other body part
	follows(joints[i]->part2,part->xpos1,part->ypos1,'f');
}

void character::followst(double xpos,double ypos,char tbm)
{
	//this is a special function for torso
	if (tbm=='t')  //position 1
	{
		if (abs(xpos-torso.xpos1)<0.001 && abs(ypos-torso.ypos1)<0.001)
			return;

/*		movetot(xpos,ypos,tbm);

		followsh(torso.xpos1,torso.ypos1,'b');
		follows(&luarm,torso.xpos3,torso.ypos3,'b');
		follows(&ruarm,torso.xpos3,torso.ypos3,'b');

		return;*/
	}

	if (tbm=='m')  //position 3
	{
		if (abs(xpos-torso.xpos3)<0.001 && abs(ypos-torso.ypos3)<0.001)
			return;

/*		movetot(xpos,ypos,tbm);

		followsh(torso.xpos1,torso.ypos1,'b');
		follows(&luarm,torso.xpos3,torso.ypos3,'b');
		follows(&ruarm,torso.xpos3,torso.ypos3,'b');

		return;*/
	}
	if (tbm=='b')
		if (abs(xpos-torso.xpos2)<0.001 && abs(ypos-torso.ypos2)<0.001)
			return;

	movetot(xpos,ypos,tbm);
	followsh(torso.xpos1,torso.ypos1,'b');
	follows(&luarm,torso.xpos3,torso.ypos3,'b');
	follows(&ruarm,torso.xpos3,torso.ypos3,'b');
	follows(&luleg,torso.xpos2,torso.ypos2,'b');
	follows(&ruleg,torso.xpos2,torso.ypos2,'b');

	return;
}

void character::followsh(double xpos,double ypos,char tb)
{
	if (tb=='b')
		if (abs(xpos-head.xpos2)<0.001	&& abs(ypos-head.ypos2)<0.001)
			return;
	if (tb=='t')
		if (abs(xpos-head.xpos1)<0.001	&& abs(ypos-head.ypos1)<0.001)
			return;

	rotateto(xpos,ypos,tb);

	if (getangle(&head,neck.part1)>neck.getmaxangle())
	{
		rotateto(head.xpos1,head.ypos1,'t');
		followst(head.xpos2,head.ypos2,'t');

		return;
	}
	else if (getangle(&head,neck.part1)<neck.getminangle())
	{
		rotateto(head.xpos1,head.ypos1,'t');
		followst(head.xpos2,head.ypos2,'t');

		return;
	}
	else if (tb=='b')
		followst(head.xpos2,head.ypos2,'t');

		return;
}

void character::computebalance()
{
	double angle=0.0;
	
	balance=0.0f;

	balance+=(((luarm.xpos1-xcenter)*luarm.weight/luarm.getxlength())
			+ ((luarm.xpos2-xcenter)*luarm.weight/luarm.getxlength()));

	balance+=(((llarm.xpos1-xcenter)*llarm.weight/llarm.getxlength())
			+ ((llarm.xpos2-xcenter)*llarm.weight/llarm.getxlength()));

	balance+=(((ruarm.xpos1-xcenter)*ruarm.weight/ruarm.getxlength())
			+ ((ruarm.xpos2-xcenter)*ruarm.weight/ruarm.getxlength()));

	balance+=(((rlarm.xpos1-xcenter)*rlarm.weight/rlarm.getxlength())
			+ ((rlarm.xpos2-xcenter)*rlarm.weight/rlarm.getxlength()));

	balance+=(((torso.xpos1-xcenter)*torso.weight/torso.getxlength())
			+ ((torso.xpos2-xcenter)*torso.weight/torso.getxlength()));

	balance+=(((luleg.xpos1-xcenter)*luleg.weight/luleg.getxlength())
			+ ((luleg.xpos2-xcenter)*luleg.weight/luleg.getxlength()));

	balance+=(((llleg.xpos1-xcenter)*llleg.weight/llleg.getxlength())
			+ ((llleg.xpos2-xcenter)*llleg.weight/llleg.getxlength()));

	balance+=(((ruleg.xpos1-xcenter)*ruleg.weight/ruleg.getxlength())
			+ ((ruleg.xpos2-xcenter)*ruleg.weight/ruleg.getxlength()));

	balance+=(((rlleg.xpos1-xcenter)*rlleg.weight/rlleg.getxlength())
			+ ((rlleg.xpos2-xcenter)*rlleg.weight/rlleg.getxlength()));

	//do head balance
	angle=2.0*acos((head.xpos2-xcenter)/head.radius);

	//add and subtract or take partial circles based off of center and COG 
	if ((head.xpos2-head.radius)>=xcenter)
		balance+=(pi*head.radius*head.radius);
	else if ((head.xpos2+head.radius)<=xcenter)
		balance-=(pi*head.radius*head.radius);
	else
		//IMPORTANT: if we error on this calculation then it's a domain error
		balance+=(((head.radius*head.radius/2)*(angle-sin(angle))/(pi*head.radius*head.radius)*head.weight)
				+ (((pi*head.radius*head.radius)-((head.radius*head.radius/2)*(angle-sin(angle))))/(pi*head.radius*head.radius)*head.weight));

	//check to see if the balance is greater than the abs of
	//	a ratio of the bodyweight and set alive
	//	TODO: tweak the ratio
	if (balance>(bodyweight*.5) || balance<(bodyweight*-.5))
		alive=false;

}

void character::computebodyweight()
{
	bodyweight=0.0f;

	bodyweight+=head.weight;
	bodyweight+=luarm.weight;
	bodyweight+=llarm.weight;
	bodyweight+=ruarm.weight;
	bodyweight+=rlarm.weight;
	bodyweight+=torso.weight;
	bodyweight+=luleg.weight;
	bodyweight+=llleg.weight;
	bodyweight+=ruleg.weight;
	bodyweight+=rlleg.weight;
}

void character::setbodysize()
{
	luarm.setlength(1.0);
	llarm.setlength(1.0);
	ruarm.setlength(1.0);
	rlarm.setlength(1.0);
	torso.setlength(2.0);
	head.setlength(0.33);
	luleg.setlength(1.0);
	llleg.setlength(1.33);
	ruleg.setlength(1.0);
	rlleg.setlength(1.33);
}

void character::setbodysize(double leftupperarm,double leftlowerarm,
							double rightupperarm,double rightlowerarm,
							double torsosize,double headsize,
							double leftupperleg,double leftlowerleg,
							double rightupperleg,double rightlowerleg)
{
	luarm.setlength(leftupperarm);
	llarm.setlength(leftlowerarm);
	ruarm.setlength(rightupperarm);
	rlarm.setlength(rightlowerarm);
	torso.setlength(torsosize);
	head.setlength(headsize);
	luleg.setlength(leftupperleg);
	llleg.setlength(leftlowerleg);
	ruleg.setlength(rightupperleg);
	rlleg.setlength(rightlowerleg);
}

void character::setweightupper()
{
	luarm.weight=2.33;
	llarm.weight=1.17;
	ruarm.weight=2.33;
	rlarm.weight=1.17;
	torso.weight=10.0;
	head.weight=0.33;
	luleg.weight=1.0;
	llleg.weight=0.5;
	ruleg.weight=1.0;
	rlleg.weight=0.5;
}

void character::setweightbalanced()
{
	luarm.weight=1.33;
	llarm.weight=0.67;
	ruarm.weight=1.33;
	rlarm.weight=0.67;
	torso.weight=10.0;
	head.weight=0.33;
	luleg.weight=2.0;
	llleg.weight=1.0;
	ruleg.weight=2.0;
	rlleg.weight=1.0;
}

void character::setweightlower()
{
	luarm.weight=0.66;
	llarm.weight=0.34;
	ruarm.weight=0.66;
	rlarm.weight=0.34;
	torso.weight=10.0;
	head.weight=0.33;
	luleg.weight=2.5;
	llleg.weight=1.5;
	ruleg.weight=2.5;
	rlleg.weight=1.5;
}

void character::setweight(double leftupperarm,double leftlowerarm,
							double rightupperarm,double rightlowerarm,
							double torsoweight,double headweight,
							double leftupperleg,double leftlowerleg,
							double rightupperleg,double rightlowerleg)
{
	luarm.weight=leftupperarm;
	llarm.weight=leftlowerarm;
	ruarm.weight=rightupperarm;
	rlarm.weight=rightlowerarm;
	torso.weight=torsoweight;
	head.weight=headweight;
	luleg.weight=leftupperleg;
	llleg.weight=leftlowerleg;
	ruleg.weight=rightupperleg;
	rlleg.weight=rightlowerleg;
}

void character::intializecharacter()
{
	//torso.*pos1 is the top
	//toros.*pos2 is the bottom
	//torso.*pos3 is the shoulder

	//head.*pos1 is middle
	//head.*pos2 is bottom
	torso.xpos1=xcenter;
	torso.ypos1=ycenter+torso.length/2.0;
	torso.xpos2=xcenter;
	torso.ypos2=ycenter-torso.length/2.0;
	torso.xpos3=xcenter;
	torso.ypos3=ycenter+torso.length/4.0;

	head.xpos1=xcenter;
	head.ypos1=ycenter+torso.length/2.0+head.radius;
	head.xpos2=xcenter;
	head.ypos2=ycenter+torso.length/2.0;

	luarm.xpos1=xcenter;
	luarm.ypos1=ycenter+torso.length/4.0;
	luarm.xpos2=xcenter+luarm.length*.89100652; //based off of cos(-27)
	luarm.ypos2=ycenter+torso.length/4.0-luarm.length*.45399049;

	llarm.xpos1=xcenter+luarm.length*.89100652; //based off of luarm
	llarm.ypos1=ycenter+torso.length/4.0-luarm.length*.45399049;
	llarm.xpos2=xcenter+luarm.length*.89100652+llarm.length*.58778525; //based off of cos(54)
	llarm.ypos2=ycenter+torso.length/4.0-luarm.length*.45399049+llarm.length*.80901699;

	ruarm.xpos1=xcenter;
	ruarm.ypos1=ycenter+torso.length/4.0;
	ruarm.xpos2=xcenter+ruarm.length*.37460659; //based off of cos(-68)
	ruarm.ypos2=ycenter+torso.length/4.0-ruarm.length*.92718385;

	rlarm.xpos1=xcenter+ruarm.length*.37460659; //based off ruarm
	rlarm.ypos1=ycenter+torso.length/4.0-ruarm.length*.92718385;
	rlarm.xpos2=xcenter+ruarm.length*.37460659+ruarm.length*.5; //based off of cos(60)
	rlarm.ypos2=ycenter+torso.length/4.0-ruarm.length*.92718385+ruarm.length*.86602540;

	luleg.xpos1=xcenter;
	luleg.ypos1=ycenter-torso.length/2.0;
	luleg.xpos2=xcenter-luleg.length*.61566148;	//based off of sin(38)
	luleg.ypos2=ycenter-torso.length/2.0-luleg.length*.78801075;

	llleg.xpos1=xcenter-luleg.length*.61566148;
	llleg.ypos1=ycenter-torso.length/2.0-luleg.length*.78801075;
	llleg.xpos2=xcenter-luleg.length*.61566148-llleg.length*.13917310; //based off of sin(8)
	llleg.ypos2=ycenter-torso.length/2.0-luleg.length*.78801075-llleg.length*.99026807;

	ruleg.xpos1=xcenter;
	ruleg.ypos1=ycenter-torso.length/2.0;
	ruleg.xpos2=xcenter+ruleg.length*.61566148;	//based off of sin(38)
	ruleg.ypos2=ycenter-torso.length/2.0-ruleg.length*.78801075;

	rlleg.xpos1=xcenter+ruleg.length*.61566148;
	rlleg.ypos1=ycenter-torso.length/2.0-ruleg.length*.78801075;	
	rlleg.xpos2=xcenter+ruleg.length*.61566148+rlleg.length*.13917310; //based off of sin(8)
	rlleg.ypos2=ycenter-torso.length/2.0-ruleg.length*.78801075-rlleg.length*.99026807;

	head.xvel=0;
	head.yvel=0;
	torso.xvel=0;
	torso.yvel=0;
	luarm.xvel=0;
	luarm.yvel=0;
	llarm.xvel=0;
	llarm.yvel=0;
	ruarm.xvel=0;
	ruarm.yvel=0;
	rlarm.xvel=0;
	rlarm.yvel=0;
	luleg.xvel=0;
	luleg.yvel=0;
	llleg.xvel=0;
	llleg.yvel=0;
	ruleg.xvel=0;
	ruleg.yvel=0;
	rlleg.xvel=0;
	rlleg.yvel=0;

	//compute widths
	torso.computewidth();
	head.computearea();
	luarm.computewidth();
	llarm.computewidth();
	ruarm.computewidth();
	rlarm.computewidth();
	luleg.computewidth();
	llleg.computewidth();
	ruleg.computewidth();
	rlleg.computewidth();

	//these joints are relative to the bigger body parts
	lelbow.setjoint(pi,pi/6);
	relbow.setjoint(pi,pi/6);
	lknee.setjoint(pi,7*pi/18);
	rknee.setjoint(pi,7*pi/18);
	neck.setjoint(245*pi/180,115*pi/180);
	lhip.setjoint(185*pi/180,pi/4);
	rhip.setjoint(185*pi/180,pi/4);
	lshoulder.setjoint(pi,-pi/6);
	rshoulder.setjoint(pi,-pi/6);

	lelbow.part1=&llarm;
	lelbow.part2=&luarm;
	joints[0]=&lelbow;
	
	relbow.part1=&rlarm;
	relbow.part2=&ruarm;
	joints[1]=&relbow;	

	lknee.part1=&llleg;
	lknee.part2=&luleg;
	joints[2]=&lknee;

	rknee.part1=&rlleg;
	rknee.part2=&ruleg;
	joints[3]=&rknee;

	neck.part1=&torso;
	neck.part3=&head;
	joints[4]=&neck;

	lhip.part1=&luleg;
	lhip.part2=&torso;
	joints[5]=&lhip;

	rhip.part1=&ruleg;
	rhip.part2=&torso;
	joints[6]=&rhip;

	lshoulder.part1=&luarm;
	lshoulder.part2=&torso;
	joints[7]=&lshoulder;

	rshoulder.part1=&ruarm;
	rshoulder.part2=&torso;
	joints[8]=&rshoulder;

	alive=true;

	computebodyweight();
	computebalance();

	for (int i=0;i<8;i++)
		animate[i]=0;

	for (i=0;i<6;i++)
		reset[i]=0;
}

/*********************************/
//MOVEMENT


void character::punch(char _direction)
{
	if (!lpunch && !_block && alive && reset[0]==0)
	{
		double tmpx, tmpy;

		if (direction=='r')
		{
			tmpx=sqrt((luarm.length+llarm.length)*(luarm.length+llarm.length)
					-(torso.length*.25+head.radius)*(torso.length*.25+head.radius));
			tmpx=((tmpx+xcenter+(torso.xpos1-torso.xpos2)*.25)-llarm.xpos2)/.05;
		}
		else
		{
			tmpx=-1*sqrt((luarm.length+llarm.length)*(luarm.length+llarm.length)
					-(torso.length*.25+head.radius)*(torso.length*.25+head.radius));
			tmpx=((tmpx-xcenter-(torso.xpos1-torso.xpos2)*.25)+llarm.xpos2)/.05;
		}

		tmpy=((ycenter+(torso.ypos1-torso.ypos2)*.25+head.radius)-llarm.ypos2)/.5;

		llarm.xvel+=tmpx;
		luarm.xvel+=tmpx;
		llarm.yvel+=tmpy;
		luarm.yvel+=tmpy;

		lpunch=true;
	}
	else if (!rpunch && !_block && alive && reset[1]==0)
	{
		double tmpx, tmpy;

		if (direction=='r')
		{
			tmpx=-1*sqrt((ruarm.length+rlarm.length)*(ruarm.length+rlarm.length)
					-(torso.length*.25+head.radius)*(torso.length*.25+head.radius));
			tmpx=((tmpx-xcenter-(torso.xpos1-torso.xpos2)*.25)+rlarm.xpos2)/.3;
		}
		else
		{
			tmpx=sqrt((ruarm.length+rlarm.length)*(ruarm.length+rlarm.length)
					-(torso.length*.25+head.radius)*(torso.length*.25+head.radius));
			tmpx=((tmpx+xcenter+(torso.xpos1-torso.xpos2)*.25)-rlarm.xpos2)/.3;
		}

		tmpy=((ycenter+(torso.ypos1-torso.ypos2)*.25+head.radius)-rlarm.ypos2)/.5;

		rlarm.xvel+=tmpx;
		ruarm.xvel+=tmpx;
		rlarm.yvel+=tmpy;
		ruarm.yvel+=tmpy;

		rpunch=true;
	}
}

void character::kick(char _direction)
{
	if (!lkick && !rkick && !_block && alive && reset[2]==0 && reset[3]==0
		&& (inair || lf || rf))
	{
		if (!_duck)
		{
			double tmpx, tmpy;

			if (_direction=='l')
				tmpx=-1*sqrt((luleg.length+llleg.length)*(luleg.length+llleg.length)
						-(torso.length*.875)*(torso.length*.875));
			else if (_direction=='r')
				tmpx=sqrt((luleg.length+llleg.length)*(luleg.length+llleg.length)
						-(torso.length*.875)*(torso.length*.875));
			else if (direction=='l')
			{
				tmpx=-1*sqrt((luleg.length+llleg.length)*(luleg.length+llleg.length)
						-(torso.length*.875)*(torso.length*.875));
				_direction='l';
			}
			else if (direction=='r')
			{
				tmpx=sqrt((luleg.length+llleg.length)*(luleg.length+llleg.length)
						-(torso.length*.875)*(torso.length*.875));
				_direction='r';
			}

			tmpy=(ycenter+(torso.xpos1-torso.xpos2)*.875)/.8;
			
			if (_direction=='l')
			{
				tmpx=((tmpx-xcenter-(torso.xpos1-torso.xpos2)*.875)+llleg.xpos2)/.8;

				llleg.xvel+=tmpx;
				luleg.xvel+=tmpx;
				llleg.yvel+=tmpy;
				luleg.yvel+=tmpy;

				lkick=true;
				lf=false;
			}
			else
			{
				tmpx=((tmpx+xcenter+(torso.xpos1-torso.xpos2)*.875)-llleg.xpos2)/.8;

				rlleg.xvel+=tmpx;
				ruleg.xvel+=tmpx;
				rlleg.yvel+=tmpy;
				ruleg.yvel+=tmpy;

				rkick=true;
				rf=false;
			}
		}
	}
}

void character::move(char _direction)
{
	if (!lkick && !rkick && !_block && !lpunch && !rpunch && !_duck && alive)
	{
		if (direction!=_direction)
			direction=_direction;

		_move=true;
	}
}

void character::duck()
{
	if (!lkick && !rkick && !_move && !_duck && !inair && alive && reset[5]==0)
		if (torso.ypos2-llleg.ypos2>luleg.length && torso.ypos2-rlleg.ypos2>ruleg.length)
			_duck=true;
}

void character::jump()
{
	//move entire body up like moving
	if (!lkick && !rkick && !_duck && !_jump && !inair && alive)
		_jump=true;
}

void character::block()
{
	if (!_block && alive && reset[4]==0)
	{
		double tmpxl,tmpxr,tmpyl,tmpyr;

		if (direction=='r')
		{
			tmpxl=((head.xpos1+head.radius*2.5)-llarm.xpos2)/.3;
			tmpxr=((torso.xpos3+ruarm.length*1.8)-llarm.xpos2)/.3;
		}
		else
		{
			tmpxl=-1*((head.xpos1+head.radius*1.5)-llarm.xpos2)/.3;
			tmpxr=-1*((torso.xpos3+ruarm.length*.8)-llarm.xpos2)/.3;
		}

		tmpyl=((ycenter+(torso.ypos1-torso.ypos2)*.25+head.radius)-llarm.ypos2)/.3;
		tmpyr=(torso.ypos3-rlarm.ypos2)/.3;

		luarm.xvel+=tmpxl;
		llarm.xvel+=tmpxl;
		ruarm.xvel+=tmpxr;
		rlarm.xvel+=tmpxr;
		luarm.yvel+=tmpyl;
		llarm.yvel+=tmpyl;
		ruarm.yvel+=tmpyr;
		rlarm.yvel+=tmpyr;

		_block=true;
	}
}

void character::feelforce(character* othercharacter)
{
	sbpart* tmpmpart[8];
	sbpart* tmpopart[8];

	tmpmpart[0]=&luarm;
	tmpmpart[1]=&llarm;
	tmpmpart[2]=&ruarm;
	tmpmpart[3]=&rlarm;
	tmpmpart[4]=&luleg;
	tmpmpart[5]=&llleg;
	tmpmpart[6]=&ruleg;
	tmpmpart[7]=&rlleg;

	tmpopart[0]=&(*othercharacter).luarm;
	tmpopart[1]=&(*othercharacter).llarm;
	tmpopart[2]=&(*othercharacter).ruarm;
	tmpopart[3]=&(*othercharacter).rlarm;
	tmpopart[4]=&(*othercharacter).luleg;
	tmpopart[5]=&(*othercharacter).llleg;
	tmpopart[6]=&(*othercharacter).ruleg;
	tmpopart[7]=&(*othercharacter).rlleg;

	if (_block)
	{
		for (int i=0;i<4;i++)
		{
			//check arms with other arms and legs
			for (int j=0;j<8;j++)
			{
				//zero test
				if (tmpmpart[i]->xpos1-tmpmpart[i]->xpos2!=0.0 && tmpopart[j]->xpos1-tmpopart[j]->xpos2!=0.0)
				{
					double t,s;
					t=((tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(tmpmpart[i]->ypos1-tmpopart[j]->ypos1)
						-(tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(tmpmpart[i]->xpos1-tmpopart[j]->xpos1))
						/((tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)
						-(tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1));
					s=((tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)*(tmpmpart[i]->ypos1-tmpopart[j]->ypos1)
						-(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1)*(tmpmpart[i]->xpos1-tmpopart[j]->xpos1))
						/((tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)
						-(tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1));

					//do they collide in any way
					if (t<=1.0 && t>=0.0 && s<=1.0 && s>=0.0)
					{
						//NOTE: back and front don't matter
						double tmp1,tmp2;

						tmp1=tmpopart[j]->xvel;
						tmp2=tmpopart[j]->yvel;

						tmpopart[j]->xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/tmpopart[j]->weight;
						tmpopart[j]->yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/tmpopart[j]->weight;

						tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/tmpopart[j]->weight;
						tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/tmpopart[j]->weight;
					}
				}
			}		

			//check arms with torso
			//zero test
			if (tmpmpart[i]->xpos1-tmpmpart[i]->xpos2!=0.0 && (*othercharacter).torso.xpos1-(*othercharacter).torso.xpos2!=0.0)
			{
				double t,s;
				t=(((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(tmpmpart[i]->ypos1-(*othercharacter).torso.ypos1)
					-((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(tmpmpart[i]->xpos1-(*othercharacter).torso.xpos1))
					/(((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)
					-((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1));
				s=((tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)*(tmpmpart[i]->ypos1-(*othercharacter).torso.ypos1)
					-(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1)*(tmpmpart[i]->xpos1-(*othercharacter).torso.xpos1))
					/(((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)
					-((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1));

				//do they collide in any way
				if (t<=1.0 && t>=0.0 && s<=1.0 && s>=0.0)
				{
					//NOTE: back and front don't matter
					double tmp1,tmp2;

					tmp1=(*othercharacter).torso.xvel;
					tmp2=(*othercharacter).torso.yvel;

					(*othercharacter).torso.xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/(*othercharacter).torso.weight;
					(*othercharacter).torso.yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/(*othercharacter).torso.weight;

					tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/(*othercharacter).torso.weight;
					tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/(*othercharacter).torso.weight;
				}
			}

			//check arms with head

			/*v = P1 - P0
			  w = P - P0*/
			double vx,vy,wx,wy,c1,c2;

			vx=tmpmpart[i]->xpos2-tmpmpart[i]->xpos1;
			vy=tmpmpart[i]->ypos2-tmpmpart[i]->ypos1;
			wx=head.xpos1-tmpmpart[i]->xpos1;
			wy=head.ypos1-tmpmpart[i]->ypos1;

			/*if ( (c1 = w·v) <= 0 )
			  return d(P, P0)*/
			if ((c1=(wx*vx)+(wy*vy))<=0
				&& (sqrt((head.xpos1-tmpmpart[i]->xpos1)*(head.xpos1-tmpmpart[i]->xpos1)
				+ (head.ypos1-tmpmpart[i]->ypos1)*(head.ypos1-tmpmpart[i]->ypos1))<=head.radius))
			{
				double tmp1,tmp2;

				tmp1=(*othercharacter).head.xvel;
				tmp2=(*othercharacter).head.yvel;

				(*othercharacter).head.xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/(*othercharacter).head.weight;
				(*othercharacter).head.yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/(*othercharacter).head.weight;

				tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/(*othercharacter).head.weight;
				tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/(*othercharacter).head.weight;
			}

			/*if ( (c2 = v·v) <= c1 )
			  return d(P, P1)*/
			else if ((c2=(vx*vx)+(vy*vy))<=c1
				&& (sqrt((head.xpos1-tmpmpart[i]->xpos2)*(head.xpos1-tmpmpart[i]->xpos2)
				+ (head.ypos1-tmpmpart[i]->ypos2)*(head.ypos1-tmpmpart[i]->ypos2))<=head.radius))
			{
				double tmp1,tmp2;

				tmp1=(*othercharacter).head.xvel;
				tmp2=(*othercharacter).head.yvel;

				(*othercharacter).head.xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/(*othercharacter).head.weight;
				(*othercharacter).head.yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/(*othercharacter).head.weight;

				tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/(*othercharacter).head.weight;
				tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/(*othercharacter).head.weight;
			}

			else
			{
				/*b = c1 / c2
				  Pb = P0 + bv
				  return d(P, Pb)*/
				double b=c1/c2;
				double bx,by;
				bx=tmpmpart[i]->xpos1+b*vx;
				by=tmpmpart[i]->ypos1+b*vy;

				if (sqrt((head.xpos1-bx)*(head.xpos1-bx)
					+ (head.ypos1-by)*(head.ypos1-by))<=head.radius)
				{
					double tmp1,tmp2;

					tmp1=(*othercharacter).head.xvel;
					tmp2=(*othercharacter).head.yvel;

					(*othercharacter).head.xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/(*othercharacter).head.weight;
					(*othercharacter).head.yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/(*othercharacter).head.weight;

					tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/(*othercharacter).head.weight;
					tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/(*othercharacter).head.weight;
				}
			}
		}
	}

	else
	{
		//TODO: check torso with other arms and legs
		for (int j=0;j<8;j++)
		{
			//zero test
			if (torso.xpos1-torso.xpos2!=0.0 && tmpopart[j]->xpos1-tmpopart[j]->xpos2!=0.0)
			{
				double t,s;
				t=((tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(torso.ypos1-tmpopart[j]->ypos1)
					-(tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(torso.xpos1-tmpopart[j]->xpos1))
					/((tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(torso.xpos2-torso.xpos1)
					-(tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(torso.ypos2-torso.ypos1));
				s=((torso.xpos2-torso.xpos1)*(torso.ypos1-tmpopart[j]->ypos1)
					-(torso.ypos2-torso.ypos1)*(torso.xpos1-tmpopart[j]->xpos1))
					/((tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(torso.xpos2-torso.xpos1)
					-(tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(torso.ypos2-torso.ypos1));

				//do they collide in any way
				if (t<=1.0 && t>=0.0 && s<=1.0 && s>=0.0)
				{
					//NOTE: back and front don't matter
					double tmp1,tmp2;

					tmp1=tmpopart[j]->xvel;
					tmp2=tmpopart[j]->yvel;

					tmpopart[j]->xvel+=torso.xvel*torso.weight/tmpopart[j]->weight;
					tmpopart[j]->yvel+=torso.yvel*torso.weight/tmpopart[j]->weight;

					torso.xvel+=tmp1*torso.weight/tmpopart[j]->weight;
					torso.yvel+=tmp2*torso.weight/tmpopart[j]->weight;
				}
			}
		}		

		//check torso with torso
		//zero test
		if (torso.xpos1-torso.xpos2!=0.0 && (*othercharacter).torso.xpos1-(*othercharacter).torso.xpos2!=0.0)
		{
			double t,s;
			t=(((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(torso.ypos1-(*othercharacter).torso.ypos1)
				-((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(torso.xpos1-(*othercharacter).torso.xpos1))
				/(((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(torso.xpos2-torso.xpos1)
				-((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(torso.ypos2-torso.ypos1));
			s=((torso.xpos2-torso.xpos1)*(torso.ypos1-(*othercharacter).torso.ypos1)
				-(torso.ypos2-torso.ypos1)*(torso.xpos1-(*othercharacter).torso.xpos1))
				/(((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(torso.xpos2-torso.xpos1)
				-((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(torso.ypos2-torso.ypos1));

			//do they collide in any way
			if (t<=1.0 && t>=0.0 && s<=1.0 && s>=0.0)
			{
				//NOTE: back and front don't matter
				double tmp1,tmp2;

				tmp1=(*othercharacter).torso.xvel;
				tmp2=(*othercharacter).torso.yvel;

				(*othercharacter).torso.xvel+=torso.xvel*torso.weight/(*othercharacter).torso.weight;
				(*othercharacter).torso.yvel+=torso.yvel*torso.weight/(*othercharacter).torso.weight;

				torso.xvel+=tmp1*torso.weight/(*othercharacter).torso.weight;
				torso.yvel+=tmp2*torso.weight/(*othercharacter).torso.weight;
			}
		}

		//check torso with head

		/*v = P1 - P0
		  w = P - P0*/
		double vx,vy,wx,wy,c1,c2;

		vx=torso.xpos2-torso.xpos1;
		vy=torso.ypos2-torso.ypos1;
		wx=head.xpos1-torso.xpos1;
		wy=head.ypos1-torso.ypos1;

		/*if ( (c1 = w·v) <= 0 )
		  return d(P, P0)*/
		if ((c1=(wx*vx)+(wy*vy))<=0
			&& (sqrt((head.xpos1-torso.xpos1)*(head.xpos1-torso.xpos1)
			+ (head.ypos1-torso.ypos1)*(head.ypos1-torso.ypos1))<=head.radius))
		{
			double tmp1,tmp2;

			tmp1=(*othercharacter).head.xvel;
			tmp2=(*othercharacter).head.yvel;

			(*othercharacter).head.xvel+=torso.xvel*torso.weight/(*othercharacter).head.weight;
			(*othercharacter).head.yvel+=torso.yvel*torso.weight/(*othercharacter).head.weight;

			torso.xvel+=tmp1*torso.weight/(*othercharacter).head.weight;
			torso.yvel+=tmp2*torso.weight/(*othercharacter).head.weight;
		}

		/*if ( (c2 = v·v) <= c1 )
		  return d(P, P1)*/
		else if ((c2=(vx*vx)+(vy*vy))<=c1
			&& (sqrt((head.xpos1-torso.xpos2)*(head.xpos1-torso.xpos2)
			+ (head.ypos1-torso.ypos2)*(head.ypos1-torso.ypos2))<=head.radius))
		{
			double tmp1,tmp2;

			tmp1=(*othercharacter).head.xvel;
			tmp2=(*othercharacter).head.yvel;

			(*othercharacter).head.xvel+=torso.xvel*torso.weight/(*othercharacter).head.weight;
			(*othercharacter).head.yvel+=torso.yvel*torso.weight/(*othercharacter).head.weight;

			torso.xvel+=tmp1*torso.weight/(*othercharacter).head.weight;
			torso.yvel+=tmp2*torso.weight/(*othercharacter).head.weight;
		}

		else
		{
			/*b = c1 / c2
			  Pb = P0 + bv
			  return d(P, Pb)*/
			double b=c1/c2;
			double bx,by;
			bx=torso.xpos1+b*vx;
			by=torso.ypos1+b*vy;

			if (sqrt((head.xpos1-bx)*(head.xpos1-bx)
				+ (head.ypos1-by)*(head.ypos1-by))<=head.radius)
			{
				double tmp1,tmp2;

				tmp1=(*othercharacter).head.xvel;
				tmp2=(*othercharacter).head.yvel;

				(*othercharacter).head.xvel+=torso.xvel*torso.weight/(*othercharacter).head.weight;
				(*othercharacter).head.yvel+=torso.yvel*torso.weight/(*othercharacter).head.weight;

				torso.xvel+=tmp1*torso.weight/(*othercharacter).head.weight;
				torso.yvel+=tmp2*torso.weight/(*othercharacter).head.weight;
			}
		}
	}

	//check legs
	for (int i=4;i<8;i++)
	{
		//check legs with other arms and legs
		for (int j=0;j<8;j++)
		{
			//zero test
			if (tmpmpart[i]->xpos1-tmpmpart[i]->xpos2!=0.0 && tmpopart[j]->xpos1-tmpopart[j]->xpos2!=0.0)
			{
				double t,s;
				t=((tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(tmpmpart[i]->ypos1-tmpopart[j]->ypos1)
					-(tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(tmpmpart[i]->xpos1-tmpopart[j]->xpos1))
					/((tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)
					-(tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1));
				s=((tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)*(tmpmpart[i]->ypos1-tmpopart[j]->ypos1)
					-(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1)*(tmpmpart[i]->xpos1-tmpopart[j]->xpos1))
					/((tmpopart[j]->ypos2-tmpopart[j]->ypos1)*(tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)
					-(tmpopart[j]->xpos2-tmpopart[j]->xpos1)*(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1));

				//do they collide in any way
				if (t<=1.0 && t>=0.0 && s<=1.0 && s>=0.0)
				{
					//NOTE: back and front don't matter
					double tmp1,tmp2;

					tmp1=tmpopart[j]->xvel;
					tmp2=tmpopart[j]->yvel;

					tmpopart[j]->xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/tmpopart[j]->weight;
					tmpopart[j]->yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/tmpopart[j]->weight;

					tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/tmpopart[j]->weight;
					tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/tmpopart[j]->weight;
				}
			}
		}		

		//check legs with torso
		//zero test
		if (tmpmpart[i]->xpos1-tmpmpart[i]->xpos2!=0.0 && (*othercharacter).torso.xpos1-(*othercharacter).torso.xpos2!=0.0)
		{
			double t,s;
			t=(((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(tmpmpart[i]->ypos1-(*othercharacter).torso.ypos1)
				-((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(tmpmpart[i]->xpos1-(*othercharacter).torso.xpos1))
				/(((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)
				-((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1));
			s=((tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)*(tmpmpart[i]->ypos1-(*othercharacter).torso.ypos1)
				-(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1)*(tmpmpart[i]->xpos1-(*othercharacter).torso.xpos1))
				/(((*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1)*(tmpmpart[i]->xpos2-tmpmpart[i]->xpos1)
				-((*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1)*(tmpmpart[i]->ypos2-tmpmpart[i]->ypos1));

			//do they collide in any way
			if (t<=1.0 && t>=0.0 && s<=1.0 && s>=0.0)
			{
				//NOTE: back and front don't matter
				double tmp1,tmp2;

				tmp1=(*othercharacter).torso.xvel;
				tmp2=(*othercharacter).torso.yvel;

				(*othercharacter).torso.xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/(*othercharacter).torso.weight;
				(*othercharacter).torso.yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/(*othercharacter).torso.weight;

				tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/(*othercharacter).torso.weight;
				tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/(*othercharacter).torso.weight;
			}
		}

		//check legs with head

		/*v = P1 - P0
		  w = P - P0*/
		double vx,vy,wx,wy,c1,c2;

		vx=tmpmpart[i]->xpos2-tmpmpart[i]->xpos1;
		vy=tmpmpart[i]->ypos2-tmpmpart[i]->ypos1;
		wx=(*othercharacter).head.xpos1-tmpmpart[i]->xpos1;
		wy=(*othercharacter).head.ypos1-tmpmpart[i]->ypos1;

		/*if ( (c1 = w·v) <= 0 )
		  return d(P, P0)*/
		if ((c1=(wx*vx)+(wy*vy))<=0
			&& (sqrt(((*othercharacter).head.xpos1-tmpmpart[i]->xpos1)*((*othercharacter).head.xpos1-tmpmpart[i]->xpos1)
			+ ((*othercharacter).head.ypos1-tmpmpart[i]->ypos1)*((*othercharacter).head.ypos1-tmpmpart[i]->ypos1))
			<= (*othercharacter).head.radius))
		{
			double tmp1,tmp2;

			tmp1=(*othercharacter).head.xvel;
			tmp2=(*othercharacter).head.yvel;

			(*othercharacter).head.xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/(*othercharacter).head.weight;
			(*othercharacter).head.yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/(*othercharacter).head.weight;

			tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/(*othercharacter).head.weight;
			tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/(*othercharacter).head.weight;
		}

		/*if ( (c2 = v·v) <= c1 )
		  return d(P, P1)*/
		else if ((c2=(vx*vx)+(vy*vy))<=c1
			&& (sqrt(((*othercharacter).head.xpos1-tmpmpart[i]->xpos2)*((*othercharacter).head.xpos1-tmpmpart[i]->xpos2)
			+ ((*othercharacter).head.ypos1-tmpmpart[i]->ypos2)*((*othercharacter).head.ypos1-tmpmpart[i]->ypos2))
			<= (*othercharacter).head.radius))
		{
			double tmp1,tmp2;

			tmp1=(*othercharacter).head.xvel;
			tmp2=(*othercharacter).head.yvel;

			(*othercharacter).head.xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/(*othercharacter).head.weight;
			(*othercharacter).head.yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/(*othercharacter).head.weight;

			tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/(*othercharacter).head.weight;
			tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/(*othercharacter).head.weight;
		}

		else
		{
			/*b = c1 / c2
			  Pb = P0 + bv
			  return d(P, Pb)*/
			double b=c1/c2;
			double bx,by;
			bx=tmpmpart[i]->xpos1+b*vx;
			by=tmpmpart[i]->ypos1+b*vy;

			if (sqrt(((*othercharacter).head.xpos1-bx)*((*othercharacter).head.xpos1-bx)
				+ ((*othercharacter).head.ypos1-by)*((*othercharacter).head.ypos1-by))
				<= (*othercharacter).head.radius)
			{
				double tmp1,tmp2;

				tmp1=(*othercharacter).head.xvel;
				tmp2=(*othercharacter).head.yvel;

				(*othercharacter).head.xvel+=tmpmpart[i]->xvel*tmpmpart[i]->weight/(*othercharacter).head.weight;
				(*othercharacter).head.yvel+=tmpmpart[i]->yvel*tmpmpart[i]->weight/(*othercharacter).head.weight;

				tmpmpart[i]->xvel+=tmp1*tmpmpart[i]->weight/(*othercharacter).head.weight;
				tmpmpart[i]->yvel+=tmp2*tmpmpart[i]->weight/(*othercharacter).head.weight;
			}
		}
	}

	//check head
	//check head with legs and arms
	for (i=0;i<8;i++)
	{
		double vx,vy,wx,wy,c1,c2;

		vx=tmpopart[i]->xpos2-tmpopart[i]->xpos1;
		vy=tmpopart[i]->ypos2-tmpopart[i]->ypos1;
		wx=head.xpos1-tmpopart[i]->xpos1;
		wy=head.ypos1-tmpopart[i]->ypos1;

		/*if ( (c1 = w·v) <= 0 )
		  return d(P, P0)*/
		if ((c1=(wx*vx)+(wy*vy))<=0
			&& (sqrt((head.xpos1-tmpopart[i]->xpos1)*(head.xpos1-tmpopart[i]->xpos1)
			+ (head.ypos1-tmpopart[i]->ypos1)*(head.ypos1-tmpopart[i]->ypos1))<=head.radius))
		{
			double tmp1,tmp2;

			tmp1=head.xvel;
			tmp2=head.yvel;

			head.xvel+=tmpopart[i]->xvel*tmpopart[i]->weight/head.weight;
			head.yvel+=tmpopart[i]->yvel*tmpopart[i]->weight/head.weight;

			tmpopart[i]->xvel+=tmp1*tmpopart[i]->weight/head.weight;
			tmpopart[i]->yvel+=tmp2*tmpopart[i]->weight/head.weight;
		}

		/*if ( (c2 = v·v) <= c1 )
		  return d(P, P1)*/
		else if ((c2=(vx*vx)+(vy*vy))<=c1
			&& (sqrt((head.xpos1-tmpopart[i]->xpos2)*(head.xpos1-tmpopart[i]->xpos2)
			+ (head.ypos1-tmpopart[i]->ypos2)*(head.ypos1-tmpopart[i]->ypos2))<=head.radius))
		{
			double tmp1,tmp2;

			tmp1=head.xvel;
			tmp2=head.yvel;

			head.xvel+=tmpopart[i]->xvel*tmpopart[i]->weight/head.weight;
			head.yvel+=tmpopart[i]->yvel*tmpopart[i]->weight/head.weight;

			tmpopart[i]->xvel+=tmp1*tmpopart[i]->weight/head.weight;
			tmpopart[i]->yvel+=tmp2*tmpopart[i]->weight/head.weight;
		}

		else
		{
			/*b = c1 / c2
			  Pb = P0 + bv
			  return d(P, Pb)*/
			double b=c1/c2;
			double bx,by;
			bx=tmpopart[i]->xpos1+b*vx;
			by=tmpopart[i]->ypos1+b*vy;

			if (sqrt((head.xpos1-bx)*(head.xpos1-bx)
				+ (head.ypos1-by)*(head.ypos1-by))<=head.radius)
			{
				double tmp1,tmp2;

				tmp1=head.xvel;
				tmp2=head.yvel;

				head.xvel+=tmpopart[i]->xvel*tmpopart[i]->weight/head.weight;
				head.yvel+=tmpopart[i]->yvel*tmpopart[i]->weight/head.weight;

				tmpopart[i]->xvel+=tmp1*tmpopart[i]->weight/head.weight;
				tmpopart[i]->yvel+=tmp2*tmpopart[i]->weight/head.weight;
			}
		}
	}
	//check head with torso
	double vx,vy,wx,wy,c1,c2;

	vx=(*othercharacter).torso.xpos2-(*othercharacter).torso.xpos1;
	vy=(*othercharacter).torso.ypos2-(*othercharacter).torso.ypos1;
	wx=head.xpos1-(*othercharacter).torso.xpos1;
	wy=head.ypos1-(*othercharacter).torso.ypos1;

	/*if ( (c1 = w·v) <= 0 )
	  return d(P, P0)*/
	if ((c1=(wx*vx)+(wy*vy))<=0
		&& (sqrt((head.xpos1-(*othercharacter).torso.xpos1)*(head.xpos1-(*othercharacter).torso.xpos1)
		+ (head.ypos1-(*othercharacter).torso.ypos1)*(head.ypos1-(*othercharacter).torso.ypos1))<=head.radius))
	{
		double tmp1,tmp2;

		tmp1=head.xvel;
		tmp2=head.yvel;

		head.xvel+=(*othercharacter).torso.xvel*(*othercharacter).torso.weight/head.weight;
		head.yvel+=(*othercharacter).torso.yvel*(*othercharacter).torso.weight/head.weight;

		(*othercharacter).torso.xvel+=tmp1*(*othercharacter).torso.weight/head.weight;
		(*othercharacter).torso.yvel+=tmp2*(*othercharacter).torso.weight/head.weight;
	}

	/*if ( (c2 = v·v) <= c1 )
	  return d(P, P1)*/
	else if ((c2=(vx*vx)+(vy*vy))<=c1
		&& (sqrt((head.xpos1-(*othercharacter).torso.xpos2)*(head.xpos1-(*othercharacter).torso.xpos2)
		+ (head.ypos1-(*othercharacter).torso.ypos2)*(head.ypos1-(*othercharacter).torso.ypos2))<=head.radius))
	{
		double tmp1,tmp2;

		tmp1=head.xvel;
		tmp2=head.yvel;

		head.xvel+=(*othercharacter).torso.xvel*(*othercharacter).torso.weight/head.weight;
		head.yvel+=(*othercharacter).torso.yvel*(*othercharacter).torso.weight/head.weight;

		(*othercharacter).torso.xvel+=tmp1*(*othercharacter).torso.weight/head.weight;
		(*othercharacter).torso.yvel+=tmp2*(*othercharacter).torso.weight/head.weight;
	}

	else
	{
		/*b = c1 / c2
		  Pb = P0 + bv
		  return d(P, Pb)*/
		double b=c1/c2;
		double bx,by;
		bx=(*othercharacter).torso.xpos1+b*vx;
		by=(*othercharacter).torso.ypos1+b*vy;

		if (sqrt((head.xpos1-bx)*(head.xpos1-bx)
			+ (head.ypos1-by)*(head.ypos1-by))<=head.radius)
		{
			double tmp1,tmp2;

			tmp1=head.xvel;
			tmp2=head.yvel;

			head.xvel+=(*othercharacter).torso.xvel*(*othercharacter).torso.weight/head.weight;
			head.yvel+=(*othercharacter).torso.yvel*(*othercharacter).torso.weight/head.weight;

			(*othercharacter).torso.xvel+=tmp1*(*othercharacter).torso.weight/head.weight;
			(*othercharacter).torso.yvel+=tmp2*(*othercharacter).torso.weight/head.weight;
		}
	}	

	//check head with head
	if (sqrt((head.xpos1-(*othercharacter).head.xpos1)*(head.xpos1-(*othercharacter).head.xpos1)
		+ (head.ypos1-(*othercharacter).head.ypos1)*(head.ypos1-(*othercharacter).head.ypos1))
		<= (head.radius+(*othercharacter).head.radius))
	{
		double tmp1,tmp2;

		tmp1=head.xvel;
		tmp2=head.yvel;

		head.xvel+=(*othercharacter).head.xvel*(*othercharacter).head.weight/head.weight;
		head.yvel+=(*othercharacter).head.yvel*(*othercharacter).head.weight/head.weight;

		(*othercharacter).head.xvel+=tmp1*(*othercharacter).head.weight/head.weight;
		(*othercharacter).head.yvel+=tmp2*(*othercharacter).head.weight/head.weight;		
	}
}

void character::feelforce(vector<pointline>* lines,vector<pointcircle>* circles,
						  double lxview,double uxview,double lyview,double uyview)
{

	if (alive)
	{
		//add the dt's to all appropriate animates
		if (lpunch)
			animate[0]+=dt;
		if (rpunch)
			animate[1]+=dt;
		if (lkick)
			animate[2]+=dt;
		if (rkick)
			animate[3]+=dt;
		if (_block)
			animate[4]+=dt;
		if (_duck)
			animate[5]+=dt;
		if (_jump)
			animate[6]+=dt;
		if (_move)
			animate[7]+=dt;

		//lpunch
		if (reset[0]!=0) {
			reset[0]-=dt;
			if (reset[0]<0)
				reset[0]=0; }
		//rpunch
		if (reset[1]!=0) {
			reset[1]-=dt;
			if (reset[1]<0)
				reset[1]=0; }
		//lkick
		if (reset[2]!=0) {
			reset[2]-=dt;
			if (reset[2]<0)
				reset[2]=0; }
		//rkick
		if (reset[3]!=0) {
			reset[3]-=dt;
			if (reset[3]<0)
				reset[3]=0; }
		//block
		if (reset[4]!=0) {
			reset[4]-=dt;
			if (reset[4]<0)
				reset[4]=0; }
		//duck
		if (reset[5]!=0) {
			reset[5]-=dt;
			if (reset[5]<0)
				reset[5]=0; }

		//check all bool values and reset if done
		//jump=1000
		if (animate[6]>1) {
			animate[6]=0;
			_jump=false; }

		//punch=500
		if (animate[0]>.4) {
			animate[0]=0;
			lpunch=false;
			reset[0]=1.0; }

		if (animate[1]>.5) {
			animate[1]=0;
			rpunch=false;
			reset[1]=1.0; }

		//kick=800
		if (animate[2]>.8) {
			animate[2]=0;
			lkick=false;
			reset[2]=1.0; }

		if (animate[3]>.8) {
			animate[3]=0;
			rkick=false;
			reset[3]=1.0; }

		//block=1500
		if (animate[4]>1.5) {
			animate[4]=0;
			_block=false;
			reset[4]=2; }

		//duck=400
		//reconsider duck movement because can hold duck
		if (animate[5]>.4) {
			animate[5]=0;
			_duck=false;
			reset[5]=.4; }

		//move=200;
		if (animate[7]>.2) {
			animate[7]=0;
			_move=false; }

		//move jump and move into here because they need to be independant of the others
		//they can't use follows in the normal sense
		if (_jump)
		{
			double move=(llleg.length+luleg.length);
			inair=true;

			ycenter+=dt*move;

			torso.ypos1+=dt*move;
			torso.ypos2+=dt*move;
			torso.ypos3+=dt*move;

			llarm.ypos1+=dt*move;
			llarm.ypos2+=dt*move;

			luarm.ypos1+=dt*move;
			luarm.ypos2+=dt*move;

			rlarm.ypos1+=dt*move;
			rlarm.ypos2+=dt*move;

			ruarm.ypos1+=dt*move;
			ruarm.ypos2+=dt*move;	

			head.ypos1+=dt*move;
			head.ypos2+=dt*move;

			llleg.ypos1+=dt*move;
			llleg.ypos2+=dt*move;

			luleg.ypos1+=dt*move;
			luleg.ypos2+=dt*move;

			rlleg.ypos1+=dt*move;
			rlleg.ypos2+=dt*move;

			ruleg.ypos1+=dt*move;
			ruleg.ypos2+=dt*move;
		}

		//TODO: reconsider move: keep upper body stiff but move legs in a shuffle
		//	when shuffle check floor and adjust properly
		//	split the animation in half, move one foot and let gravity take over and move other
		if (_move)
		{
			double move;

			if (direction=='r')
				move=2;
			else
				move=-2;

			xcenter+=dt*move;

			torso.xpos1+=dt*move;
			torso.xpos2+=dt*move;
			torso.xpos3+=dt*move;

			llarm.xpos1+=dt*move;
			llarm.xpos2+=dt*move;

			luarm.xpos1+=dt*move;
			luarm.xpos2+=dt*move;

			rlarm.xpos1+=dt*move;
			rlarm.xpos2+=dt*move;

			ruarm.xpos1+=dt*move;
			ruarm.xpos2+=dt*move;	

			head.xpos1+=dt*move;
			head.xpos2+=dt*move;

			llleg.xpos1+=dt*move;
			llleg.xpos2+=dt*move;

			luleg.xpos1+=dt*move;
			luleg.xpos2+=dt*move;

			rlleg.xpos1+=dt*move;
			rlleg.xpos2+=dt*move;

			ruleg.xpos1+=dt*move;
			ruleg.xpos2+=dt*move;
		}

		//move the knees and the rest of the body down like moving
		if (_duck)
		{
			double move;

			move=luleg.length/.4;

			ycenter-=dt*move;

			llarm.ypos1-=dt*move;
			llarm.ypos2-=dt*move;

			luarm.ypos1-=dt*move;
			luarm.ypos2-=dt*move;

			rlarm.ypos1-=dt*move;
			rlarm.ypos2-=dt*move;

			ruarm.ypos1-=dt*move;
			ruarm.ypos2-=dt*move;	

			head.ypos1-=dt*move;
			head.ypos2-=dt*move;

			torso.yvel-=move;
		}
	}

	//check all bool values and set the velocity here if false
	//set the velocity to some const or distance/1000? if not default
	if (!lpunch && !_block)
	{
		if (direction=='r')
		{
			luarm.xvel=(xcenter+luarm.length*.89100652 - luarm.xpos2)/1.5; //based off of cos(-27)
			luarm.yvel=(ycenter+torso.length/4.0-luarm.length*.45399049 - luarm.ypos2)/1.5;

			llarm.xvel=(xcenter+luarm.length*.89100652+llarm.length*.58778525 - llarm.xpos2)/1.5; //based off of cos(54)
			llarm.yvel=(ycenter+torso.length/4.0-luarm.length*.45399049+llarm.length*.80901699 - llarm.ypos2)/1.5;
		}
		if (direction=='l')
		{
			luarm.xvel=(xcenter-luarm.length*.89100652 - luarm.xpos2)/1.5; //based off of cos(-27)
			luarm.yvel=(ycenter+torso.length/4.0-luarm.length*.45399049 - luarm.ypos2)/1.5;

			llarm.xvel=(xcenter-luarm.length*.89100652-llarm.length*.58778525 - llarm.xpos2)/1.5; //based off of cos(54)
			llarm.yvel=(ycenter+torso.length/4.0-luarm.length*.45399049+llarm.length*.80901699 - llarm.ypos2)/1.5;
		}
	}

	if (!rpunch && !_block)
	{
		if (direction=='r')
		{
			ruarm.xvel=(xcenter+ruarm.length*.37460659 - ruarm.xpos2)/1.5; //based off of cos(-68)
			ruarm.yvel=(ycenter+torso.length/4.0-ruarm.length*.92718385 - ruarm.ypos2)/1.5;

			rlarm.xvel=(xcenter+ruarm.length*.37460659+ruarm.length*.5 - rlarm.xpos2)/1.5; //based off of cos(60)
			rlarm.yvel=(ycenter+torso.length/4.0-ruarm.length*.92718385+ruarm.length*.86602540 - rlarm.ypos2)/1.5;
		}
		if (direction=='l')
		{
			ruarm.xvel=(xcenter-ruarm.length*.37460659 - ruarm.xpos2)/1.5; //based off of cos(-68)
			ruarm.yvel=(ycenter+torso.length/4.0-ruarm.length*.92718385 - ruarm.ypos2)/1.5;

			rlarm.xvel=(xcenter-ruarm.length*.37460659-ruarm.length*.5 - rlarm.xpos2)/1.5; //based off of cos(60)
			rlarm.yvel=(ycenter+torso.length/4.0-ruarm.length*.92718385+ruarm.length*.86602540 - rlarm.ypos2)/1.5;
		}
	}

	if (!rkick && !_duck && !_move)
	{
		ruleg.xvel=(xcenter+ruleg.length*.61566148 - ruleg.xpos2)/1.5;	//based off of sin(38)
		ruleg.yvel=((ycenter-torso.length/2.0-ruleg.length*.78801075) - ruleg.ypos2)/1.5;

		rlleg.xvel=((xcenter+ruleg.length*.61566148+rlleg.length*.13917310) - rlleg.xpos2)/1.5; //based off of sin(8)
		rlleg.yvel=((ycenter-torso.length/2.0-ruleg.length*.78801075-rlleg.length*.99026807) - rlleg.ypos2)/1.5;
	}

	if (!lkick && !_duck && !_move)
	{
		luleg.xvel=(xcenter-luleg.length*.61566148 - luleg.xpos2)/1.5;
		luleg.yvel=((ycenter-torso.length/2.0-luleg.length*.78801075) - luleg.ypos2)/1.5;

		llleg.xvel=((xcenter-luleg.length*.61566148-llleg.length*.13917310) - llleg.xpos2)/1.5;
		llleg.yvel=((ycenter-torso.length/2.0-luleg.length*.78801075-llleg.length*.99026807) - llleg.ypos2)/1.5;
	}

	//move the guy up relative to the ground he's on
	if (!inair && !_duck)
	{
		double liney=-1.0;

		for (int i=0;i<lines->size();i++)
		{

			if ((((*lines)[i].x1>=lxview && (*lines)[i].x1<=uxview)
				|| ((*lines)[i].x2>=lxview && (*lines)[i].x2<=uxview))
				&& (((*lines)[i].y1>=lyview && (*lines)[i].y1<=uyview)
				|| ((*lines)[i].y2>=lyview && (*lines)[i].y2<=uyview)))
			{
				double m,b;
				if (((*lines)[i].x2-(*lines)[i].x1)!=0.0)
				{
					m=((*lines)[i].y2-(*lines)[i].y1)/((*lines)[i].x2-(*lines)[i].x1);
					b=(((*lines)[i].y2-(*lines)[i].y1)/((*lines)[i].x2-(*lines)[i].x1))*-1*(*lines)[i].x1+(*lines)[i].y1;

					//check feet and figure out if this is our line
					if ((abs(llleg.ypos2-(m*llleg.xpos2+b))<.01 && (*lines)[i].x1<=llleg.xpos2 && (*lines)[i].x2>=llleg.xpos2)
						|| (abs(rlleg.ypos2-(m*rlleg.xpos2+b))<.01 && (*lines)[i].x1<=rlleg.xpos2 && (*lines)[i].x2>=rlleg.xpos2))
					{
						liney=m*torso.xpos2+b;
						break;
					}
				}
			}
		}
		if (liney!=-1.0)
		{
			double move=luleg.length*.78801075+llleg.length*.99026807;
			move=liney-torso.ypos2+move;

			ycenter+=dt*move;

			torso.ypos1+=dt*move;
			torso.ypos2+=dt*move;
			torso.ypos3+=dt*move;

			llarm.ypos1+=dt*move;
			llarm.ypos2+=dt*move;

			luarm.ypos1+=dt*move;
			luarm.ypos2+=dt*move;

			rlarm.ypos1+=dt*move;
			rlarm.ypos2+=dt*move;

			ruarm.ypos1+=dt*move;
			ruarm.ypos2+=dt*move;	

			head.ypos1+=dt*move;
			head.ypos2+=dt*move;

			llleg.ypos1+=dt*move;
			llleg.ypos2+=dt*move;

			luleg.ypos1+=dt*move;
			luleg.ypos2+=dt*move;

			rlleg.ypos1+=dt*move;
			rlleg.ypos2+=dt*move;

			ruleg.ypos1+=dt*move;
			ruleg.ypos2+=dt*move;
		}
	}

	head.xvel=(xcenter - head.xpos1)/3;
    head.yvel=(ycenter+torso.length/2.0+head.radius - head.ypos1)/3;	

	torso.xvel=(xcenter - torso.xpos1)/3;
	torso.yvel=(ycenter+torso.length/2.0 - torso.ypos1)/3;

	if (!_jump && inair)
	{
		double move=-2.0;
		inair=true;

		ycenter+=dt*move;

		torso.ypos1+=dt*move;
		torso.ypos2+=dt*move;
		torso.ypos3+=dt*move;

		llarm.ypos1+=dt*move;
		llarm.ypos2+=dt*move;

		luarm.ypos1+=dt*move;
		luarm.ypos2+=dt*move;

		rlarm.ypos1+=dt*move;
		rlarm.ypos2+=dt*move;

		ruarm.ypos1+=dt*move;
		ruarm.ypos2+=dt*move;	

		head.ypos1+=dt*move;
		head.ypos2+=dt*move;

		llleg.ypos1+=dt*move;
		llleg.ypos2+=dt*move;

		luleg.ypos1+=dt*move;
		luleg.ypos2+=dt*move;

		rlleg.ypos1+=dt*move;
		rlleg.ypos2+=dt*move;

		ruleg.ypos1+=dt*move;
		ruleg.ypos2+=dt*move;		
	}

	//then follows each bodypart to the velocity*dt by 'f'
	followsh(head.xvel*dt+head.xpos1,head.yvel*dt+head.ypos1,'t');
	followst(torso.xvel+torso.xpos1,torso.yvel+torso.ypos1,'t');
	follows(&luarm,luarm.xvel*dt+luarm.xpos2,luarm.yvel*dt+luarm.ypos2,'f');
	follows(&llarm,llarm.xvel*dt+llarm.xpos2,llarm.yvel*dt+llarm.ypos2,'f');
	follows(&ruarm,ruarm.xvel*dt+ruarm.xpos2,ruarm.yvel*dt+ruarm.ypos2,'f');
	follows(&rlarm,rlarm.xvel*dt+rlarm.xpos2,rlarm.yvel*dt+rlarm.ypos2,'f');
	follows(&luleg,luleg.xvel*dt+luleg.xpos2,luleg.yvel*dt+luleg.ypos2,'f');
	follows(&llleg,llleg.xvel*dt+llleg.xpos2,llleg.yvel*dt+llleg.ypos2,'f');
	follows(&ruleg,ruleg.xvel*dt+ruleg.xpos2,ruleg.yvel*dt+ruleg.ypos2,'f');
	follows(&rlleg,rlleg.xvel*dt+rlleg.xpos2,rlleg.yvel*dt+rlleg.ypos2,'f');

	//set inair as true
	//the collision functions will deal with it being false
	inair=true;
	lf=false;
	rf=false;

	//check collisions with the lines
	for (int i=0;i<lines->size();i++)
	{

		if ((((*lines)[i].x1>=lxview && (*lines)[i].x1<=uxview)
			|| ((*lines)[i].x2>=lxview && (*lines)[i].x2<=uxview))
			&& (((*lines)[i].y1>=lyview && (*lines)[i].y1<=uyview)
			|| ((*lines)[i].y2>=lyview && (*lines)[i].y2<=uyview)))
		{
			if (abs(((*lines)[i].x2-(*lines)[i].x1))<0.01)
			{
				//vertical lines x collision
				if (direction=='r')
				{
					if (rlarm.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& rlarm.ypos2>=(*lines)[i].y1 && rlarm.ypos2<=(*lines)[i].y2)
						follows(&rlarm,(*lines)[i].x1,rlarm.ypos2,'f');
					if (llarm.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& llarm.ypos2>=(*lines)[i].y1 && llarm.ypos2<=(*lines)[i].y2)
						follows(&llarm,(*lines)[i].x1,llarm.ypos2,'f');
					if (ruarm.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& ruarm.ypos2>=(*lines)[i].y1 && ruarm.ypos2<=(*lines)[i].y2)
						follows(&ruarm,(*lines)[i].x1,ruarm.ypos2,'f');
					if (luarm.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& luarm.ypos2>=(*lines)[i].y1 && luarm.ypos2<=(*lines)[i].y2)
						follows(&luarm,(*lines)[i].x1,luarm.ypos2,'f');

					if (rlleg.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& rlleg.ypos2>=(*lines)[i].y1 && rlleg.ypos2<=(*lines)[i].y2)
						follows(&rlleg,(*lines)[i].x1,rlleg.ypos2,'f');
					if (llleg.xpos2>=(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& llleg.ypos2>(*lines)[i].y1 && llleg.ypos2<=(*lines)[i].y2)
						follows(&llleg,(*lines)[i].x1,llleg.ypos2,'f');
					if (ruleg.xpos2>=(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& ruleg.ypos2>(*lines)[i].y1 && ruleg.ypos2<=(*lines)[i].y2)
						follows(&ruleg,(*lines)[i].x1,ruleg.ypos2,'f');
					if (luleg.xpos2>=(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& luleg.ypos2>(*lines)[i].y1 && luleg.ypos2<=(*lines)[i].y2)
						follows(&luleg,(*lines)[i].x1,luleg.ypos2,'f');

					if (head.xpos1+head.radius>(*lines)[i].x1 && xcenter<(*lines)[i].x1
						&& head.ypos1>=(*lines)[i].y1 && head.ypos1<=(*lines)[i].y2)
						followsh((*lines)[i].x1-head.radius,head.ypos1,'t');

					if (abs(xcenter-(*lines)[i].x1)<1
						&& ycenter>=(*lines)[i].y1 && ycenter<=(*lines)[i].y2)
					{
						direction='l';
						_move=true;
					}
				}
				else
				{
					if (rlarm.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& rlarm.ypos2>=(*lines)[i].y1 && rlarm.ypos2<=(*lines)[i].y2)
						follows(&rlarm,(*lines)[i].x1,rlarm.ypos2,'f');
					if (llarm.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& llarm.ypos2>=(*lines)[i].y1 && llarm.ypos2<=(*lines)[i].y2)
						follows(&llarm,(*lines)[i].x1,llarm.ypos2,'f');
					if (ruarm.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& ruarm.ypos2>=(*lines)[i].y1 && ruarm.ypos2<=(*lines)[i].y2)
						follows(&ruarm,(*lines)[i].x1,ruarm.ypos2,'f');
					if (luarm.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& luarm.ypos2>=(*lines)[i].y1 && luarm.ypos2<=(*lines)[i].y2)
						follows(&luarm,(*lines)[i].x1,luarm.ypos2,'f');

					if (rlleg.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& rlleg.ypos2>=(*lines)[i].y1 && rlleg.ypos2<=(*lines)[i].y2)
						follows(&rlleg,(*lines)[i].x1,rlleg.ypos2,'f');
					if (llleg.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& llleg.ypos2>=(*lines)[i].y1 && llleg.ypos2<=(*lines)[i].y2)
						follows(&llleg,(*lines)[i].x1,llleg.ypos2,'f');
					if (ruleg.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& ruleg.ypos2>=(*lines)[i].y1 && ruleg.ypos2<=(*lines)[i].y2)
						follows(&ruleg,(*lines)[i].x1,ruleg.ypos2,'f');
					if (luleg.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& luleg.ypos2>=(*lines)[i].y1 && luleg.ypos2<=(*lines)[i].y2)
						follows(&luleg,(*lines)[i].x1,luleg.ypos2,'f');

					if (head.xpos1+head.radius<(*lines)[i].x1 && xcenter>(*lines)[i].x1
						&& head.ypos1>=(*lines)[i].y1 && head.ypos1<=(*lines)[i].y2)
						followsh((*lines)[i].x1+head.radius,head.ypos1,'t');

					if (abs(xcenter-(*lines)[i].x1)<1
						&& ycenter>=(*lines)[i].y1 && ycenter<=(*lines)[i].y2)
					{
						direction='r';
						_move=true;
					}
				}
			}
			else
			{
				double m,b;
				m=((*lines)[i].y2-(*lines)[i].y1)/((*lines)[i].x2-(*lines)[i].x1);
				b=(((*lines)[i].y2-(*lines)[i].y1)/((*lines)[i].x2-(*lines)[i].x1))*-1*(*lines)[i].x1+(*lines)[i].y1;

				//set inair bool
				if ((llleg.ypos2<=(m*llleg.xpos2+b) || rlleg.ypos2<=(m*rlleg.xpos2+b))
					&& (head.ypos1+head.radius)>(m*head.xpos1+b)
					&& ((*lines)[i].x1<=llleg.xpos2 && (*lines)[i].x2>=llleg.xpos2
					|| (*lines)[i].x1<=rlleg.xpos2 && (*lines)[i].x2>=rlleg.xpos2))
				{
					inair=false;
					_jump=false;
				}

				//check feet
				if (abs(llleg.ypos2-(m*llleg.xpos2+b))<.1 && !inair
					&& (*lines)[i].x1<=llleg.xpos2 && (*lines)[i].x2>=llleg.xpos2)
					lf=true;

				if (abs(rlleg.ypos2-(m*rlleg.xpos2+b))<.1 && !inair
					&& (*lines)[i].x1<=rlleg.xpos2 && (*lines)[i].x2>=rlleg.xpos2)
					rf=true;

				//collision with lines, when hit the line stop the motion and move back on top of line
				if (abs(m)<(1.0/3.0) && llleg.ypos2<m*llleg.xpos2+b && !inair
					&& (*lines)[i].x1<=llleg.xpos2 && (*lines)[i].x2>=llleg.xpos2
					&& luleg.ypos2>m*llleg.xpos2+b)
					follows(&llleg,llleg.xpos2,m*llleg.xpos2+b,'f');

				if (abs(m)<(1.0/3.0) && rlleg.ypos2<m*rlleg.xpos2+b && !inair
					&& (*lines)[i].x1<=rlleg.xpos2 && (*lines)[i].x2>=rlleg.xpos2
					&& ruleg.ypos2>m*rlleg.xpos2+b)
					follows(&rlleg,rlleg.xpos2,m*rlleg.xpos2+b,'f'); //check fb variable at all steps
			
				if (abs(m)<(1.0/3.0) && llarm.ypos2<m*llarm.xpos2+b && !inair
					&& (*lines)[i].x1<=llarm.xpos2 && (*lines)[i].x2>=llarm.xpos2)
					follows(&llarm,llarm.xpos2,m*llarm.xpos2+b,'f');
				
				if (abs(m)<(1.0/3.0) && rlarm.ypos2<m*rlarm.xpos2+b && !inair
					&& (*lines)[i].x1<=rlarm.xpos2 && (*lines)[i].x2>=rlarm.xpos2)
					follows(&rlarm,rlarm.xpos2,m*rlarm.xpos2+b,'f');

				if (abs(m)<(1.0/3.0) && (head.ypos1-head.radius)<m*head.xpos1+b && !inair
					&& (*lines)[i].x1<=head.xpos1 && (*lines)[i].x2>=head.xpos1)
					followsh(head.xpos1,m*head.xpos1+b+head.radius,'t'); //check fb variable at all steps

				//TODO: check the x collision with walls
				//	slope > 1/3
				if (abs(m)>=(1.0/3.0))
				{
				/*	if (rlarm.xpos2

						&& llleg.ypos2<m*llleg.xpos2+b && !inair
						&& (*lines)[i].x1<=llleg.xpos2 && (*lines)[i].x2>=llleg.xpos2)
						follows(&llleg,llleg.xpos2,m*llleg.xpos2+b,'f');

					if (abs(m)>=(1.0/3.0) && rlleg.ypos2<m*rlleg.xpos2+b && !inair
						&& (*lines)[i].x1<=rlleg.xpos2 && (*lines)[i].x2>=rlleg.xpos2)
						follows(&rlleg,rlleg.xpos2,m*rlleg.xpos2+b,'f');


					if (direction=='r')
					{
						if (rlarm.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& rlarm.ypos2>(*lines)[i].y1 && rlarm.ypos2<(*lines)[i].y2)
							follows(&rlarm,(*lines)[i].x1,rlarm.ypos2,'f');
						if (llarm.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& llarm.ypos2>(*lines)[i].y1 && llarm.ypos2<(*lines)[i].y2)
							follows(&llarm,(*lines)[i].x1,llarm.ypos2,'f');
						if (ruarm.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& ruarm.ypos2>(*lines)[i].y1 && ruarm.ypos2<(*lines)[i].y2)
							follows(&ruarm,(*lines)[i].x1,ruarm.ypos2,'f');
						if (luarm.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& luarm.ypos2>(*lines)[i].y1 && luarm.ypos2<(*lines)[i].y2)
							follows(&luarm,(*lines)[i].x1,luarm.ypos2,'f');

						if (rlleg.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& rlleg.ypos2>(*lines)[i].y1 && rlleg.ypos2<(*lines)[i].y2)
							follows(&rlleg,(*lines)[i].x1,rlleg.ypos2,'f');
						if (llleg.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& llleg.ypos2>(*lines)[i].y1 && llleg.ypos2<(*lines)[i].y2)
							follows(&llleg,(*lines)[i].x1,llleg.ypos2,'f');
						if (ruleg.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& ruleg.ypos2>(*lines)[i].y1 && ruleg.ypos2<(*lines)[i].y2)
							follows(&ruleg,(*lines)[i].x1,ruleg.ypos2,'f');
						if (luleg.xpos2>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& luleg.ypos2>(*lines)[i].y1 && luleg.ypos2<(*lines)[i].y2)
							follows(&luleg,(*lines)[i].x1,luleg.ypos2,'f');

						if (head.xpos1+head.radius>(*lines)[i].x1 && xcenter<(*lines)[i].x1
							&& head.ypos1>(*lines)[i].y1 && head.ypos1<(*lines)[i].y2)
							follows(&head,(*lines)[i].x1-head.radius,head.ypos1,'t');
					}
					else
					{
						if (rlarm.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& rlarm.ypos2>(*lines)[i].y1 && rlarm.ypos2<(*lines)[i].y2)
							follows(&rlarm,(*lines)[i].x1,rlarm.ypos2,'f');
						if (llarm.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& llarm.ypos2>(*lines)[i].y1 && llarm.ypos2<(*lines)[i].y2)
							follows(&llarm,(*lines)[i].x1,llarm.ypos2,'f');
						if (ruarm.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& ruarm.ypos2>(*lines)[i].y1 && ruarm.ypos2<(*lines)[i].y2)
							follows(&ruarm,(*lines)[i].x1,ruarm.ypos2,'f');
						if (luarm.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& luarm.ypos2>(*lines)[i].y1 && luarm.ypos2<(*lines)[i].y2)
							follows(&luarm,(*lines)[i].x1,luarm.ypos2,'f');

						if (rlleg.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& rlleg.ypos2>(*lines)[i].y1 && rlleg.ypos2<(*lines)[i].y2)
							follows(&rlleg,(*lines)[i].x1,rlleg.ypos2,'f');
						if (llleg.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& llleg.ypos2>(*lines)[i].y1 && llleg.ypos2<(*lines)[i].y2)
							follows(&llleg,(*lines)[i].x1,llleg.ypos2,'f');
						if (ruleg.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& ruleg.ypos2>(*lines)[i].y1 && ruleg.ypos2<(*lines)[i].y2)
							follows(&ruleg,(*lines)[i].x1,ruleg.ypos2,'f');
						if (luleg.xpos2<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& luleg.ypos2>(*lines)[i].y1 && luleg.ypos2<(*lines)[i].y2)
							follows(&luleg,(*lines)[i].x1,luleg.ypos2,'f');

						if (head.xpos1+head.radius<(*lines)[i].x1 && xcenter>(*lines)[i].x1
							&& head.ypos1>(*lines)[i].y1 && head.ypos1<(*lines)[i].y2)
							follows(&head,(*lines)[i].x1+head.radius,head.ypos1,'t');
					}*/
				}
			}
		}
	}

/*	sbpart* part[8];

	part[0]=&luarm;
	part[1]=&llarm;
	part[2]=&ruarm;
	part[3]=&rlarm;
	part[4]=&luleg;
	part[5]=&llleg;
	part[6]=&ruleg;
	part[7]=&rlleg;

	for (i=0;i<circles->size();i++)
	{
		//TODO: add collision with circles
		//		check scope of the circle first
		//		mimic line

		if ((((*circles)[i].x-(*circles)[i].r>=lxview && (*circles)[i].x-(*circles)[i].r<=uxview)
			|| ((*circles)[i].x+(*circles)[i].r>=lxview && (*circles)[i].x+(*circles)[i].r<=uxview))
			&& (((*circles)[i].y-(*circles)[i].r>=lyview && (*circles)[i].y-(*circles)[i].r<=uyview)
			|| ((*circles)[i].y+(*circles)[i].r>=lyview && (*circles)[i].y+(*circles)[i].r<=uyview)))
		{
			//check circle with legs and arms
			for (int j=0;j<8;j++)
			{
				double vx,vy,wx,wy,c1,c2;

				vx=part[j]->xpos2-part[j]->xpos1;
				vy=part[j]->ypos2-part[j]->ypos1;
				wx=(*circles)[i].x-part[j]->xpos1;
				wy=(*circles)[i].y-part[j]->ypos1;

				/*if ( (c1 = w·v) <= 0 )
				  return d(P, P0)*/
/*				if ((c1=(wx*vx)+(wy*vy))<=0
					&& (sqrt(((*circles)[i].x-part[j]->xpos1)*((*circles)[i].x-part[j]->xpos1)
					+ ((*circles)[i].y-part[j]->ypos1)*((*circles)[i].y-part[j]->ypos1))<=head.radius))
				{
//ADD
				}

				/*if ( (c2 = v·v) <= c1 )
				  return d(P, P1)*/
/*				else if ((c2=(vx*vx)+(vy*vy))<=c1
					&& (sqrt(((*circles)[i].x-part[j]->xpos2)*((*circles)[i].x-part[j]->xpos2)
					+ ((*circles)[i].y-part[j]->ypos2)*((*circles)[i].y-part[j]->ypos2))<=head.radius))
				{
//ADD
				}

				else
				{
					/*b = c1 / c2
					  Pb = P0 + bv
					  return d(P, Pb)*/
/*					double b=c1/c2;
					double bx,by;
					bx=part[j]->xpos1+b*vx;
					by=part[j]->ypos1+b*vy;

					if (sqrt(((*circles)[i].x-bx)*((*circles)[i].x-bx)
						+ ((*circles)[i].y-by)*((*circles)[i].y-by))<=head.radius)
					{
//ADD
					}
				}
			}
			//check circle with torso
			double vx,vy,wx,wy,c1,c2;

			vx=torso.xpos2-torso.xpos1;
			vy=torso.ypos2-torso.ypos1;
			wx=(*circles)[i].x-torso.xpos1;
			wy=(*circles)[i].y-torso.ypos1;

			/*if ( (c1 = w·v) <= 0 )
			  return d(P, P0)*/
/*			if ((c1=(wx*vx)+(wy*vy))<=0
				&& (sqrt(((*circles)[i].x-torso.xpos1)*((*circles)[i].x-torso.xpos1)
				+ ((*circles)[i].y-torso.ypos1)*((*circles)[i].y-torso.ypos1))<=head.radius))
			{
//ADD
			}

			/*if ( (c2 = v·v) <= c1 )
			  return d(P, P1)*/
/*			else if ((c2=(vx*vx)+(vy*vy))<=c1
				&& (sqrt(((*circles)[i].x-torso.xpos2)*((*circles)[i].x-torso.xpos2)
				+ ((*circles)[i].y-torso.ypos2)*((*circles)[i].y-torso.ypos2))<=head.radius))
			{
//ADD
			}

			else
			{
				/*b = c1 / c2
				  Pb = P0 + bv
				  return d(P, Pb)*/
/*				double b=c1/c2;
				double bx,by;
				bx=torso.xpos1+b*vx;
				by=torso.ypos1+b*vy;

				if (sqrt(((*circles)[i].x-bx)*((*circles)[i].x-bx)
					+ ((*circles)[i].y-by)*((*circles)[i].y-by))<=head.radius)
				{
//ADD
				}
			}	

			//check circle with head
			if (sqrt((head.xpos1-(*circles)[i].x)*(head.xpos1-(*circles)[i].x)
				+ (head.ypos1-(*circles)[i].y)*(head.ypos1-(*circles)[i].y))
				<= (head.radius+(*circles)[i].r))
			{
//ADD		
			}
		}
	}*/

	xcenter=(torso.xpos1 - torso.xpos2)/2.0 + torso.xpos2;
	ycenter=(torso.ypos1 - torso.ypos2)/2.0 + torso.ypos2;

	computebalance();
}

void character::fall()
{
	head.yvel-=1.5;
}
//END MOVEMENT
/*********************************/
void character::at_this_moment()
{
	if (lpunch==true || rpunch==true)
			punches+=1;
	if (lkick==true || rkick==true)
			kicks+=1;
	if (_duck==true)
			ducks+=1;
	if (_jump==true || inair==true)
			jumps+=1;
}
//END PUBLIC
/*********************************/