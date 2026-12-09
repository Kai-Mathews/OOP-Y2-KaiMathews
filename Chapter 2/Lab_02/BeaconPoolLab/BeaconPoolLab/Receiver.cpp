#include <iostream>
#include <cstdlib>
#include "Receiver.h"
#include "Beacon.h"

Receiver::Receiver(int t_x) : m_x{t_x}
{
}

int Receiver::rangeTo(Beacon const& t_beacon) const
{
	return std::abs(t_beacon.x() - m_x);
}