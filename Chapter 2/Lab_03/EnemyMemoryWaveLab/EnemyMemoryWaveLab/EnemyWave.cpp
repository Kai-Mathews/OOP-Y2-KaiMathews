#include "EnemyWave.h"
#include "Enemy.h"


EnemyWave::EnemyWave(int t_count)
{
	if (t_count < 0 || t_count > 5)
	{
		m_count = 0;
		m_enemies = nullptr;
	}
	else
	{
		m_count = t_count;
		m_enemies = new Enemy[m_count];
	}
}
EnemyWave::~EnemyWave()
{
	delete[] m_enemies;
}

int EnemyWave::count() const
{
	int count = 0;
	for (int index = 0; index < m_count; index++)
	{
		count++;
	}
	return count;
}

bool EnemyWave::damageEnemy(int t_index, int t_amount)
{
	if (t_index < 0 || t_index > m_count)
	{
		return false;
	}
	else
	{
		m_enemies[t_index].takeDamage(t_amount);
		return true;
	}
}

int EnemyWave::healthAt(int t_index) const
{
	if (t_index < 0 || t_index > m_count)
	{
		return -1;
	}
	else
	{
		m_enemies[t_index].health();
	}
}

int EnemyWave::aliveCount() const
{
	int living = 0;

	for (int index = 0; index < m_count; index++)
	{
		if (m_enemies[index].isAlive() == true)
		{
			living++;
		}
	}
	return living;
}

int EnemyWave::totalHealth() const
{
	int healthTotal = 0;

	for (int index = 0; index < m_count; index++)
	{
		healthTotal = healthTotal + m_enemies[index].health();
	}

	return healthTotal;
}
