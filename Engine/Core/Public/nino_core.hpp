#pragma once

#include "class_flags.hpp"
#include "delegate.hpp"
#include "class_definition.hpp"


bool AreFloatAlmostEquals(const float a, const float b, const float tolerance = 1.e-6f)
{
	return std::abs(a - b) < tolerance;
}