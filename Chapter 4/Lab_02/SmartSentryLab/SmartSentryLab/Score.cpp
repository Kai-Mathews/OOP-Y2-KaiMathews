#include "Score.h"
#include <iostream>

int calculateWeightTotal(std::vector<int> const& t_weights, int& t_calls)
{
	int totalWeight;
	t_calls++;
	totalWeight = totalWeight + t_weights;

}

long long repeatedScore(std::vector<int> const& t_weights, int t_samples, int& t_calls)
{
	int result; 

	if (t_samples <= 0)
	{
		return 0;
	}
	else
	{
		for (int index = 0; index < t_samples; index++)
		{
			result = calculateWeightTotal(t_weights, t_calls);
			t_samples = result;
		}
	}
}

long long cachedScore(std::vector<int> const& t_weights, int t_samples, int& t_calls)
{
	int result;

	if (t_samples <= 0)
	{
		return 0;
	}
	else
	{
		result = calculateWeightTotal(t_weights, t_calls);

		for (int index = 0; index < t_samples; index++)
		{
			t_samples = result;
		}
	}
}