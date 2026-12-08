#include <iostream>
#include <fstream>
#include "Dispatch.h"

void Dispatch::printHeading()
{
	std::cout << "Mission report\n";

	std::ifstream input{ "batches.txt" };
	if (!input)
	{
		std::cout << "1";
	}
	else
	{
		int value{};

		while (input >> value)
		{
			std::cout << value << '\n';
		}
	}

	int total = 0;
	int count = 0;
	int points = 0;

	while (input >> std::ws && !input.eof())
	{
		if (!(input >> points) || points < 0 || points > 100 || count >= 20)
		{
			std::cerr << "Invalid data";
		}
		total += points;
		++count;
	}
}

