#include <iostream>
#include "abilities.h"
#include "Runner.h"

int main()
{
	std::cout << "\nGame Ability lab\n";
	std::cout << '\n';

	{
		ShieldAbility shield{ 20 };
		HealAbility heal{ 15 };
		GameAbility const& view{ shield };

		std::cout << "Direct: ";
		shield.activate();
		std::cout << '\n';
		std::cout << "Base view: ";
		view.activate();
		std::cout << '\n';
		std::cout << "Second type: ";
		heal.activate();
		std::cout << '\n';


		std::cout << "\nAbility runnner\n";
		GameAbility const* abilities[]{ &shield, nullptr, &heal };
		int activated{ activateReady(abilities, 3) };
		std::cout << '\n';

		std::cout << "Activated: " << activated << '\n';
		std::cout << '\n';
		std::cout << "Powers: ";
		shield.power();
		heal.power();
	}

	std::cout << "\nOwned action\n";
	GameAbility* pOwned{ new HealAbility{7} };
	pOwned->activate();
	delete pOwned;
	pOwned = nullptr;

	return 0;
}