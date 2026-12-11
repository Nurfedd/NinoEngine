#pragma once

#include "class_flags.hpp"
#include "delegate.hpp"
#include "class_definition.hpp"
#include "Core.hpp"
#include "assertion_macros.hpp"

bool NINO_CORE_API AreFloatAlmostEquals(const float a, const float b, const float tolerance = 1.e-6f);