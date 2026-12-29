#pragma once

#define TST_ALIGN(__val, __alignment)  ((__val + (__alignment - 1ull)) & ~(__alignment - 1ull))
#define TST_ALIGN_PTR(__ptr, __alignment) (typeof(__ptr))( (void*) (((uintptr)__ptr + (__alignment - 1ull)) & ~(__alignment - 1ull)))

#define TST_UNUSED [[maybe_unused]]

#if defined(_MSC_VER)

#define TST_CDECL __cdecl
#define TST_STDCALL __stdcall
#define TST_VECTORCALL __vectorcall

#elif defined(__GNUC__)

#define TST_CDECL __attribute__((cdecl))
#define TST_STDCALL [[gnu::stdcall]]
#define TST_VECTORCALL

#elif defined (__clang__)

#define TST_CDECL [[clang::cdecl]]
#define TST_STDCALL [[clang::stdcall]]
#define TST_VECTORCALL [[clang::vectorcall]]

#else

#error "Unknown compiler!"

#endif

#if defined(_MSC_VER)

#define TST_FORCE_INLINE __forceinline

#elif defined(__GNUC__) || defined(__clang__)

#define TST_FORCE_INLINE inline __attribute__((always_inline))

#else

#define TST_FORCE_INLINE inline

#endif
