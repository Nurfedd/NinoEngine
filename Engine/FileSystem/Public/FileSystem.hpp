#pragma once
#include "export.hpp"

#if defined(NINO_FILESYSTEM_EXPORTS)
#define NINO_FILESYSTEM_API NINO_EXPORT
#else
#define NINO_FILESYSTEM_API NINO_IMPORT
#endif