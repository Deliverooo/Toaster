#include "toast_kernel/window.hpp"
#include "toast_kernel/events/input_event.hpp"
#include "toast_kernel/events/window_event.hpp"

#include "toast_gpu/api.hpp"
#include "toast_gpu/frame.hpp"

#include <filesystem>

#include <GLFW/glfw3.h>

#ifdef TST_PLATFORM_WINDOWS

#include <dwmapi.h>
#define GLFW_EXPOSE_NATIVE_WIN32

#elif defined(TST_PLATFORM_LINUX)

#define GLFW_EXPOSE_NATIVE_WAYLAND

#else

#error "Unsupported platform"

#endif

#include <GLFW/glfw3native.h>

#include "toast_lib/toast_assert.hpp"

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

namespace toaster::knl
{
	auto window_init_api() -> void
	{
		glfwInit();
	}

	auto window_shutdown_api() -> void
	{
		glfwTerminate();
	}

	auto window_create(Window &p_out_window, gpu::GPUContext *p_gpu_ctx, const WindowDesc &p_desc) -> void
	{
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

		p_out_window.gpuCtx = p_gpu_ctx;

		p_out_window.cbData.size = p_desc.size;

		p_out_window.window = glfwCreateWindow(static_cast<int32>(p_desc.size.x), static_cast<int32>(p_desc.size.y), p_desc.title, nullptr, nullptr);
		TST_PERMA_ASSERT(p_out_window.window);

		input_ctx_create(p_out_window.cbData.inputCtx, p_out_window.window);

		glfwSetWindowUserPointer(p_out_window.window, &p_out_window.cbData);

		// Stack-based pointers are safe because functions using the event are only invoked in the callback itself
		#define TST_DISPATCH_EVENT(__event_type_struct, ...)\
				__event_type_struct event_type{__VA_ARGS__};\
				Event event{&event_type, __event_type_struct::c_eventType, false};\
				if(data->eventCb)\
				data->eventCb(event, data->eventCbUserData)

		#define TST_GET_CALLBACK_DATA() auto data{static_cast<_WindowCallbackData *>(glfwGetWindowUserPointer(p_window))}

		glfwSetFramebufferSizeCallback(p_out_window.window, +[](GLFWwindow *p_window, int32 p_width, int32 p_height) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();
			data->stateFlags |= EWindowStateFlagBits::eResized;
			data->size       = {static_cast<uint32>(p_width), static_cast<uint32>(p_height)};
		});

		glfwSetKeyCallback(p_out_window.window,
						   +[](GLFWwindow *p_window, int32 p_key, [[maybe_unused]] int32 p_scancode, int32 p_action, [[maybe_unused]] int32 p_mods) noexcept -> void
						   {
							   TST_GET_CALLBACK_DATA();

							   if (p_key == GLFW_KEY_UNKNOWN)
								   return;

							   EKeyCode keycode{static_cast<EKeyCode>(p_key)};

							   if (p_action == GLFW_PRESS)
							   {
								   data->inputCtx.currentKeyStates.set(static_cast<uint64>(keycode));
								   TST_DISPATCH_EVENT(KeyPressEvent, keycode);
							   }
							   else if (p_action == GLFW_RELEASE)
							   {
								   data->inputCtx.currentKeyStates.clear(static_cast<uint64>(keycode));
								   TST_DISPATCH_EVENT(KeyReleaseEvent, keycode);
							   }
						   });

		glfwSetMouseButtonCallback(p_out_window.window, +[](GLFWwindow *p_window, int32 p_button, int32 p_action, [[maybe_unused]] int32 p_mods) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();
			EMouseButton button{static_cast<EMouseButton>(p_button)};

			if (p_action == GLFW_PRESS)
			{
				data->inputCtx.currentMouseStates.set(static_cast<uint64>(button));
				TST_DISPATCH_EVENT(MouseButtonPressEvent, button);
			}
			else if (p_action == GLFW_RELEASE)
			{
				data->inputCtx.currentMouseStates.clear(static_cast<uint64>(button));
				TST_DISPATCH_EVENT(MouseButtonReleaseEvent, button);
			}
		});

		glfwSetCursorPosCallback(p_out_window.window, +[](GLFWwindow *p_window, float64 p_xpos, float64 p_ypos) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();

			const math::Float2 new_pos{static_cast<float32>(p_xpos), static_cast<float32>(p_ypos)};

			if (data->inputCtx.firstMouse)
			{
				data->inputCtx.mousePos     = new_pos;
				data->inputCtx.firstMouse = false;
			}

			data->inputCtx.mouseDelta += data->inputCtx.mousePos - new_pos;
			data->inputCtx.mousePos = new_pos;
		});

		glfwSetScrollCallback(p_out_window.window, +[](GLFWwindow *p_window, float64 p_x_offset, float64 p_y_offset) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();

			data->inputCtx.scroll += { static_cast<float32>(p_x_offset), static_cast<float32>(p_y_offset)};

			TST_DISPATCH_EVENT(MouseScrollEvent, data->inputCtx.scroll);
		});

		glfwSetCursorEnterCallback(p_out_window.window, +[](GLFWwindow *p_window, int32 p_entered) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();

			if (p_entered == GLFW_TRUE)
				data->inputCtx.firstMouse = true;
		});

		glfwSetWindowFocusCallback(p_out_window.window, +[](GLFWwindow *p_window, int32 p_focused) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();

			if (!p_focused) // Clear input states if the window has lost focus
			{
				input_clear_states(data->inputCtx);
				data->inputCtx.firstMouse = true;
			}
		});

		glfwSetDropCallback(p_out_window.window, +[](GLFWwindow *p_window, int32 p_path_count, CString p_paths[]) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();

			// Avoid vector copy overhead by constructing directly into the event's path container
			WindowFileDropEvent event_type{};

			event_type.filepaths.resize(p_path_count);
			for (uint32 i{0u}; i < static_cast<uint32>(p_path_count); ++i)
				event_type.filepaths[i] = p_paths[i];

			Event event{&event_type, WindowFileDropEvent::c_eventType, false};
			if (data->eventCb)
				data->eventCb(event, data->eventCbUserData);
		});

		glfwSetWindowMaximizeCallback(p_out_window.window, +[](GLFWwindow *p_window, int32 p_maximised) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();
			data->stateFlags = (p_maximised) ? (data->stateFlags | EWindowStateFlagBits::eMaximised) : (data->stateFlags & ~EWindowStateFlagBits::eMaximised);
			data->stateFlags &= ~EWindowStateFlagBits::eMinimised;

			TST_DISPATCH_EVENT(WindowMaximizeEvent, static_cast<bool>(p_maximised));
		});

		glfwSetWindowIconifyCallback(p_out_window.window, +[](GLFWwindow *p_window, int32 p_iconified) noexcept -> void
		{
			TST_GET_CALLBACK_DATA();
			data->stateFlags = (p_iconified) ? (data->stateFlags | EWindowStateFlagBits::eMinimised) : (data->stateFlags & ~EWindowStateFlagBits::eMinimised);
			data->stateFlags &= ~EWindowStateFlagBits::eMaximised;

			TST_DISPATCH_EVENT(WindowMinimizeEvent, static_cast<bool>(p_iconified));
		});

		#undef TST_GET_CALLBACK_DATA
		#undef TST_DISPATCH_EVENT

		#ifdef TST_PLATFORM_WINDOWS

		HWND native_handle{glfwGetWin32Window(p_out_window.window)};

		// Dark titlebar looks good.
		bool32 use_dark_mode{true};
		DwmSetWindowAttribute(native_handle, DWMWA_USE_IMMERSIVE_DARK_MODE, &use_dark_mode, sizeof(bool32));

		// Sharp corners may be more aerodynamic on lower-end GPUs.
		uint32 corner_preference{DWMWCP_DONOTROUND};
		DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner_preference, sizeof(uint32));

		#elif defined(TST_PLATFORM_LINUX)

		struct wl_surface* native_handle{glfwGetWaylandWindow(p_out_window.window)};

		#else

		#error "Unknown platform"

		#endif

		p_out_window.surface   = gpu::surface_create(p_out_window.gpuCtx, native_handle);

		p_out_window.swapchain = gpu::swapchain_create(p_out_window.gpuCtx, gpu::SwapchainDesc{
														   .surface = p_out_window.surface,
														   .initialExtent = p_out_window.cbData.size,
														   .targetMinImageCount = 3u,
														   .maxFramerate = gpu::c_uncappedFramerate,
														   .lowLatencyEnable = true,
														   .targetPresentMode = gpu::EPresentMode::eMailbox
													   });

		if (p_desc.startMaximized)
			window_maximise(p_out_window);

		glfwShowWindow(p_out_window.window);
	}

	auto window_destroy(Window &p_window) -> void
	{
		gpu::swapchain_destroy(p_window.gpuCtx, p_window.swapchain);
		gpu::surface_destroy(p_window.gpuCtx, p_window.surface);

		input_ctx_destroy(p_window.cbData.inputCtx);
		glfwDestroyWindow(p_window.window);

		p_window.window         = nullptr;
		p_window.swapchain      = nullptr;
		p_window.surface        = nullptr;
		p_window.currentTexture = nullptr;
	}

	auto window_process_messages(Window &p_window) -> bool
	{
		// Set the current key states to the previous ones
		input_update(p_window.cbData.inputCtx);

		glfwPollEvents();
		return !glfwWindowShouldClose(p_window.window);
	}

	auto window_check_for_resize(Window &p_window) -> bool
	{
		if (!window_is_resized(p_window))
			return true;

		if (window_is_invalid_size(p_window))
			return false;

		const math::UInt2 current_size{p_window.cbData.size};

		if (!gpu::swapchain_resize(p_window.gpuCtx, p_window.swapchain, current_size))
		{
			WindowResizeEvent event_type{current_size};
			Event             event{&event_type, EEventType::eWindowResize, false};
			if (p_window.cbData.eventCb)
				p_window.cbData.eventCb(event, p_window.cbData.eventCbUserData);
			return false;
		}

		// Instead of dispatching the window resize from the GLFW callback, it is safer to do it here. As to not interfere with any Vulkan code.
		WindowResizeEvent event_type{current_size};
		Event             event{&event_type, EEventType::eWindowResize, false};
		if (p_window.cbData.eventCb)
			p_window.cbData.eventCb(event, p_window.cbData.eventCbUserData);

		p_window.cbData.stateFlags &= ~EWindowStateFlagBits::eResized;
		return true;
	}

	auto window_begin_frame(Window &p_window) -> bool
	{
		p_window.currentTexture = gpu::swapchain_acquire_next_image(p_window.gpuCtx, p_window.swapchain);

		if (!p_window.currentTexture)
		{
			if (window_is_invalid_size(p_window))
				return false;

			const math::UInt2 current_size{p_window.cbData.size};

			gpu::swapchain_resize(p_window.gpuCtx, p_window.swapchain, current_size);

			WindowResizeEvent event_type{current_size};
			Event             event{&event_type, EEventType::eWindowResize, false};
			if (p_window.cbData.eventCb)
				p_window.cbData.eventCb(event, p_window.cbData.eventCbUserData);

			return false;
		}

		return true;
	}

	auto window_submit_and_present(Window &p_window, gpu::FrameContext *p_frame_ctx, gpu::CommandListHandle p_cmd) -> void
	{
		const bool success{gpu::submit_and_present(p_frame_ctx, p_window.swapchain, p_cmd)};
		if (!success || p_window.cbData.stateFlags & EWindowStateFlagBits::eResized)
		{
			if (window_is_invalid_size(p_window))
				return;

			const math::UInt2 current_size{p_window.cbData.size};

			gpu::swapchain_resize(p_window.gpuCtx, p_window.swapchain, current_size);

			WindowResizeEvent event_type{current_size};
			Event             event{&event_type, EEventType::eWindowResize, false};
			if (p_window.cbData.eventCb)
				p_window.cbData.eventCb(event, p_window.cbData.eventCbUserData);

			p_window.cbData.stateFlags &= ~EWindowStateFlagBits::eResized;
		}
	}

	auto window_set_event_callback(Window &p_window, EventCallbackFn p_callback) -> void
	{
		p_window.cbData.eventCb = p_callback;
	}

	auto window_set_event_callback_user_data(Window &p_window, void *p_user_data) -> void
	{
		p_window.cbData.eventCbUserData = p_user_data;
	}

	auto window_is_fullscreen(const Window &p_window) -> bool
	{
		return glfwGetWindowMonitor(p_window.window);
	}

	auto window_maximise(Window &p_window) -> void
	{
		glfwMaximizeWindow(p_window.window);
	}

	auto window_minimise(Window &p_window) -> void
	{
		glfwIconifyWindow(p_window.window);
	}

	auto window_restore(Window &p_window) -> void
	{
		glfwRestoreWindow(p_window.window);
	}

	auto window_set_fullscreen(Window &p_window) -> void
	{
		GLFWmonitor *      monitor{glfwGetPrimaryMonitor()};
		const GLFWvidmode *mode{glfwGetVideoMode(monitor)};
		glfwSetWindowMonitor(p_window.window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
	}

	auto window_set_windowed(Window &p_window) -> void
	{
		if (window_is_fullscreen(p_window))
			glfwSetWindowMonitor(p_window.window, nullptr, 0, 0, static_cast<int32>(p_window.cbData.size.x), static_cast<int32>(p_window.cbData.size.y), 0);
	}

	auto window_set_max_framerate(Window &p_window, uint32 p_max_framerate) -> void
	{
		gpu::swapchain_set_max_framerate(p_window.gpuCtx, p_window.swapchain, p_max_framerate);
	}

	auto window_get_rendering_area_size(const Window &p_window) -> math::UInt2
	{
		return gpu::swapchain_get_extent(p_window.gpuCtx, p_window.swapchain);
	}

	auto window_get_native_handle(const Window &p_window) -> void *
	{
		#ifdef TST_PLATFORM_WINDOWS

		HWND native_handle{glfwGetWin32Window(p_window.window)};

		#elif defined(TST_PLATFORM_LINUX)

		struct wl_surface* native_handle{glfwGetWaylandWindow(p_window.window)};

		#else

		#error "Unknown platform"

		#endif

		return native_handle;
	}
}
