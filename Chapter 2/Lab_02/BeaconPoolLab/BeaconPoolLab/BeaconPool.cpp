#include "BeaconPool.h"
#include <iostream>

int BeaconPool::s_successfulRequests{ 0 };

int BeaconPool::request(int t_strength)
{
	if (t_strength < 1 || t_strength > 100)
	{
		return -1;
	}
	else
	{
		for (int i = 0; i < CAPACITY; i++)
		{
			if (!m_beacons[i].active() == true)
			{
				m_beacons[i].activate(t_strength);
				s_successfulRequests = s_successfulRequests + 1;
				return i;
			}
		}
	}
	return -1;
}

bool BeaconPool::release(int t_index)
{
	if (t_index < 0 || t_index >= CAPACITY)
	{
		return false;
	}
	Beacon& beacon{m_beacons[t_index]};
	if (!beacon.active())
	{
		return false;
	}
	beacon.reset();

	return true;
}

int BeaconPool::activeCount() const
{
	int count = 0;

	for (int index = 0; index < CAPACITY; index++)
	{
		if (m_beacons[index].active() == true)
		{
			count++;
		}
	}
	return count;
}

int BeaconPool::strengthAt(int t_index) const
{
	if (t_index < 0 || t_index >= CAPACITY)
	{
		return -1;
	}
	else
	{
		return m_beacons[t_index].strength();
	}
}

int BeaconPool::successfulRequests()
{
	return s_successfulRequests;
}