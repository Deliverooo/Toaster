#pragma once

#include <threads.h>
#include <atomic>

#include "system_types.h"
#include "util_defines.hpp"

namespace toaster
{
	// TODO: Implement from scratch using OS-specific objects so I don't have to rely on threads.h

	#pragma region mutex

	using Mutex = mtx_t;

	TST_FORCE_INLINE auto mutex_create(Mutex &p_out_mutex) -> void
	{
		mtx_init(&p_out_mutex, mtx_plain);
	}

	TST_FORCE_INLINE auto mutex_destroy(Mutex &p_mutex) -> void
	{
		mtx_destroy(&p_mutex);
	}

	TST_FORCE_INLINE auto mutex_lock(Mutex &p_mutex) -> void
	{
		mtx_lock(&p_mutex);
	}

	TST_FORCE_INLINE auto mutex_unlock(Mutex &p_mutex) -> void
	{
		mtx_unlock(&p_mutex);
	}

	#pragma endregion

	#pragma region thread

	using Thread = thrd_t;

	// Just like the main function, this returns an int status code.
	using ThreadStartFn = int32(TST_CDECL*)(void *);

	TST_FORCE_INLINE auto thread_create(Thread &p_out_thread, ThreadStartFn p_start_fn, void *p_start_fn_arg) -> void
	{
		thrd_create(&p_out_thread, p_start_fn, p_start_fn_arg);
	}

	TST_FORCE_INLINE auto thread_join(Thread &p_thread) -> void
	{
		int32 result;
		thrd_join(p_thread, &result);
	}

	#pragma endregion

	#pragma region condition variable

	using ConditionVariable = cnd_t;

	TST_FORCE_INLINE auto condition_variable_create(ConditionVariable &p_out_cnd) -> void
	{
		cnd_init(&p_out_cnd);
	}

	TST_FORCE_INLINE auto condition_variable_destroy(ConditionVariable &p_cnd) -> void
	{
		cnd_destroy(&p_cnd);
	}

	TST_FORCE_INLINE auto condition_variable_notify_one(ConditionVariable &p_cnd) -> void
	{
		cnd_signal(&p_cnd);
	}

	TST_FORCE_INLINE auto condition_variable_notify_all(ConditionVariable &p_cnd) -> void
	{
		cnd_broadcast(&p_cnd);
	}

	TST_FORCE_INLINE auto condition_variable_wait(ConditionVariable &p_cnd, Mutex &p_mutex) -> void
	{
		cnd_wait(&p_cnd, &p_mutex);
	}

	#pragma endregion
}
