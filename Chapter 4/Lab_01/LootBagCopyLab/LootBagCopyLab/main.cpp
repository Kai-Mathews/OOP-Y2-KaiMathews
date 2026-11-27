#include "LootBag.h"
#include <iostream>

int main()
{

	LootBag bag{ 3 };
	std::cout << "Count: " << bag.slotCount() << std::endl;
	std::cout << "First: " << bag.slotValue(0) << std::endl;
	std::cout << "Last: " << bag.slotValue(2) << std::endl;
	bag.setSlot(1, 45);
	std::cout << "Middle: " << bag.slotValue(1) << std::endl;
	

	return 0;
}