#pragma once

#include "input.hpp"
#include "toast_gpu/fwd.hpp"
#include "toast_lib/bit.h"
#include "toast_lib/dependencies.hpp"
#include "toast_lib/string.hpp"
#include "toast_lib/util_defines.hpp"

struct GLFWwindow;

namespace toaster::knl
{
	struct Event;
	using EventCallbackFn = void(*)(Event &, void *);

	struct TST_KERNEL_API WindowDesc
	{
		math::UInt2 size;
		CString     title;
		uint32      maxFramerate{UINT32_MAX}; // Uncapped
		bool        startMaximized;
	};

	enum class EWindowStateFlagBits : uint8 { eResized = TST_BIT(0u), eMinimised = TST_BIT(1u), eMaximised = TST_BIT(2u) };

	TST_SPECIALISE_FLAGS(EWindowStateFlagBits, EWindowStateFlags);

	// The exact data that is passed as a user data pointer to the wnd proc
	struct TST_KERNEL_API _WindowCallbackData
	{
		InputContext inputCtx;

		EventCallbackFn eventCb;
		void *          eventCbUserData;

		math::UInt2 size;

		EWindowStateFlags stateFlags;
	};

	struct TST_KERNEL_API Window
	{
		TST_DEPENDS(gpu::GPUContext*, gpuCtx);

		GLFWwindow *window;

		_WindowCallbackData cbData;

		gpu::SurfaceHandle   surface;
		gpu::SwapchainHandle swapchain;

		gpu::TextureHandle currentTexture;
	};

	// These just initialise and shutdown GLFW...
	auto TST_KERNEL_API window_init_api() -> void;
	auto TST_KERNEL_API window_shutdown_api() -> void;

	auto TST_KERNEL_API window_create(Window &p_out_window, gpu::GPUContext *p_gpu_ctx, const WindowDesc &p_desc) -> void;
	auto TST_KERNEL_API window_destroy(Window &p_window) -> void;

	// Returns true if the window should close
	auto TST_KERNEL_API window_process_messages(Window &p_window) -> bool;
	// returns false if the window has resized and now the current frame needs to be skipped
	auto TST_KERNEL_API window_check_for_resize(Window &p_window) -> bool;

	// Returns false if the application should skip rendering the current frame
	auto TST_KERNEL_API window_begin_frame(Window &p_window) -> bool;
	auto TST_KERNEL_API window_submit_and_present(Window &p_window, gpu::FrameContext *p_frame_ctx, gpu::CommandListHandle p_cmd) -> void;

	auto TST_KERNEL_API window_set_event_callback(Window &p_window, EventCallbackFn p_callback) -> void;
	auto TST_KERNEL_API window_set_event_callback_user_data(Window &p_window, void *p_user_data) -> void;

	auto TST_KERNEL_API TST_FORCE_INLINE window_is_resized(const Window &p_window) -> bool { return !!(p_window.cbData.stateFlags & EWindowStateFlagBits::eResized); }
	auto TST_KERNEL_API TST_FORCE_INLINE window_is_maximised(const Window &p_window) -> bool { return !!(p_window.cbData.stateFlags & EWindowStateFlagBits::eMaximised); }
	auto TST_KERNEL_API TST_FORCE_INLINE window_is_minimised(const Window &p_window) -> bool { return !!(p_window.cbData.stateFlags & EWindowStateFlagBits::eMinimised); }
	auto TST_KERNEL_API                  window_is_fullscreen(const Window &p_window) -> bool; // Queries GLFW for the monitor

	auto TST_KERNEL_API window_maximise(Window &p_window) -> void;
	auto TST_KERNEL_API window_minimise(Window &p_window) -> void;
	auto TST_KERNEL_API window_restore(Window &p_window) -> void;
	auto TST_KERNEL_API window_set_fullscreen(Window &p_window) -> void;
	auto TST_KERNEL_API window_set_windowed(Window &p_window) -> void;

	auto TST_KERNEL_API window_set_max_framerate(Window &p_window, uint32 p_max_framerate) -> void;

	auto TST_KERNEL_API TST_FORCE_INLINE window_is_invalid_size(const Window &p_window) -> bool { return p_window.cbData.size.x == 0u || p_window.cbData.size.y == 0u; }
	auto TST_KERNEL_API TST_FORCE_INLINE window_get_size(const Window &p_window) -> math::UInt2 { return p_window.cbData.size; }
	auto TST_KERNEL_API                  window_get_rendering_area_size(const Window &p_window) -> math::UInt2;

	auto TST_KERNEL_API TST_FORCE_INLINE window_get_aspect_ratio(const Window &p_window) -> float32
	{
		return static_cast<float32>(p_window.cbData.size.x) / static_cast<float32>(p_window.cbData.size.y);
	}

	auto TST_KERNEL_API window_get_native_handle(const Window &p_window) -> void *; // HWND or wl_surface*
}
