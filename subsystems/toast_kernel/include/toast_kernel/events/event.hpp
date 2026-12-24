#pragma once

#include "../toast_kernel.hpp"

#include "toast_lib/string.hpp"

namespace toaster::knl
{
	enum class EEventType : uint8
	{
		eNone = 0u,
		eWindowClose,
		eWindowMinimize,
		eWindowMaximize,
		eWindowResize,
		eWindowFocus,
		eWindowLostFocus,
		eWindowMoved,
		eWindowFileDrop,
		eKeyPressed,
		eKeyReleased,
		eMouseButtonPressed,
		eMouseButtonReleased,
		eMouseScrolled
	};

	constexpr auto event_type_to_string(EEventType p_event_type) -> StringView
	{
		switch (p_event_type)
		{
			case EEventType::eNone: return "None";
			case EEventType::eWindowClose: return "WindowClose";
			case EEventType::eWindowMinimize: return "WindowMinimize";
			case EEventType::eWindowMaximize: return "WindowMaximize";
			case EEventType::eWindowResize: return "WindowResize";
			case EEventType::eWindowFocus: return "WindowFocus";
			case EEventType::eWindowLostFocus: return "WindowLostFocus";
			case EEventType::eWindowMoved: return "WindowMoved";
			case EEventType::eWindowFileDrop: return "WindowFileDrop";
			case EEventType::eKeyPressed: return "KeyPressed";
			case EEventType::eKeyReleased: return "KeyReleased";
			case EEventType::eMouseButtonPressed: return "MouseButtonPressed";
			case EEventType::eMouseButtonReleased: return "MouseButtonReleased";
			case EEventType::eMouseScrolled: return "MouseScrolled";
			default: return "Unknown";
		}
	}

	// Events are essentially temporary containers that hold some information about an event related to the application.
	// Because they only exist for a small period of time when they are dispatched, there is no need to use virtual polymorphism or heap allocations at all.
	struct TST_KERNEL_API Event
	{
		void *     payload{nullptr}; // Stack pointer to the actual event data. Cannot be nullptr
		EEventType type{EEventType::eNone};
		bool       handled{false};
	};

	#define TST_EVENT_STRUCT_TYPE(__type) static constexpr EEventType c_eventType{EEventType::__type}

	// Takes in a base event and a function for a specific event type and attempts to invoke the function if the types match.
	// Returns true if the event was dispatched, false otherwise.
	template<typename TEvent, typename TFunc> requires std::is_invocable_r_v<bool, TFunc, const TEvent &>
	auto TST_KERNEL_API event_dispatcher_dispatch_event(Event &p_event, TFunc &&p_func) -> bool
	{
		// Check if the event type matches the type
		if (p_event.type == TEvent::c_eventType)
		{
			// Cast the event to type and call the function with it
			p_event.handled = p_func(*static_cast<const TEvent *>(p_event.payload));
			return true;
		}

		return false;
	}

	using EventCallbackFn = void(*)(Event &, void *);
}
