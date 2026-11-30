#pragma once

#include <initializer_list>
#include <type_traits>

#include "system_types.h"

namespace toaster
{
	template<typename Type>
	class InitialiserList
	{
	public:
		constexpr InitialiserList() noexcept : m_ptr(nullptr), m_count(0u)
		{
		}

		constexpr InitialiserList(nulltype) noexcept : m_ptr(nullptr), m_count(0u)
		{
		}

		constexpr InitialiserList(const Type &p_value) noexcept : m_ptr(&p_value), m_count(1u)
		{
		}

		constexpr InitialiserList(const Type *p_ptr, uint32 p_count) noexcept : m_ptr(p_ptr), m_count(p_count)
		{
		}

		template<uint64 Size>
		constexpr InitialiserList(const Type (&p_ptr)[Size]) noexcept : m_ptr(p_ptr), m_count(static_cast<uint32>(Size))
		{
		}

		constexpr InitialiserList(const std::initializer_list<Type> &p_initialiser_list) noexcept : m_ptr(p_initialiser_list.begin()),
																									m_count(static_cast<uint32>(p_initialiser_list.size()))
		{
		}

		template<typename TContainer> requires std::is_convertible_v<decltype(std::declval<TContainer>().data()), Type *> && std::is_convertible_v<decltype(std::declval<
												   TContainer>().size()), std::size_t>
		constexpr InitialiserList(const TContainer &p_container) : m_ptr(p_container.data()), m_count(static_cast<uint32>(p_container.size()))
		{
		}

		constexpr auto begin() const noexcept -> const Type * { return m_ptr; }

		constexpr auto end() const noexcept -> const Type * { return m_ptr + m_count; }

		constexpr auto front() const noexcept -> const Type & { return *m_ptr; }
		constexpr auto back() const noexcept -> const Type & { return *(m_ptr + m_count - 1); }

		constexpr auto is_empty() const -> bool { return !m_count; }
		constexpr auto size() const -> uint32 { return m_count; }
		constexpr auto size_bytes() const -> uint64 { return m_count * sizeof(Type); }
		constexpr auto data() const -> const Type * { return m_ptr; }

		constexpr auto operator[](uint32 p_index) const -> const Type & { return m_ptr[p_index]; }

	private:
		Type * m_ptr{nullptr};
		uint32 m_count{0u};
	};
}
