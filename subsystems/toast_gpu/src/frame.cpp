#include "toast_lib/map.hpp"
#include "toast_gpu/frame.hpp"
#include "toast_gpu/api.hpp"

#include <variant>

#include "toast_lib/concurrency.hpp"
#include "toast_lib/toast_assert.hpp"

namespace toaster::gpu
{
	// "Standard" boilerplate for visiting variants
	template<class... Ts>
	struct overloaded : Ts...
	{
		using Ts::operator()...;
	};

	template<class... Ts>
	overloaded(Ts...) -> overloaded<Ts...>;

	using HandleArray = std::variant<Vector<BufferHandle>, Vector<TextureHandle> >;

	struct DeferredDeletion
	{
		enum class EDeferredDeletionType : uint8
		{
			eTexture,
			eBuffer,
			eBufferHeapSlot,
			eTextureHeapSlot,
			eSamplerHeapSlot
		};

		HandleArray    handles;
		Vector<uint32> heapSlots;
		uint64         graphicsTimelineValue{0ull};

		HandleVariant descriptorHeap{nullptr}; // gpu::ResourceDescriptorHeapHandle or gpu::SamplerDescriptorHeapHandle

		EDeferredDeletionType type;
	};

	struct FrameContext
	{
		GPUContext *gpuCtx{nullptr};

		uint32 maxFramesInFlight{3u};
		uint32 currentFrameIndex{0u};

		SemaphoreHandle      graphicsTimelineSemaphore{nullptr};
		std::atomic_uint64_t graphicsTimelineCounter{0ull};
		Vector<uint64>       graphicsTimelineValues;

		Vector<DeferredDeletion> deferredDeletions;
		Mutex                    deferredDeletionMutex;
	};

	static auto delete_deferred_deletion(FrameContext *p_ctx, DeferredDeletion &p_dd) -> void
	{
		switch (p_dd.type)
		{
			case DeferredDeletion::EDeferredDeletionType::eBuffer:
			{
				auto &buffer_handles{std::get<Vector<BufferHandle> >(p_dd.handles)};
				buffer_destroy_n(p_ctx->gpuCtx, buffer_handles);
				break;
			}
			case DeferredDeletion::EDeferredDeletionType::eTexture:
			{
				auto &texture_handles{std::get<Vector<TextureHandle> >(p_dd.handles)};
				texture_destroy_n(p_ctx->gpuCtx, texture_handles);
				break;
			}
			case DeferredDeletion::EDeferredDeletionType::eBufferHeapSlot:
			{
				resource_descriptor_heap_free_buffer_slots(p_ctx->gpuCtx, p_dd.descriptorHeap.as<ResourceDescriptorHeap>(), p_dd.heapSlots);
				break;
			}
			case DeferredDeletion::EDeferredDeletionType::eTextureHeapSlot:
			{
				resource_descriptor_heap_free_texture_slots(p_ctx->gpuCtx, p_dd.descriptorHeap.as<ResourceDescriptorHeap>(), p_dd.heapSlots);
				break;
			}
			case DeferredDeletion::EDeferredDeletionType::eSamplerHeapSlot:
			{
				sampler_descriptor_heap_free_sampler_slots(p_ctx->gpuCtx, p_dd.descriptorHeap.as<SamplerDescriptorHeap>(), p_dd.heapSlots);
				break;
			}
		}
	}

	auto frame_ctx_create(GPUContext *p_gpu_ctx, const FrameContextDesc &p_desc) -> FrameContext *
	{
		FrameContext *ctx{new FrameContext{}};

		mutex_create(ctx->deferredDeletionMutex);

		ctx->gpuCtx            = p_gpu_ctx;
		ctx->maxFramesInFlight = p_desc.maxFramesInFlight;

		ctx->graphicsTimelineSemaphore = semaphore_create(p_gpu_ctx);
		ctx->graphicsTimelineValues.resize(ctx->maxFramesInFlight);
		for (uint32 f{0u}; f < ctx->maxFramesInFlight; ++f)
			ctx->graphicsTimelineValues[f] = 0u;

		return ctx;
	}

	auto frame_ctx_destroy(FrameContext *p_ctx) -> void
	{
		wait_idle(p_ctx->gpuCtx);

		for (auto &dd: p_ctx->deferredDeletions)
			delete_deferred_deletion(p_ctx, dd);
		p_ctx->deferredDeletions.clear();

		semaphore_destroy(p_ctx->gpuCtx, p_ctx->graphicsTimelineSemaphore);

		mutex_destroy(p_ctx->deferredDeletionMutex);

		delete p_ctx;
	}

	auto frame_ctx_get_max_frames_in_flight(FrameContext *p_ctx) -> uint32
	{
		return p_ctx->maxFramesInFlight;
	}

	auto frame_ctx_get_frame_index(FrameContext *p_ctx) -> uint32
	{
		return p_ctx->currentFrameIndex;
	}

	auto begin_frame(FrameContext *p_ctx, uint32 p_frame_index) -> void
	{
		p_frame_index            %= p_ctx->maxFramesInFlight; // Wrap it to the max frames in flight
		p_ctx->currentFrameIndex = p_frame_index;

		if (p_ctx->graphicsTimelineValues[p_frame_index] > 0ull)
			semaphore_wait_n(p_ctx->gpuCtx, p_ctx->graphicsTimelineSemaphore, p_ctx->graphicsTimelineValues[p_frame_index]);

		process_deferred_deletions(p_ctx);
	}

	auto process_deferred_deletions(FrameContext *p_ctx) -> void
	{
		const uint64 current_value{get_graphics_timeline_semaphore_current_value(p_ctx)};

		mutex_lock(p_ctx->deferredDeletionMutex);
		for (auto it{p_ctx->deferredDeletions.begin()}; it != p_ctx->deferredDeletions.end();)
		{
			if (current_value >= it->graphicsTimelineValue)
			{
				delete_deferred_deletion(p_ctx, *it);
				it = p_ctx->deferredDeletions.erase(it);
			}
			else
				++it;
		}
		mutex_unlock(p_ctx->deferredDeletionMutex);
	}

	auto submit_and_present(FrameContext *p_ctx, SwapchainHandle p_swapchain, CommandListHandle p_command_list) -> bool
	{
		const uint64 counter_value{++p_ctx->graphicsTimelineCounter};
		p_ctx->graphicsTimelineValues[p_ctx->currentFrameIndex] = counter_value;

		return swapchain_submit_and_present(p_ctx->gpuCtx, p_swapchain, p_command_list, {p_ctx->graphicsTimelineSemaphore, counter_value}, {});
	}

	auto submit_and_present(FrameContext *p_ctx, InitialiserList<const SwapchainHandle> p_swapchains, InitialiserList<const CommandListHandle> p_command_lists) -> bool
	{
		const uint64 counter_value{++p_ctx->graphicsTimelineCounter};
		p_ctx->graphicsTimelineValues[p_ctx->currentFrameIndex] = counter_value;

		return swapchain_submit_and_present(p_ctx->gpuCtx, p_swapchains, p_command_lists, {p_ctx->graphicsTimelineSemaphore, counter_value}, {});
	}

	auto submit(FrameContext *p_ctx, InitialiserList<const CommandListHandle> p_cmd_lists) -> void
	{
		const uint64 counter_value{++p_ctx->graphicsTimelineCounter};
		p_ctx->graphicsTimelineValues[p_ctx->currentFrameIndex] = counter_value;

		queue_submit(p_ctx->gpuCtx, EQueueType::eGraphics, p_cmd_lists, {}, {{p_ctx->graphicsTimelineSemaphore, counter_value}});
	}

	auto get_graphics_timeline_semaphore_current_value(FrameContext *p_ctx) -> uint64
	{
		return semaphore_get_value(p_ctx->gpuCtx, p_ctx->graphicsTimelineSemaphore);
	}

	auto defer_buffer_deletion_n(FrameContext *p_ctx, InitialiserList<const BufferHandle> p_buffers) -> void
	{
		mutex_lock(p_ctx->deferredDeletionMutex);
		p_ctx->deferredDeletions.emplace_back(DeferredDeletion{
												  .handles = Vector<BufferHandle>{p_buffers.begin(), p_buffers.end()},
												  .graphicsTimelineValue = p_ctx->graphicsTimelineCounter.load(std::memory_order_relaxed),
												  .type = DeferredDeletion::EDeferredDeletionType::eBuffer
											  });
		mutex_unlock(p_ctx->deferredDeletionMutex);
	}

	auto defer_texture_deletion_n(FrameContext *p_ctx, InitialiserList<const TextureHandle> p_textures) -> void
	{
		mutex_lock(p_ctx->deferredDeletionMutex);
		p_ctx->deferredDeletions.emplace_back(DeferredDeletion{
												  .handles = Vector<TextureHandle>{p_textures.begin(), p_textures.end()},
												  .graphicsTimelineValue = p_ctx->graphicsTimelineCounter.load(std::memory_order_relaxed),
												  .type = DeferredDeletion::EDeferredDeletionType::eTexture
											  });
		mutex_unlock(p_ctx->deferredDeletionMutex);
	}

	auto defer_buffer_heap_slot_freeing_n(FrameContext *p_ctx, ResourceDescriptorHeapHandle p_resource_heap, InitialiserList<const uint32> p_buffer_slots) -> void
	{
		#if TST_DEBUG
		for (const uint32 slot: p_buffer_slots) TST_ASSERT_MSG(slot != UINT32_MAX, "Attempted to defer deletion of invalid buffer heap slot");
		#endif

		mutex_lock(p_ctx->deferredDeletionMutex);
		p_ctx->deferredDeletions.emplace_back(DeferredDeletion{
												  .heapSlots = Vector<uint32>{p_buffer_slots.begin(), p_buffer_slots.end()},
												  .graphicsTimelineValue = p_ctx->graphicsTimelineCounter.load(std::memory_order_relaxed),
												  .descriptorHeap = p_resource_heap,
												  .type = DeferredDeletion::EDeferredDeletionType::eBufferHeapSlot
											  });
		mutex_unlock(p_ctx->deferredDeletionMutex);
	}

	auto defer_texture_heap_slot_freeing_n(FrameContext *p_ctx, ResourceDescriptorHeapHandle p_resource_heap, InitialiserList<const uint32> p_texture_slots) -> void
	{
		#if TST_DEBUG
		for (const uint32 slot: p_texture_slots) TST_ASSERT_MSG(slot != UINT32_MAX, "Attempted to defer deletion of invalid texture heap slot");
		#endif

		mutex_lock(p_ctx->deferredDeletionMutex);
		p_ctx->deferredDeletions.emplace_back(DeferredDeletion{
												  .heapSlots = Vector<uint32>{p_texture_slots.begin(), p_texture_slots.end()},
												  .graphicsTimelineValue = p_ctx->graphicsTimelineCounter.load(std::memory_order_relaxed),
												  .descriptorHeap = p_resource_heap,
												  .type = DeferredDeletion::EDeferredDeletionType::eTextureHeapSlot
											  });
		mutex_unlock(p_ctx->deferredDeletionMutex);
	}

	auto defer_sampler_Heap_slot_freeing_n(FrameContext *p_ctx, SamplerDescriptorHeapHandle p_sampler_heap, InitialiserList<const uint32> p_sampler_slots) -> void
	{
		#if TST_DEBUG
		for (const uint32 slot: p_sampler_slots) TST_ASSERT_MSG(slot != UINT32_MAX, "Attempted to defer deletion of invalid sampler heap slot");
		#endif

		mutex_lock(p_ctx->deferredDeletionMutex);
		p_ctx->deferredDeletions.emplace_back(DeferredDeletion{
												  .heapSlots = Vector<uint32>{p_sampler_slots.begin(), p_sampler_slots.end()},
												  .graphicsTimelineValue = p_ctx->graphicsTimelineCounter.load(std::memory_order_relaxed),
												  .descriptorHeap = p_sampler_heap,
												  .type = DeferredDeletion::EDeferredDeletionType::eSamplerHeapSlot
											  });
		mutex_unlock(p_ctx->deferredDeletionMutex);
	}
}
