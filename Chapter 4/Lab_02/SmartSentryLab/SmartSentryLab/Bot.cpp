#include "Bot.h"
#include <iostream>
#include <memory>
#include <utility>
#include <vector>


// constructor
Bot::Bot(int t_id) : m_id{t_id}
{
	std::cout << "+ Bot " << m_id << '\n';
}

// deconstuctor
Bot::~Bot()
{
	std::cout << "- Bot " << m_id << '\n';
}

int Bot::id() const
{
	return m_id;
}

void Bot::setPartner(std::weak_ptr<Bot> t_partner)
{
	m_partner = t_partner;
}

int Bot::partnerId() const
{
	auto alive = m_partner.lock();

	if (alive > 0)
	{
		return m_partner.lock().get()->id();
	}
	else
	{
		return -1;
	}
}