#pragma once

#ifdef _MSC_VER

#define TST_SHARED_EXPORT __declspec(dllexport)
#define TST_SHARED_IMPORT __declspec(dllimport)

#elif defined(__GNUC__) || defined(__clang__)

#define TST_SHARED_EXPORT __attribute__((visibility("default")))
#define TST_SHARED_IMPORT __attribute__((visibility("default")))

#else

#error "Unknown compiler"

#endif
