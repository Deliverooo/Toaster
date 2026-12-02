#pragma once

#include "logging.hpp"
#include "toast_lib.hpp"

#if TST_DEBUG

#define TST_ASSERT(__expr)\
	do { if(!(__expr))\
	{\
	TST_LOG_ERROR("Assetion failed in: [{} : {}] : {} -> expr: \"{}\"\n",__FILE__, __LINE__, __func__, #__expr);\
	__debugbreak();\
	} } while(false)

#define TST_ASSERT_MSG(__expr, ...)\
	do { if(!(__expr))\
	{\
	TST_LOG_ERROR(__VA_ARGS__);\
	TST_LOG_ERROR("Assetion failed in: [{} : {}] : {} -> expr: \"{}\"\n",__FILE__, __LINE__, __func__, #__expr);\
	__debugbreak();\
	} } while(false)

#else

#define TST_ASSERT(__expr)
#define TST_ASSERT_MSG(__expr, __msg)

#endif

#define TST_PERMA_ASSERT(__expr)\
		do { if(!(__expr))\
		{\
		TST_LOG_ERROR("Assetion failed in: [{} : {}] : {} -> expr: \"{}\"\n",__FILE__, __LINE__, __func__, #__expr);\
		std::abort();\
		} } while(false)
#define TST_PERMA_ASSERT_MSG(__expr, ...)\
		do { if(!(__expr))\
		{\
		TST_LOG_ERROR(__VA_ARGS__);\
		TST_LOG_ERROR("Assetion failed in: [{} : {}] : {} -> expr: \"{}\"\n",__FILE__, __LINE__, __func__, #__expr);\
		std::abort();\
		} } while(false)
