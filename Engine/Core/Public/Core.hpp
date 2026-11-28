#pragma once
#include "export.hpp"

#if defined(NINO_CORE_EXPORTS)
#define NINO_CORE_API NINO_EXPORT
#else
#define NINO_CORE_API NINO_IMPORT
#endif