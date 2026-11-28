#pragma once
#include "export.hpp"

#if defined(NINO_THREAD_EXPORTS)
#define NINO_THREAD_API NINO_EXPORT
#else
#define NINO_THREAD_API NINO_IMPORT
#endif