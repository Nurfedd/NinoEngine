#pragma once
#include "export.hpp"

#if defined(NINO_RHI_EXPORTS)
#define NINO_RHI_API NINO_EXPORT
#else
#define NINO_RHI_API NINO_IMPORT
#endif