#include "Bot.h"
#include "Score.h"
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

std::unique_ptr<Bot> makeBot(int t_id)
{
	return std::make_unique<Bot>(t_id);
}

int main()
{
	std::cout << std::boolalpha;
	std::cout << "Sentry ownership lab\n" << '\n';

	{
		std::cout << "\nExclusive Ownership\n";
		auto first = makeBot(7);
		Bot* borrowed = first.get(); // Observation, not ownership.
		auto second = std::move(first);
		if (first == nullptr)
		{
			std::cout << "First empty: true" << '\n';
		}
		else
		{
			std::cout << "First empty: false" << '\n';
		}

		if (second.get() == borrowed)
		{
			std::cout << "Same bot: true" << '\n';
		}
		else
		{
			std::cout << "Same bot: false" << '\n';
		}

		std::vector<std::unique_ptr<Bot>> squad;
		squad.push_back(std::move(second));
		std::cout << "Squad bot: " << squad[0].get()->id() << '\n';
		squad.clear(); // Last owner releases Bot 7.
		borrowed = nullptr; // No later use of the old address.`
	}

	{
		std::cout << "\nShared Ownership\n";
		auto world = std::make_shared<Bot>(20);
		std::shared_ptr<Bot> hud{ world };
		std::cout << "Owners after HUD: " << world.use_count() << '\n';
		world.reset();
		std::cout << "Owners after reset: " << hud.use_count() << '\n';
		std::cout << "HUD bot: " << hud.get()->id() << '\n';
		hud.reset(); // The last strong owner ends Bot 20.
	}

	{
		std::cout << "\nWeak Partner\n";

		auto first = std::make_shared<Bot>(31);
		auto second = std::make_shared<Bot>(32);
		first->setPartner(second);
		second->setPartner(first);
		std::cout << " Partner before reset: " << first.get()->partnerId() << '\n';
		second.reset();
		std::cout << " Partner after reset: " << first.get()->partnerId() << '\n';
		first.reset();
	}

	{
		std::cout << "\nCache Check\n";
		

	}


	return 0;
}