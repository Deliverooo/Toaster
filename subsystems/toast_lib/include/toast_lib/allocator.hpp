#pragma once

#include "toast_assert.hpp"
#include "toast_lib.hpp"
#include "util_defines.hpp"

#ifdef TOASTER_USE_RPMALLOC
#include <rpmalloc/rpmalloc.h>

#define TST_MALLOC(__size) rpmalloc(__size)
#define TST_ALIGNED_MALLOC(__alignment, __size) rpaligned_alloc(__alignment, __size)
#define TST_REALLOC(__ptr, __size) rprealloc(__ptr, __size)
#define TST_ALIGNED_REALLOC(__ptr, __alignment, __size) rpaligned_realloc(__ptr, __alignment, __size, 0ull, 0u)
#define TST_FREE(__ptr) rpfree(__ptr)
#define TST_ALIGNED_FREE(__ptr) rpfree(__ptr)

#else

#define TST_MALLOC(__size) malloc(__size)

#ifdef TST_PLATFORM_WINDOWS

#define TST_ALIGNED_MALLOC(__alignment, __size) _aligned_malloc(__size, __alignment)
#define TST_ALIGNED_REALLOC(__ptr, __alignment, __size) _aligned_realloc(__ptr, __size, __alignment)
#define TST_ALIGNED_FREE(__ptr) _aligned_free(__ptr)

#else

#define TST_ALIGNED_MALLOC(__alignment, __size) aligned_alloc(__alignment, __size)

// Apparently, there is no standard "aligned_realloc" for POSIX systems
inline auto TST_ALIGNED_REALLOC(void *p_ptr, uint64 p_alignment, uint64 p_size) -> void*
{
	if (p_size == 0ull)
	{
		free(p_ptr);
		return nullptr;
	}

	void* new_ptr{aligned_alloc(p_alignment, TST_ALIGN(p_size, p_alignment))};
	if (new_ptr && p_ptr)
	{
		memcpy(new_ptr, p_ptr, p_size);
		free(p_ptr);
	}

	return new_ptr;
}

#define TST_ALIGNED_FREE(__ptr) free(__ptr)

#endif

#define TST_REALLOC(__ptr, __size) realloc(__ptr, __size)
#define TST_FREE(__ptr) free(__ptr)

#endif

namespace toaster
{
	using CString = const char *;

	struct TST_LIB_API Allocator
	{
		#ifdef TOASTER_USE_RPMALLOC
		rpmalloc_interface_t mallocInterface;
		#endif
	};

	inline auto TST_LIB_API allocator_create(Allocator &p_out_allocator) -> void
	{
		#ifdef TOASTER_USE_RPMALLOC
		rpmalloc_initialize(&p_out_allocator.mallocInterface);
		#endif
	}

	inline auto TST_LIB_API allocator_destroy([[maybe_unused]] Allocator &p_allocator) -> void
	{
		#ifdef TOASTER_USE_RPMALLOC
		rpmalloc_finalize();
		#endif
	}

	template<typename Type>
	struct TST_LIB_API STLAllocator
	{
		using value_type = Type;

		STLAllocator() noexcept = default;

		template<typename TOther>
		STLAllocator(const STLAllocator<TOther> &) noexcept
		{
		}

		[[nodiscard]] auto allocate(size_t p_n) -> Type *
		{
			if (p_n == 0ull)
				return nullptr;

			void *ptr{TST_MALLOC(p_n * sizeof(Type))};
			if (!ptr)
				return nullptr;

			return static_cast<Type *>(ptr);
		}

		auto deallocate(Type *p_ptr, size_t) noexcept -> void { TST_FREE(p_ptr); }
	};

	template<typename Type, typename TOther>
	auto operator==(const STLAllocator<Type> &, const STLAllocator<TOther> &) noexcept -> bool { return true; }

	template<typename Type, typename TOther>
	auto operator!=(const STLAllocator<Type> &, const STLAllocator<TOther> &) noexcept -> bool { return false; }
}
