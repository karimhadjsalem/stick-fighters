#include "ai.h"

//ai::ai(vector<pointline> worldlines,	vector<pointcircle> worldcircles)
ai::ai()
{	
	new_time=true;
//	worldline=worldlines;
//	worldcircle=worldcircles;
//	terrain_analyzer(worldline, worldcircle);
}

void ai::at_this_moment(character* player)
{
	//TODO get actual screen size
	//store_favored_locs(double screen_size)
	
	if (player->lpunch==true || player->rpunch==true)
			punches+=1;
	if (player->lkick==true || player->rkick==true)
			kicks+=1;
	if (player->_duck==true)
			ducks+=1;
	if (player->_jump==true || player->inair==true)
			jumps+=1;
	
	if (xlocs.size()>50)
		xlocs.clear();
	//will only record the xposition if the dif between the previous x and 
	//the new x is greater than the player's torso length, will keep the vector size down
	if (abs(player->xcenter-last_x)>player->torso.length)
	{
		last_x=player->xcenter;		
		xlocs.push_back(player->xcenter);
	}
}

void ai::chuck_norris(character cpu, character *player, double dt)
{
	if (is_onscreen(cpu)==true) {

		int rand_move;
		double p_distance=0.0;
		char dir='l';

		if (player->xcenter > cpu.xcenter)
		{
			dir='r';
			p_distance=player->xcenter - cpu.xcenter;
		}
		else p_distance=cpu.xcenter - player->xcenter;

		if(p_distance>(cpu.llleg.length+cpu.luleg.length))
		{
			//move toward the player
			if (player->xcenter > cpu.xcenter)
			{
					cpu.setdt(dt);
					cpu.move('r'); 
			}
			else{
					cpu.setdt(dt);
					cpu.move('l');
			}
		}
		else{
			// 2/3 chance of just kicking, 1/3 chance for the roundhouse
			rand_move= rand() % (3)  + 1;
			if (rand_move==1 || rand_move==2)
			{
					cpu.setdt(dt);
					cpu.kick(dir); 
			}
			else { //ROUNDHOUSE BABY!!!!
				if (dir=='r') 
				{
					cpu.setdt(dt);
					cpu.kick('l');
					cpu.setdt(dt);
					cpu.kick('r');

				}
				else{
					cpu.setdt(dt);
					cpu.kick('r');
					cpu.setdt(dt);
					cpu.kick('l');
				}
			}
		
		}
	}
}



void ai::easy_AI(character cpu, character* player, double dt)
{	
	//easy difficulty setting with timer
	
	if (is_onscreen(cpu)==true) {
		at_this_moment(player);
			
		double p_distance=0.0;
		int rand_move;
		char dir='l';

		if (player->xcenter > cpu.xcenter)
		{
			p_distance=player->xcenter - cpu.xcenter;
			dir='r';
		}
		else p_distance=cpu.xcenter - player->xcenter;
		
		//if the distance between the 2 players exceeds the
		//sum of the lower arm and upper arm of the AI
		if(p_distance>(cpu.llarm.length+cpu.ruarm.length))
		{
			new_time=true;
			//move toward the player
			if (player->xcenter > cpu.xcenter)
			{
					cpu.setdt(dt);
					cpu.move('r'); 
			}
			else{
					cpu.setdt(dt);
					cpu.move('l');
			}
		}
		else{

			if (new_time==true)
			{
				new_time=false;
				prox_time.restart();
			}
			//analyze player movement
			if (prox_time.elapsed()>2.0)
			{
				if (player->lpunch==true || player->rpunch==true)
				{//block 
					rand_move= rand() % (2)  + 1;
					if (rand_move==1)
					{
						cpu.setdt(dt);
						cpu.block();
					}
					else {
						cpu.setdt(dt);
						cpu.duck();
					}
				}
				if (player->lkick==true || player->rkick==true)
				{//block 
						cpu.setdt(dt);
						cpu.block();
				}
				if (player->_duck==true)
				{//kick
					cpu.setdt(dt);
					cpu.kick(dir); 
				}
				if (player->_jump==true || player->inair==true)
				{//block a punch
					cpu.setdt(dt);
					cpu.block();
				}
							
				//when no defense is necessary, its time for some offense
				rand_move= rand() % (3)  + 1;
				if (rand_move==1)
				{	//punch
					cpu.setdt(dt);
					cpu.punch(dir); 
				}
				else if (rand_move==2)
				{	//kick
					cpu.setdt(dt);
					cpu.kick(dir); 
				}
				//else jump
				else 
				{	
					cpu.setdt(dt);
					cpu.jump();
				}
				new_time=false;
			}
		}

		//default is just to move towards player
		if (player->xcenter > cpu.xcenter)
		{
					cpu.setdt(dt);
					cpu.move('r'); 
		}
		else{
					cpu.setdt(dt);
					cpu.move('l');
		}
	}
}

void ai::medium_AI(character cpu, character* player, double dt)
{

	if (is_onscreen(cpu)==true) {
		at_this_moment(player);
			
		double p_distance=0.0;
		int rand_move;
		char dir='l';

		if (player->xcenter > cpu.xcenter)
		{
			p_distance=player->xcenter - cpu.xcenter;
			dir='r';
		}
		else p_distance=cpu.xcenter - player->xcenter;
		
		//if the distance between the 2 players exceeds the
		//sum of the lower arm and upper arm of the AI
		if(p_distance>(cpu.llarm.length+cpu.ruarm.length))
		{
			
			//move toward the player
			if (player->xcenter > cpu.xcenter)
			{
					cpu.setdt(dt);
					cpu.move('r'); 
			}
			else{
					cpu.setdt(dt);
					cpu.move('l');
			}
		}
		else{

		
			//analyze player movement
			if (player->lpunch==true || player->rpunch==true)
			{//block 
				rand_move= rand() % (2)  + 1;
				if (rand_move==1)
				{
					cpu.setdt(dt);
					cpu.block();
				}
				else {
					cpu.setdt(dt);
					cpu.duck();
				}
			}
			if (player->lkick==true || player->rkick==true)
			{//block 
					cpu.setdt(dt);
					cpu.block();
			}
			if (player->_duck==true)
			{//kick
				cpu.setdt(dt);
				cpu.kick(dir); 
			}
			if (player->_jump==true || player->inair==true)
			{//block a punch
				cpu.setdt(dt);
				cpu.block();
			}				
			//when no defense is necessary, its time for some offense
			rand_move= rand() % (3)  + 1;
			if (rand_move==1)
			{	//punch
				cpu.setdt(dt);
				cpu.punch(dir); 
			}
			else if (rand_move==2)
			{	//kick
				cpu.setdt(dt);
				cpu.kick(dir); 
			}
			//else jump
			else 
			{	
				cpu.setdt(dt);
				cpu.jump();
			}
				
			
		}

		//default is just to move towards player
		if (player->xcenter > cpu.xcenter)
		{
					cpu.setdt(dt);
					cpu.move('r'); 
		}
		else{
					cpu.setdt(dt);
					cpu.move('l');
		}
	}

}

void ai::difficult_AI(character cpu, character* player, double dt)
{
	if (is_onscreen(cpu)==true) {
		at_this_moment(player);
		/*
		use:
			terrain analyzer
			probabilities of movement	
		*/
		double p_distance=0.0;
		char dir='l';
		int rand_move;

		if (player->xcenter > cpu.xcenter)
		{
			p_distance=player->xcenter - cpu.xcenter;
			dir='r';
		}
		else p_distance=cpu.xcenter - player->xcenter;

		//if there is an imminent danger
		//higher probability of a punch
		if ((punches > kicks) && (p_distance < player->ruarm.length + player->rlarm.length))
		{
			cpu.setdt(dt);
			cpu.block();
			cpu.setdt(dt);
			cpu.punch(dir);
		}
		//higher probability of a kick
		else if ((kicks > punches) && (p_distance < player->rlleg.length + player->ruleg.length))
		{
			cpu.setdt(dt);
			cpu.jump();
			cpu.setdt(dt);
			cpu.kick(dir);
		}
		//if player behind a vertical line of some kind, move away from them
		else if(dir=='r')
		{
			for (int count=0;count<verts.size();count++)
				if (player->xcenter>worldline[count].x1)
				{
					cpu.setdt(dt);
					cpu.move('l');
				}
		
		}
		else if(dir=='l')
		{
			for (int count=0;count<verts.size();count++)
				if (player->xcenter<worldline[count].x1)
				{
					cpu.setdt(dt);
					cpu.move('r');
				}
		
		}
		else{
			
				//if the distance between the 2 players exceeds the
			//sum of the lower arm and upper arm of the AI
			if(p_distance>(cpu.llarm.length+cpu.ruarm.length))
			{
				
				//move toward the player
				if (player->xcenter > cpu.xcenter)
				{
						cpu.setdt(dt);
						cpu.move('r'); 
				}
				else{
						cpu.setdt(dt);
						cpu.move('l');
				}
			}
			else{

			
				//analyze player movement
				if (player->lpunch==true || player->rpunch==true)
				{//block 
					rand_move= rand() % (2)  + 1;
					if (rand_move==1)
					{
						cpu.setdt(dt);
						cpu.block();
					}
					else {
						cpu.setdt(dt);
						cpu.duck();
					}
				}
				if (player->lkick==true || player->rkick==true)
				{//block 
						cpu.setdt(dt);
						cpu.block();
				}
				if (player->_duck==true)
				{//kick
					cpu.setdt(dt);
					cpu.kick(dir); 
				}
				if (player->_jump==true || player->inair==true)
				{//block a punch
					cpu.setdt(dt);
					cpu.block();
				}				
				//when no defense is necessary, its time for some offense
				rand_move= rand() % (3)  + 1;
				if (rand_move==1)
				{	//punch
					cpu.setdt(dt);
					cpu.punch(dir); 
				}
				else if (rand_move==2)
				{	//kick
					cpu.setdt(dt);
					cpu.kick(dir); 
				}
				//else jump
				else 
				{	
					cpu.setdt(dt);
					cpu.jump();
				}

			}
		//check to see if the player is behind or on top of a defensive position
		//if they are, just move within a few units but dont approach
		
		//preferred_loc.xpos1;
		//preferred_loc.xpos2;


		//check to see if any of the advantageous positions cross-reference with the favored locations
		// of the player, if they do, move there

		//if all else fails, move to a good defensive position or advantageous position in between the cpu
		//and the player
		//or if within a certain range do the easy AI


		}
	}
}

void ai::terrain_analyzer(vector<pointline> worldline,vector<pointcircle> worldcircle)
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
	for (counter=0;counter<worldline.size();counter++)
	{

		if (worldline[counter].x1==worldline[counter].x2)
			verts.push_back(counter);

		for (x=0;x<y_hi.size();x++)
		{
			if (hi_cnt==5)
			{
                if ((worldline[counter].y1 > y_hi[x] )|| (worldline[counter].y2 > y_hi[x]))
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

void ai::store_favored_locs(double screen_size)
{
	
	//break up the screen into y ranges of 2x length each
	//go through each entry, look x units ahead and x units back
	//if any other vector entry has a value within that range then store that range
	//the more entries within a certain range y will score higher in terms of player
	//favoring it
	double y=screen_size/20;
	int score=0;
	int hi=0;
	int index=0;
	int iter,iter2;
	
	for ( iter=0;iter<xlocs.size();iter++)
	{
		score=0;
		for (iter2=0;iter2<xlocs.size();iter2++)
			if (abs(xlocs[iter]-xlocs[iter2]) <=y)
				score+=1;
		if (score>hi)
		{	
			index=iter;
			hi=score;
		}
	}
	Range x;
	
	x.xpos1=xlocs[index]-y;
	x.xpos2=xlocs[index]+y;
	preferred_loc= x;
}

