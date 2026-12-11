#include "abilities.h"
#include <iostream>

GameAbility::GameAbility(int t_power) : m_power{t_power}
{
}

GameAbility::~GameAbility()
{
	std::cout << "-GameAbility" << '\n';
}

int GameAbility::power() const
{
	return m_power;
}

//void GameAbility::activate() const
//{
//	std::cout << "Generic Ability \n";
//}

ShieldAbility::ShieldAbility(int t_power) : GameAbility{t_power}
{
	m_shieldPower = t_power;
}

void ShieldAbility::activate() const
{
	std::cout << "Shield power: " << m_shieldPower;
}

HealAbility::HealAbility(int t_power) : GameAbility(t_power)
{
	m_healPower = t_power;
}

HealAbility::~HealAbility()
{
	std::cout << "-HealAbility" << '\n';
}

void HealAbility::activate() const
{
	std::cout << "Healing points: " << m_healPower << '\n';
}