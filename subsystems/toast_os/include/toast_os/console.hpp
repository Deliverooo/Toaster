#pragma once

#include "system_types.hpp"
#include "toast_os.hpp"

namespace toaster::os
{
	struct TST_OS_API OutputConsole
	{
		Handle outputHandle{nullptr}; // The handle to stdout
		Wnd    wnd{nullptr};          // The handle to the console window itself
	};

	// Creates a console and redirects all input/output to it
	auto TST_OS_API output_console_create(OutputConsole &p_out_console, wcstr p_title) -> void;
	auto TST_OS_API output_console_destroy(OutputConsole &p_console) -> void;
}
