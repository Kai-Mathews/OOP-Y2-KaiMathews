#include "LootBag.h"
#include <iostream>
#include <algorithm>

LootBag::LootBag(int t_slotCount)
{
	if (t_slotCount < 0 || t_slotCount > 5) //if less than 0 or greater than 5
	{
		m_slotCount = 0;
		m_slots[m_slotCount];
		std::cout << "Invalid amount, size = 0";
	}
	else
	{
		m_slotCount = t_slotCount;
		m_slots = new int[m_slotCount]; //makes m_slots an array with m_slotCount as the variables
		for (int i = 0; i < m_slotCount; i++)
		{
			m_slots[i] = (i+1) * 10; //loop for array, adds 10 each time based on index number
		}
	}
}

LootBag::~LootBag()
{
	delete[] m_slots;
}

LootBag& LootBag::operator=(LootBag const& t_other)
{

	
}

int LootBag::slotCount() const
{
	return m_slotCount;
}

int LootBag::slotValue(int t_index) const
{
	return m_slots[t_index];
}

bool LootBag::setSlot(int t_index, int t_value)
{
	if (t_index < 0 || t_index > 5)
	{
		return false;
	}
	else
	{
		m_slots[t_index] = t_value;
		return true;
	}
}

int const* LootBag::data() const
{
	return m_slots;
}