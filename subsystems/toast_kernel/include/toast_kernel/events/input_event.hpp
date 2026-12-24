#pragma once

#include "event.hpp"
#include "toast_kernel/input.hpp"

namespace toaster::knl
{
	struct TST_KERNEL_API KeyPressEvent
	{
		TST_EVENT_STRUCT_TYPE(eKeyPressed);

		EKeyCode keyCode{EKeyCode::eMax};
	};

	struct TST_KERNEL_API KeyReleaseEvent
	{
		TST_EVENT_STRUCT_TYPE(eKeyReleased);

		EKeyCode keyCode{EKeyCode::eMax};
	};

	struct TST_KERNEL_API MouseButtonPressEvent
	{
		TST_EVENT_STRUCT_TYPE(eMouseButtonPressed);

		EMouseButton button{EMouseButton::eMax};
	};

	struct TST_KERNEL_API MouseButtonReleaseEvent
	{
		TST_EVENT_STRUCT_TYPE(eMouseButtonReleased);

		EMouseButton button{EMouseButton::eMax};
	};

	struct TST_KERNEL_API MouseScrollEvent
	{
		TST_EVENT_STRUCT_TYPE(eMouseScrolled);

		math::Float2 deltaScroll;
	};
}
