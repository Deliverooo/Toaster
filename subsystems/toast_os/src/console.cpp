#include "toast_os/console.hpp"

#include <cassert>
#include <cstdio>
#include <iostream>

#include <dwmapi.h>
#include <uxtheme.h>

namespace toaster::os
{
	auto output_console_create(OutputConsole &p_out_console, wcstr p_title) -> void
	{
		ALLOC_CONSOLE_OPTIONS console_alloc_options{};
		console_alloc_options.useShowWindow = true;
		console_alloc_options.showWindow    = SW_HIDE;
		console_alloc_options.mode          = ALLOC_CONSOLE_MODE_NEW_WINDOW;
		ALLOC_CONSOLE_RESULT console_alloc_result{};
		if (!SUCCEEDED(AllocConsoleWithOptions(&console_alloc_options, &console_alloc_result)))
		{
			MessageBox(nullptr, "Failed to create output console", "Error", MB_ICONERROR);
			std::abort();
		}

		p_out_console.outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
		p_out_console.wnd          = GetConsoleWindow();

		// Redirect the standard output and input to the console
		FILE *fp{nullptr};
		freopen_s(&fp, "CONOUT$", "w", stdout);
		freopen_s(&fp, "CONOUT$", "w", stderr);
		freopen_s(&fp, "CONIN$", "r", stdin);

		// Clear all output/input streams
		std::cout.clear();
		std::clog.clear();
		std::cerr.clear();
		std::cin.clear();

		std::wcout.clear();
		std::wclog.clear();
		std::wcerr.clear();
		std::wcin.clear();

		// I don't know what this does, but it is required...
		std::ios_base::sync_with_stdio(true);

		#pragma region setup window

		// Enable "immersive" dark mode
		ibool use_dark_mode{true};
		DwmSetWindowAttribute(p_out_console.wnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &use_dark_mode, sizeof(ibool));

		// Round the corners of the window
		DWM_WINDOW_CORNER_PREFERENCE corner_preference{DWMWCP_ROUND};
		DwmSetWindowAttribute(p_out_console.wnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner_preference, sizeof(DWM_WINDOW_CORNER_PREFERENCE));

		SetWindowTheme(p_out_console.wnd, L"DarkMode_Explorer", nullptr);

		#pragma endregion

		// Set the console title to the one provided
		SetConsoleTitleW(p_title);

		// To allow Unicode characters to be outputted, we need to enable UTF-8 support.
		SetConsoleOutputCP(CP_UTF8);

		// Enable ANSI colour formatting escape sequences
		dword mode{0u};
		GetConsoleMode(p_out_console.outputHandle, &mode);
		mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
		SetConsoleMode(p_out_console.outputHandle, mode);

		CONSOLE_FONT_INFOEX font_info{};
		font_info.cbSize = sizeof(CONSOLE_FONT_INFOEX);
		if (GetCurrentConsoleFontEx(p_out_console.outputHandle, false, &font_info))
		{
			font_info.dwFontSize.X = 0;
			font_info.dwFontSize.Y = 18;
			font_info.FontWeight   = FW_NORMAL;
			wcscpy_s(font_info.FaceName, L"Cascadia Mono");
			SetCurrentConsoleFontEx(p_out_console.outputHandle, false, &font_info);
		}

		ShowWindow(p_out_console.wnd, SW_SHOW);
	}

	auto output_console_destroy([[maybe_unused]] OutputConsole &p_console) -> void
	{
		fclose(stdout);
		fclose(stderr);
		fclose(stdin);

		FreeConsole();
	}
}
