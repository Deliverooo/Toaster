#pragma once

#include "toast_gpu.hpp"
#include "toast_lib/handle.hpp"

namespace toaster::gpu
{
	using DeviceAddress = uintptr;
	constexpr DeviceAddress nullGpuPtr{0u};

	struct TST_GPU_API GPUContext;

	TST_DECLARE_HANDLE(CommandAllocator, TST_GPU_API);
	TST_DECLARE_HANDLE(CommandList, TST_GPU_API);
	TST_DECLARE_HANDLE(ResourceDescriptorHeap, TST_GPU_API);
	TST_DECLARE_HANDLE(SamplerDescriptorHeap, TST_GPU_API);
	TST_DECLARE_HANDLE(Semaphore, TST_GPU_API);
	TST_DECLARE_HANDLE(Buffer, TST_GPU_API);
	TST_DECLARE_HANDLE(Texture, TST_GPU_API);
	TST_DECLARE_HANDLE(Surface, TST_GPU_API);
	TST_DECLARE_HANDLE(Swapchain, TST_GPU_API);
	TST_DECLARE_HANDLE(Shader, TST_GPU_API);

	struct TST_GPU_API AllocationContext;
	TST_DECLARE_HANDLE(VirtualBlock, TST_GPU_API);
	TST_DECLARE_HANDLE(VirtualAllocation, TST_GPU_API);

	struct TST_GPU_API UploadContext;
	TST_DECLARE_HANDLE(StateTracker, TST_GPU_API);

	struct TST_GPU_API FrameContext;
}
