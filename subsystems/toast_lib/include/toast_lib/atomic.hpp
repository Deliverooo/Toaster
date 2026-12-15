#pragma once

#include <atomic>

namespace toaster
{
	template<typename Type>
	using ScopedAtomic = std::atomic_ref<Type>;

	#define TST_ALIGN_ATOMIC(__type) alignas(std::atomic_ref<__type>::required_alignment) __type
}