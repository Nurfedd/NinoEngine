#pragma once

#if defined(_WIN32)
#define NINO_EXPORT __declspec(dllexport)
#define NINO_IMPORT __declspec(dllimport)
#else
#define NINO_EXPORT __attribute__((visibility("default")))
#define NINO_IMPORT __attribute__((visibility("default")))
#endif
