#pragma once

#include <fmt/chrono.h>
#include <fmt/color.h>
#include <fmt/ranges.h>

#include "system_types.h"

namespace toaster::log
{
	enum class ELogStyle :uint8
	{
		eTrace,
		eInfo,
		eWarn,
		eError
	};

	constexpr fmt::text_style c_traceStyle{fmt::fg(fmt::color::alice_blue) | fmt::emphasis::bold};
	constexpr fmt::text_style c_infoStyle{fmt::fg(fmt::color::light_sea_green) | fmt::emphasis::bold};
	constexpr fmt::text_style c_warnStyle{fmt::fg(fmt::color::light_golden_rod_yellow) | fmt::emphasis::bold};
	constexpr fmt::text_style c_errorStyle{fmt::fg(fmt::color::tomato) | fmt::emphasis::bold};

	consteval auto _get_style(ELogStyle p_style) -> fmt::text_style
	{
		switch (p_style)
		{
			case ELogStyle::eTrace:
				return c_traceStyle;
			case ELogStyle::eInfo:
				return c_infoStyle;
			case ELogStyle::eWarn:
				return c_warnStyle;
			case ELogStyle::eError:
				return c_errorStyle;
		}

		return c_traceStyle;
	}

	#define TST_DECLARE_LOG_FN(__logger_namespace, __logger_name, __level, __level_display)\
	namespace __logger_namespace {\
		template<typename... TArgs>\
		constexpr auto __level(fmt::format_string<TArgs...> p_fmt, TArgs &&... p_args) -> void\
		{\
			auto now{std::chrono::system_clock::now()};\
			fmt::println("["#__logger_name"] [{:%H:%M}] ["#__level_display"]: {}",\
			now, fmt::styled(fmt::format(p_fmt, std::forward<TArgs>(p_args)...), ::toaster::log::_get_style((::toaster::log::ELogStyle::e##__level_display))));\
		}\
	}

	#define TST_DECLARE_LOG_FUNCTIONS(__logger_namespace, __logger_name)\
	TST_DECLARE_LOG_FN(__logger_namespace, __logger_name, trace, Trace)\
	TST_DECLARE_LOG_FN(__logger_namespace, __logger_name, info, Info)\
	TST_DECLARE_LOG_FN(__logger_namespace, __logger_name, warn, Warn)\
	TST_DECLARE_LOG_FN(__logger_namespace, __logger_name, error, Error)\
	namespace __logger_namespace { auto new_line() -> void { fmt::println(""); } }

	TST_DECLARE_LOG_FUNCTIONS(, Toaster)
}

// Copy these for any other loggers

#define TST_LOG_TRACE(...) ::toaster::log::trace(__VA_ARGS__)
#define TST_LOG_INFO(...) ::toaster::log::info(__VA_ARGS__)
#define TST_LOG_WARN(...) ::toaster::log::warn(__VA_ARGS__)
#define TST_LOG_ERROR(...) ::toaster::log::error(__VA_ARGS__)
#define TST_LOG_NEW_LINE() ::toaster::log::new_line()

#if TST_DEBUG
#define TST_DEBUG_LOG_TRACE(...) ::toaster::log::trace(__VA_ARGS__)
#define TST_DEBUG_LOG_INFO(...) ::toaster::log::info(__VA_ARGS__)
#define TST_DEBUG_LOG_WARN(...) ::toaster::log::warn(__VA_ARGS__)
#define TST_DEBUG_LOG_ERROR(...) ::toaster::log::error(__VA_ARGS__)
#define TST_DEBUG_LOG_NEW_LINE() ::toaster::log::new_line()
#else
#define TST_DEBUG_LOG_TRACE(...)
#define TST_DEBUG_LOG_INFO(...)
#define TST_DEBUG_LOG_WARN(...)
#define TST_DEBUG_LOG_ERROR(...)
#define TST_DEBUG_LOG_NEW_LINE()
#endif
