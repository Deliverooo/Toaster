#pragma once

#include "toast_lib/enum.hpp"
#include "toast_lib/export_macros.hpp"

#ifdef TST_GPU_BUILD_DLL
#ifdef TST_GPU_DLL_EXPORT
#define TST_GPU_API TST_SHARED_EXPORT
#else
#define TST_GPU_API TST_SHARED_IMPORT
#endif // TST_GPU_DLL_EXPORT
#else
#define TST_GPU_API 
#endif // TST_GPU_BUILD_DLL

namespace toaster::gpu
{
	TST_DECLARE_FLAGS_FOR_NAMESPACE()
}
