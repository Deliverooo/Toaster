#pragma once

#include <fmt/chrono.h>
#include <fmt/color.h>
#include <fmt/ranges.h>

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
		fmt::println("["#__logger_name"] [{:%H:%M:%S}] ["#__level_display"] {}",\
		now, fmt::styled(fmt::format(p_fmt, std::forward<TArgs>(p_args)...), ::toaster::log::_get_style((::toaster::log::ELogStyle::e##__level_display))));\
	}\
	}

	TST_DECLARE_LOG_FN(, Toaster, trace, Trace)

	TST_DECLARE_LOG_FN(, Toaster, info, Info)

	TST_DECLARE_LOG_FN(, Toaster, warn, Warn)

	TST_DECLARE_LOG_FN(, Toaster, error, Error)
}
