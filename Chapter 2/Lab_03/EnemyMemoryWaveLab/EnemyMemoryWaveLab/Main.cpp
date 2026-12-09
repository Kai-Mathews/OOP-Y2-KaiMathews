#include <iostream>
#include "Enemy.h"
#include "EnemyWave.h"

int main() 
{
	std::cout << "Enemy wave memory lab\n" << std::endl;
	
	Enemy* pEnemy{ new Enemy()};
	std::cout << "starting health is: " << pEnemy->health() << '\n';

	pEnemy->takeDamage(30);
	std::cout << "Health after hit is: " << pEnemy->health() << '\n';

	delete pEnemy;
	pEnemy = nullptr;

	int enemyCount{ 3 };
	Enemy* pEnemies{ new Enemy[enemyCount] };

	pEnemies[0].takeDamage(25);
	pEnemies[1].takeDamage(100);
	pEnemies[2].takeDamage(60);

	int living = 0;
	int combinedHealth = 0;

	for (int index = 0; index < enemyCount; index++)
	{
		if (pEnemies[index].health() > 0)
		{
			living++;
			combinedHealth = combinedHealth + pEnemies[index].health();
		}
		std::cout << "Enemy " << index << " health: " << pEnemies[index].health() << '\n';
	}
	
	std::cout << "total living enemies: " << living << '\n';
	std::cout << "total health: " << combinedHealth << '\n';
	
	delete[] pEnemies;
	pEnemies = nullptr;

	EnemyWave wave{ 3 };
	wave.damageEnemy(0, 25);
	wave.damageEnemy(1, 100);
	wave.damageEnemy(2, 60);

	std::cout << "\nOwned Wave\n";
	std::cout << "Enemies: " << wave.count() << '\n';
	std::cout << "Enemy 0 health: " << wave.healthAt(0) << '\n';
	std::cout << "Enemy 1 health: " << wave.healthAt(1) << '\n';
	std::cout << "Enemy 2 health: " << wave.healthAt(2) << '\n';
	std::cout << "Alive enemies: " << wave.aliveCount() << '\n';
	std::cout << "Total health: " << wave.totalHealth() << '\n';
	
	
	EnemyWave invalid{ 8 };
	std::cout << "\nInvalid Wave\n";

	std::cout << "Enemies: " << invalid.count() << '\n';
	std::cout << "Total health: " << invalid.totalHealth() << '\n';

	return 0;
}

