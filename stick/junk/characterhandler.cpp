#include "characterhandler.h"

void characterhandler::punch(char direction)
{
	if (!lpunch && !block)
	{
		
	}
	else if (!rpunch && !block)
	{

	}
}

void characterhandler::kick(char direction)
{

}

void characterhandler::move(char direction)
{

}

void characterhandler::duck()
{

}

void characterhandler::jump()
{

}

void characterhandler::block()
{
	if (block)
	{
		person.follows(&llarm,person.head.xpos2+1.0,person.head.xpos2,'f');
		person.follows(&rlarm,person.head.xpos2+1.0,person.head.xpos2,'f');
	}
}

void characterhandler::feelforce(character* othercharacter)
{

}

void characterhandler::feelforce()
{

}

void characterhandler::fall()
{

}