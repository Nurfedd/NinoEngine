#include "nino_core.hpp"

bool AreFloatAlmostEquals(const float a, const float b, const float tolerance)
{
	return std::abs(a - b) < tolerance;
}