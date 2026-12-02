#pragma once

#include <fmt/format.h>

#include "array.hpp"
#include "string.hpp"
#include "handle.hpp"

namespace toaster
{
	struct TST_LIB_API ByteSize
	{
		uint64 size{0u};
		bool   base2Units{false};
	};
}

template<>
struct fmt::formatter<toaster::ByteSize>
{
	constexpr auto parse(format_parse_context &p_ctx) { return p_ctx.begin(); }

	auto format(const toaster::ByteSize &p_byte_size, format_context &p_ctx) const
	{
		constexpr toaster::Array<toaster::StringView, 6u> decimal_units{"B", "KB", "MB", "GB", "TB", "PB"};
		constexpr toaster::Array<toaster::StringView, 6u> binary_units{"B", "KiB", "MiB", "GiB", "TiB", "PiB"};

		const float64 base{p_byte_size.base2Units ? 1024.0 : 1000.0};
		const auto &  units{p_byte_size.base2Units ? binary_units : decimal_units};

		float64 size{static_cast<float64>(p_byte_size.size)};
		uint64  unit_index{0ull};

		while (size >= base && unit_index < units.size() - 1ull)
		{
			size /= base;
			++unit_index;
		}

		if (unit_index == 0ull)
			return fmt::format_to(p_ctx.out(), "{} {}", p_byte_size.size, units[unit_index]);

		return fmt::format_to(p_ctx.out(), "{:.2f} {}", size, units[unit_index]);
	}
};

template<typename Type>
struct fmt::formatter<toaster::Handle<Type> >
{
	constexpr auto parse(format_parse_context &p_ctx) { return p_ctx.begin(); }

	auto format(toaster::Handle<Type> p_handle, format_context &p_ctx) const
	{
		return fmt::format_to(p_ctx.out(), "[{:016x} | {:016x}]", p_handle.getId(), p_handle.getMagic());
	}
};
