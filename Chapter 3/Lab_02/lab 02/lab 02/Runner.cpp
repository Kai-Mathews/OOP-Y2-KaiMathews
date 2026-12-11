#include "Runner.h"
#include "abilities.h"
#include <iostream>

int activateReady(GameAbility const* const* t_abilities, int t_count)
{
	int activs = 0;
	if (t_count < 0 || t_count > 4)
	{
		return -1;
	}
	else if (t_count == 0)
	{
		return 0;
	}
	else if (t_abilities == nullptr)
	{
		return -1;
	}

	for (int index = 0; index < t_count; index++)
	{
		if (t_abilities[index] != nullptr)
		{
			t_abilities[index]->activate();
			activs++;
		}
	}
	return activs;
}