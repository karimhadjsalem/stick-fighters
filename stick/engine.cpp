#include "engine.h"


void engine::initializeitems(character* maincharacter,vector<pointline>* lines,vector<pointcircle>* circles)
{
	
	maincritter=maincharacter;
	worldline=lines;
	worldcircle=circles;
	terrain_analyzer();
	(*maincritter).setbodysize();
	(*maincritter).intializecharacter();

	exit=false;
}

void engine::initializeai(vector<character>* aicharacters)
{
	othercritters=aicharacters;

	for (int i=0;i<othercritters->size();i++)
	{	(*othercritters)[i].setbodysize();
		(*othercritters)[i].intializecharacter();
	}
	exit=false;
}

void engine::initializemulti(character* secondplayer)
{
	othercritters->push_back(*secondplayer);

	(*secondplayer).intializecharacter();

	exit=false;
}

void engine::setobjective(double xpos,double ypos)
{
	finalxpos=xpos;
	finalypos=ypos;

	exit=false;
}

void engine::setview(double _lxview,double _uxview,double _lyview,double _uyview)
{
	lxview=_lxview;
	uxview=_uxview;
	lyview=_lyview;
	uyview=_uyview;
}

void engine::updateitems(double dt,int move)
{
	maincritter->setdt(dt);

	//check if dead first
	if (!(*maincritter).isalive())
	{
		maincritter->fall();
/*		maincritter->feelforce(worldline,worldcircle,
			(*maincritter).xcenter-7.0,(*maincritter).xcenter+7.0,
			(*maincritter).ycenter-5.0,(*maincritter).ycenter+5.0);*/

		maincritter->feelforce(worldline,worldcircle,
			lxview,uxview,lyview,uyview);

		for (int i=0;i<othercritters->size();i++)
		{
			if ((*othercritters)[i].xcenter>=lxview && (*othercritters)[i].xcenter<=uxview
				&& (*othercritters)[i].ycenter>=lyview && (*othercritters)[i].ycenter<=uyview)
			{
				(*othercritters)[i].setdt(dt);
				
/*				(*othercritters)[i].feelforce(worldline,worldcircle,
					(*othercritters)[i].xcenter-7.0,(*othercritters)[i].xcenter+7.0,
					(*othercritters)[i].ycenter-5.0,(*othercritters)[i].ycenter+5.0);*/
				(*othercritters)[i].feelforce(worldline,worldcircle,
					lxview,uxview,lyview,uyview);
			}
		}
		exit=true;

	return;
	}

	//1 - punch
	//2 - kick
	//4 - jump
	//8 - duck
	//16 - block
	//32 - left
	//64 - right
	bool actions[7];

	for (int i=0;i<7;i++)
		actions[i]=false;

	if (move/64==1) //right
	{
		actions[6]=true;
		move-=64;
	}
	if (move/32==1) //left
	{
		actions[5]=true;
		move-=32;
	}
	if (move/16==1) //block
	{
		actions[4]=true;
		move-=16;
	}
	if (move/8==1) //duck
	{
		actions[3]=true;
		move-=8;
	}
	if (move/4==1) //jump
	{
		actions[2]=true;
		move-=4;
	}
	if (move/2==1) //kick
	{
		actions[1]=true;
		move-=2;
	}
	if (move==1) //punch
		actions[0]=true;

	//kick
		//right precedence
	if (actions[6] && actions[5] && actions[1])
		maincritter->kick('n');
	else if (actions[6] && actions[1])
		maincritter->kick('r');
	else if (actions[5] && actions[1])
		maincritter->kick('l');
	else if (actions[1])
		maincritter->kick('n');

	//punch
		//right precedence
	if (actions[6] && actions[5] && actions[0])
		maincritter->punch('r');
	else if (actions[5] && actions[0])
		maincritter->punch('l');
	else if (actions[0])
		maincritter->punch('r');

	//block
	if (actions[4])
		maincritter->block();

	//duck
		//can't move
	if (actions[3])
		maincritter->duck();

	//jump
	if (actions[2])
		maincritter->jump();

	//move (only if not ducking,punching,kicking,blocking)
	if (actions[6] && !actions[5])
		maincritter->move('r');
	else if (!actions[6] && actions[5])
		maincritter->move('l');

/*	maincritter->feelforce(worldline,worldcircle,
		(*maincritter).xcenter-7.0,(*maincritter).xcenter+7.0,
		(*maincritter).ycenter-5.0,(*maincritter).ycenter+5.0);*/
	maincritter->feelforce(worldline,worldcircle,
			lxview,uxview,lyview,uyview);

	int tmp_level;;


//TODO: use this area to deal with other players
//TODO: deal with difference between single and mutli-player
	for (i=0;i<othercritters->size();i++)
	{
		
		char dir='l';
		double p_distance=0.0;
		int rand_move;
		
		if ((*othercritters)[i].xcenter>=lxview && (*othercritters)[i].xcenter<=uxview
				&& (*othercritters)[i].ycenter>=lyview && (*othercritters)[i].ycenter<=uyview)
		{		

			//THIS MUST COME OUT ONCE A USER CAN CHOOSE A DIFFICULTY
			(*othercritters)[i].setailevel(1);
     		/*-----------------------------------------------------*/
			tmp_level=(*othercritters)[i].getailevel();
			(*othercritters)[i].at_this_moment();	
			//(*othercritters)[i].setdt(dt/5);
			
	
			switch(tmp_level)
			{
				case 0://easy, no defense, all offense, just punches kicks jumps 
					
					(*othercritters)[i].setdt(dt/5);	//used to be dt/5
						p_distance=abs(maincritter->xcenter - (*othercritters)[i].xcenter);
		
					if ((*maincritter).xcenter>(*othercritters)[i].xcenter&&
						p_distance>=(*othercritters)[i].torso.length+.75)
					{
						(*othercritters)[i].move('r');
						//(*othercritters)[i].direction='r';//TODO: implement
					}else if (p_distance>=(*othercritters)[i].torso.length+.75) {
						(*othercritters)[i].move('l');
						//(*othercritters)[i].direction='l';//TODO: implement
					}else if ((*maincritter).xcenter>(*othercritters)[i].xcenter){
						rand_move= rand() % (3)  + 1;
						if (rand_move==1)
						{
							(*othercritters)[i].kick('r');
						}
						else if (rand_move==2){
							(*othercritters)[i].punch('r');
						}else {
							(*othercritters)[i].jump();
						}
						
						
						
					}else {
						rand_move= rand() % (3)  + 1;
						if (rand_move==1)
						{
							(*othercritters)[i].kick('l');
						}
						else if (rand_move==2){
							(*othercritters)[i].punch('l');
						}else {
							(*othercritters)[i].jump();
						}
						
						
					}
					break;
		
				case 1://easy
					//easy difficulty setting with timer
		
				//	if (is_onscreen(cpu)==true) {
						
							
						if ((*maincritter).xcenter > (*othercritters)[i].xcenter)
						{
							p_distance=(*maincritter).xcenter - (*othercritters)[i].xcenter;
							dir='r';
						}
						else p_distance=(*othercritters)[i].xcenter - (*maincritter).xcenter;
						
						//if the distance between the 2 players exceeds the
						//sum of the lower arm and upper arm of the AI
						if(p_distance>((*othercritters)[i].llarm.length+(*othercritters)[i].ruarm.length)+.75)
						{
							(*othercritters)[i].new_time=true;
							//move toward the player
							if ((*maincritter).xcenter > (*othercritters)[i].xcenter)
							{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].move('r'); 
							}
							else{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].move('l');
							}
						}
						else{

							if ((*othercritters)[i].new_time==true)
							{
								(*othercritters)[i].new_time=false;
								(*othercritters)[i].prox_time.restart();
							}
							//analyze player movement
							if ((*othercritters)[i].prox_time.elapsed()>2.5)
							{
								if ((*maincritter).lpunch==true || (*maincritter).rpunch==true)
								{//block 
									rand_move= rand() % (2)  + 1;
									if (rand_move==1)
									{
										(*othercritters)[i].setdt(dt/5);
										(*othercritters)[i].block();
									}
									else {
										(*othercritters)[i].setdt(dt/5);
										(*othercritters)[i].duck();
									}
								}
								if ((*maincritter).lkick==true || (*maincritter).rkick==true)
								{//block 
										(*othercritters)[i].setdt(dt/5);
										(*othercritters)[i].block();
								}
								if ((*maincritter)._duck==true)
								{//kick
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].kick(dir); 
								}
							//	if ((*maincritter)._jump==true || (*maincritter).inair==true)
							//	{//block a punch
							//		(*othercritters)[i].setdt(dt/5);
							//		(*othercritters)[i].block();
							//	}
											
								//when no defense is necessary, its time for some offense
								rand_move= rand() % (3)  + 1;
								if (rand_move==1)
								{	//punch
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].punch(dir); 
								}
								else if (rand_move==2)
								{	//kick
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].kick(dir); 
								}
								//else jump
								else if ((*othercritters)[i].inair==false)
								{	
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].jump();
								}
								(*othercritters)[i].new_time=false;
							}
						}

						//default is just to move towards player
					/*	if ((*maincritter).xcenter > (*othercritters)[i].xcenter)
						{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].move('r'); 
						}
						else{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].move('l');
						}*/
					//}
					break;
				case 2://medium, easy without a timer
					

					if ((*maincritter).xcenter > (*othercritters)[i].xcenter)
						{
							p_distance=(*maincritter).xcenter - (*othercritters)[i].xcenter;
							dir='r';
						}
						else p_distance=(*othercritters)[i].xcenter - (*maincritter).xcenter;
						
						//if the distance between the 2 players exceeds the
						//sum of the lower arm and upper arm of the AI
						if(p_distance>((*othercritters)[i].llarm.length+(*othercritters)[i].ruarm.length)+.75)
						{
							
							//move toward the player
							if ((*maincritter).xcenter > (*othercritters)[i].xcenter)
							{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].move('r'); 
							}
							else{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].move('l');
							}
						}
						else{

						
							//analyze player movement
							//if ((*othercritters)[i].prox_time.elapsed()>2.5)
							//{
								if ((*maincritter).lpunch==true || (*maincritter).rpunch==true)
								{//block 
									rand_move= rand() % (2)  + 1;
									if (rand_move==1)
									{
										(*othercritters)[i].setdt(dt/5);
										(*othercritters)[i].block();
									}
									else {
										(*othercritters)[i].setdt(dt/5);
										(*othercritters)[i].duck();
									}
								}
								if ((*maincritter).lkick==true || (*maincritter).rkick==true)
								{//block 
										(*othercritters)[i].setdt(dt/5);
										(*othercritters)[i].block();
								}
								if ((*maincritter)._duck==true)
								{//kick
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].kick(dir); 
								}
							//	if ((*maincritter)._jump==true || (*maincritter).inair==true)
							//	{//block a punch
							//		(*othercritters)[i].setdt(dt/5);
							//		(*othercritters)[i].block();
							//	}
											
								//when no defense is necessary, its time for some offense
								rand_move= rand() % (3)  + 1;
								if (rand_move==1)
								{	//punch
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].punch(dir); 
								}
								else if (rand_move==2)
								{	//kick
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].kick(dir); 
								}
								//else jump
								else if ((*othercritters)[i].inair==false)
								{	
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].jump();
								}
								
							//}
						}
					break;
				case 3://difficult
					/*
					use:
						terrain analyzer
						probabilities of movement	
					*/
					

					if ((*maincritter).xcenter > (*othercritters)[i].xcenter)
					{
						p_distance=(*maincritter).xcenter - (*othercritters)[i].xcenter;
						dir='r';
					}
					else p_distance=(*othercritters)[i].xcenter - (*maincritter).xcenter;

					//if there is an imminent danger
					//higher probability of a punch
					if (((*maincritter).punches > (*maincritter).kicks) && (p_distance < (*maincritter).ruarm.length + (*maincritter).rlarm.length))
					{
						(*othercritters)[i].setdt(dt/5);
						(*othercritters)[i].block();
						(*othercritters)[i].setdt(dt/5);
						(*othercritters)[i].punch(dir);
					}
					//higher probability of a kick
					else if (((*maincritter).kicks > (*maincritter).punches) && (p_distance < (*maincritter).rlleg.length + (*maincritter).ruleg.length))
					{
						(*othercritters)[i].setdt(dt/5);
						(*othercritters)[i].jump();
						(*othercritters)[i].setdt(dt/5);
						(*othercritters)[i].kick(dir);
					}
					//if maincritter behind a vertical line of some kind, move away from them
					else if(dir=='r')
					{
						for (int count=0;count<verts.size();count++)
							if ((*maincritter).xcenter>(*worldline)[count].x1)
							{
								(*othercritters)[i].setdt(dt/5);
								(*othercritters)[i].move('l');
							}
					
					}
					else if(dir=='l')
					{
						for (int count=0;count<verts.size();count++)
							if ((*maincritter).xcenter<(*worldline)[count].x1)
							{
								(*othercritters)[i].setdt(dt/5);
								(*othercritters)[i].move('r');
							}
					
					}
					else{
						
							//if the distance between the 2 maincritters exceeds the
						//sum of the lower arm and upper arm of the AI
						if(p_distance>((*othercritters)[i].llarm.length+(*othercritters)[i].ruarm.length))
						{
							
							//move toward the maincritter
							if ((*maincritter).xcenter > (*othercritters)[i].xcenter)
							{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].move('r'); 
							}
							else{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].move('l');
							}
						}
						else{

						
							//analyze maincritter movement
							if ((*maincritter).lpunch==true || (*maincritter).rpunch==true)
							{//block 
								rand_move= rand() % (2)  + 1;
								if (rand_move==1)
								{
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].block();
								}
								else {
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].duck();
								}
							}
							if ((*maincritter).lkick==true || (*maincritter).rkick==true)
							{//block 
									(*othercritters)[i].setdt(dt/5);
									(*othercritters)[i].block();
							}
							if ((*maincritter)._duck==true)
							{//kick
								(*othercritters)[i].setdt(dt/5);
								(*othercritters)[i].kick(dir); 
							}
							if ((*maincritter)._jump==true || (*maincritter).inair==true)
							{//block a punch
								(*othercritters)[i].setdt(dt/5);
								(*othercritters)[i].block();
							}				
							//when no defense is necessary, its time for some offense
							rand_move= rand() % (3)  + 1;
							if (rand_move==1)
							{	//punch
								(*othercritters)[i].setdt(dt/5);
								(*othercritters)[i].punch(dir); 
							}
							else if (rand_move==2)
							{	//kick
								(*othercritters)[i].setdt(dt/5);
								(*othercritters)[i].kick(dir); 
							}
							//else jump
							else 
							{	
								(*othercritters)[i].setdt(dt/5);
								(*othercritters)[i].jump();
							}

						}
					}
					break;
				case 4://proximity walker, walks back and forth, if close enough will move quicker
					
					
					if ((*maincritter).xcenter > (*othercritters)[i].xcenter)
					{
						p_distance=(*maincritter).xcenter - (*othercritters)[i].xcenter;
						
					}
					else p_distance=(*othercritters)[i].xcenter - (*maincritter).xcenter;
					
					if ((p_distance<((*othercritters)[i].torso.length*2))&&((*maincritter).xcenter>(*othercritters)[i].xcenter))
					{	
						(*othercritters)[i].x_prox=false;
						(*othercritters)[i].setdt(dt/5);
						(*othercritters)[i].move('r');
					
					}else if (p_distance<(*othercritters)[i].torso.length){
						(*othercritters)[i].x_prox=false;
						(*othercritters)[i].setdt(dt/5);
						(*othercritters)[i].move('l');
						
					}else 
					{
						if ((*othercritters)[i].x_prox==false)
						{
							(*othercritters)[i].x_prox=true;
							(*othercritters)[i].x_prox_pos=(*othercritters)[i].xcenter;
						
						}
						if (((*othercritters)[i].xcenter>=(*othercritters)[i].x_prox_pos+2.0) && (*othercritters)[i].direction=='r'){
							(*othercritters)[i].setdt(dt/5);
					
							(*othercritters)[i].move('l');
						}else if (((*othercritters)[i].xcenter<=(*othercritters)[i].x_prox_pos-2.0) && (*othercritters)[i].direction=='l'){
							(*othercritters)[i].setdt(dt/5);
						
							(*othercritters)[i].move('r');
						}
					
					 }
					break;
				
				default:
					break;

			}
		
		
			
		
			/****************************************************/

			p_distance=abs(maincritter->xcenter - (*othercritters)[i].xcenter);
			if (p_distance<5.0)
			{
				(*maincritter).feelforce((&(*othercritters)[i]));
				(*othercritters)[i].feelforce(maincritter);
			}


	/*		(*othercritters)[i].feelforce(worldline,worldcircle,
				(*othercritters)[i].xcenter-7.0,(*othercritters)[i].xcenter+7.0,
				(*othercritters)[i].ycenter-5.0,(*othercritters)[i].ycenter+5.0);*/
			(*othercritters)[i].feelforce(worldline,worldcircle,
				lxview,uxview,lyview,uyview);
		}
	}
}


void engine::terrain_analyzer()
{
	/*
	the loop:
		*will store the 5 indexes of worldline vector with the 5 highest y values
		*will store any vertical lines
		*still have to do something with circles, but right now is not a concern
	*/
	
	int counter;
	int hi_cnt=0;
	int x;
	for (counter=0;counter<(*worldline).size();counter++)
	{

		if ((*worldline)[counter].x1==(*worldline)[counter].x2)
			verts.push_back(counter);

		for (x=0;x<y_hi.size();x++)
		{
			if (hi_cnt==5)
			{
                if (((*worldline)[counter].y1 > y_hi[x] )|| ((*worldline)[counter].y2 > y_hi[x]))
				{
					int tmp;
					tmp=y_hi[x];
					y_hi[x]=counter;
					counter=tmp;
				}
			}
			else 
			{
				if (y_hi[x]==0)
				{
					hi_cnt++;				
					y_hi.push_back(counter);		
				}			
			}
		}		
	}
}