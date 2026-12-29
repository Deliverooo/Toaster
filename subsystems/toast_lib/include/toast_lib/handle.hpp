#pragma once

#include <compare>
#include <functional>
#include "system_types.h"

namespace toaster
{
	// Better because it is 64 bit and more like a pointer
	template<typename Type>
	struct Handle
	{
		uint64 handle{0ull};

		constexpr Handle() = default;

		constexpr Handle(uint32 p_id, uint32 p_magic) : handle(static_cast<uint64>(p_id) | (static_cast<uint64>(p_magic) << 32ull))
		{
		}

		constexpr Handle(nulltype) : handle(0ull) // This makes it look better
		{
		}

		explicit constexpr Handle(uint64 p_handle) : handle(p_handle)
		{
		}

		[[nodiscard]] constexpr auto getId() const -> uint32 { return static_cast<uint32>(handle & 0xFFFFFFFFull); }
		[[nodiscard]] constexpr auto getMagic() const -> uint32 { return static_cast<uint32>((handle >> 32ull) & 0xFFFFFFFFull); }

		[[nodiscard]] constexpr auto valid() const -> bool { return getMagic() != 0ull; } // Only checks if the handle itself is valid, not that the pool thinks it is

		auto operator<=>(const Handle &) const = default; // I need to be able to run algorithms on ts

		constexpr          operator bool() const { return valid(); }
		explicit constexpr operator uint64() const { return handle; }
	};

	template<>
	struct Handle<void>
	{
		uint64 handle{0ull};

		constexpr Handle() = default;

		constexpr Handle(uint32 p_id, uint32 p_magic) : handle(static_cast<uint64>(p_id) | (static_cast<uint64>(p_magic) << 32ull))
		{
		}

		constexpr Handle(nulltype) : handle(0ull) // This makes it look better
		{
		}

		constexpr Handle(uint64 p_handle) : handle(p_handle)
		{
		}

		template<typename TOther>
		constexpr Handle(Handle<TOther> p_other) : handle(p_other.handle)
		{
		}

		[[nodiscard]] constexpr auto getId() const -> uint32 { return static_cast<uint32>(handle & 0xFFFFFFFFull); }
		[[nodiscard]] constexpr auto getMagic() const -> uint32 { return static_cast<uint32>((handle >> 32ull) & 0xFFFFFFFFull); }

		[[nodiscard]] constexpr auto valid() const -> bool { return getMagic() != 0ull; } // Only checks if the handle itself is valid, not that the pool thinks it is

		auto operator<=>(const Handle &) const = default; // I need to be able to run algorithms on ts

		constexpr          operator bool() const { return valid(); }
		explicit constexpr operator uint64() const { return handle; }

		template<typename TOther>
		constexpr auto as() -> Handle<TOther> { return Handle<TOther>{handle}; }
	};

	using HandleVariant = Handle<void>;
}

#define TST_DECLARE_HANDLE(__tag, __atribute) \
struct __atribute __tag;\
using __tag##Handle = ::toaster::Handle<__tag>

namespace std
{
	template<typename Tag>
	struct hash<toaster::Handle<Tag> >
	{
		inline auto operator()(const toaster::Handle<Tag> &p_handle) const noexcept -> size_t
		{
			return std::hash<uint64>{}(p_handle.handle);
		}
	};
}
