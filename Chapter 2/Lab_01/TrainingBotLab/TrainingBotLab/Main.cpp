#include "TrainingBot.h"
#include <iostream>


int main()
{
	std::cout << std::boolalpha;
	std::cout << "Training bot lab\n";

	//FirstBot
	std::cout << "\nFirst bot\n";
	TrainingBot bot{};

	std::cout << "Starting 1st health: " << bot.health() << '\n';
	bot.takeDamage(25);
	std::cout << "1st bot health: " << bot.health() << '\n';
	std::cout << "1st alive status: " << bot.isAlive() << '\n';

	//SecondBot
	std::cout << "\nSecond bot\n";
	TrainingBot secondBot{ 40 };

	std::cout << "Starting 2nd health: " << secondBot.health() << '\n';
	secondBot.takeDamage(10);
	std::cout << "2nd bot health: " << secondBot.health() << '\n';
	std::cout << "2nd alive status: " << secondBot.isAlive() << '\n' << '\n';

	secondBot.takeDamage(50);
	std::cout << "2nd bot health after heavy hit: " << secondBot.health() << '\n';
	std::cout << "2nd alive status: " << secondBot.isAlive() << '\n' << '\n';

	return 0;
}