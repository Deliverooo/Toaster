#include "toast_kernel/input.hpp"

#include <GLFW/glfw3.h>

namespace toaster::knl
{
	auto input_ctx_create(InputContext &p_out_input_ctx, void *p_window_ctx) -> void
	{
		p_out_input_ctx.windowCtx = p_window_ctx;

		// Set the default values for the mouse and scroll
		XMStoreFloat2(&p_out_input_ctx.mousePos, XMVectorReplicate(0.0f));
		XMStoreFloat2(&p_out_input_ctx.mouseDelta, XMVectorReplicate(0.0f));
		XMStoreFloat2(&p_out_input_ctx.scroll, XMVectorReplicate(0.0f));

		p_out_input_ctx.currentCursorMode = ECursorMode::eNormal;
		p_out_input_ctx.firstMouse        = true;
	}

	auto input_ctx_destroy(InputContext &p_input_ctx) -> void
	{
		input_clear_states(p_input_ctx);
		p_input_ctx.windowCtx = nullptr;

		XMStoreFloat2(&p_input_ctx.mousePos, XMVectorReplicate(0.0f));
		XMStoreFloat2(&p_input_ctx.mouseDelta, XMVectorReplicate(0.0f));
		XMStoreFloat2(&p_input_ctx.scroll, XMVectorReplicate(0.0f));

		p_input_ctx.currentCursorMode = ECursorMode::eNormal;
		p_input_ctx.firstMouse        = false;
	}

	auto input_is_key_down(const InputContext &p_input_ctx, EKeyCode p_key_code) -> bool
	{
		return p_input_ctx.currentKeyStates[TST_UT(p_key_code)];
	}

	auto input_is_key_pressed(const InputContext &p_input_ctx, EKeyCode p_key_code) -> bool
	{
		return p_input_ctx.currentKeyStates[TST_UT(p_key_code)] && !p_input_ctx.previousKeyStates[TST_UT(p_key_code)];
	}

	auto input_is_key_released(const InputContext &p_input_ctx, EKeyCode p_key_code) -> bool
	{
		return !p_input_ctx.currentKeyStates[TST_UT(p_key_code)] && p_input_ctx.previousKeyStates[TST_UT(p_key_code)];
	}

	auto input_is_mouse_button_down(const InputContext &p_input_ctx, EMouseButton p_button) -> bool
	{
		return p_input_ctx.currentMouseStates[TST_UT(p_button)];
	}

	auto input_is_mouse_button_pressed(const InputContext &p_input_ctx, EMouseButton p_button) -> bool
	{
		return p_input_ctx.currentMouseStates[TST_UT(p_button)] && !p_input_ctx.previousMouseStates[TST_UT(p_button)];
	}

	auto input_is_mouse_button_released(const InputContext &p_input_ctx, EMouseButton p_button) -> bool
	{
		return !p_input_ctx.currentMouseStates[TST_UT(p_button)] && p_input_ctx.previousMouseStates[TST_UT(p_button)];
	}

	auto input_get_cursor_mode(const InputContext &p_input_ctx) -> ECursorMode
	{
		return p_input_ctx.currentCursorMode;
	}

	auto input_set_cursor_mode(InputContext &p_input_ctx, ECursorMode p_cursor_mode) -> void
	{
		glfwSetInputMode(static_cast<GLFWwindow *>(p_input_ctx.windowCtx), GLFW_CURSOR, GLFW_CURSOR_NORMAL + TST_ENUM_VAL(p_cursor_mode));
		if (p_cursor_mode == ECursorMode::eDisabled)
			glfwSetInputMode(static_cast<GLFWwindow *>(p_input_ctx.windowCtx), GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
		p_input_ctx.currentCursorMode = p_cursor_mode;
	}

	auto input_update(InputContext &p_input_ctx) -> void
	{
		p_input_ctx.previousKeyStates   = p_input_ctx.currentKeyStates;
		p_input_ctx.previousMouseStates = p_input_ctx.currentMouseStates;

		// Reset the mouse and scroll delta to 0
		XMStoreFloat2(&p_input_ctx.mouseDelta, XMVectorReplicate(0.0f));
		XMStoreFloat2(&p_input_ctx.scroll, XMVectorReplicate(0.0f));
	}

	auto input_clear_states(InputContext &p_input_ctx) -> void
	{
		p_input_ctx.currentKeyStates.reset();
		p_input_ctx.previousKeyStates.reset();

		p_input_ctx.currentMouseStates.reset();
		p_input_ctx.previousMouseStates.reset();
	}

	auto TST_MATH_CALLCONV input_get_mouse_pos(const InputContext &p_input_ctx) -> math::Vector
	{
		return XMLoadFloat2(&p_input_ctx.mousePos);
	}

	auto TST_MATH_CALLCONV input_get_mouse_delta_pos(const InputContext &p_input_ctx) -> math::Vector
	{
		return XMLoadFloat2(&p_input_ctx.mouseDelta);
	}

	auto TST_MATH_CALLCONV input_get_mouse_scroll(const InputContext &p_input_ctx) -> math::Vector
	{
		return XMLoadFloat2(&p_input_ctx.scroll);
	}

	auto TST_MATH_CALLCONV input_set_mouse_pos(InputContext &p_input_ctx, math::Vector p_mouse_pos) -> void
	{
		XMStoreFloat2(&p_input_ctx.mousePos, p_mouse_pos);
		glfwSetCursorPos(static_cast<GLFWwindow *>(p_input_ctx.windowCtx), static_cast<float64>(p_input_ctx.mousePos.x), static_cast<float64>(p_input_ctx.mousePos.y));
	}
}
