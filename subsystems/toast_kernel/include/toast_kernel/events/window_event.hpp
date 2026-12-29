#pragma once

#include "event.hpp"
#include "toast_lib/vector.hpp"

#include <filesystem>

namespace toaster::knl
{
	struct TST_KERNEL_API WindowCloseEvent
	{
		TST_EVENT_STRUCT_TYPE(eWindowClose);
	};

	struct TST_KERNEL_API WindowResizeEvent
	{
		TST_EVENT_STRUCT_TYPE(eWindowResize);

		math::UInt2 size{0u, 0u};
	};

	struct TST_KERNEL_API WindowMinimizeEvent
	{
		TST_EVENT_STRUCT_TYPE(eWindowMinimize);

		bool minimised{false};
	};

	struct TST_KERNEL_API WindowMaximizeEvent
	{
		TST_EVENT_STRUCT_TYPE(eWindowMaximize);

		bool maximised{false};
	};

	struct TST_KERNEL_API WindowFileDropEvent
	{
		TST_EVENT_STRUCT_TYPE(eWindowFileDrop);

		Vector<std::filesystem::path> filepaths;
	};
}
