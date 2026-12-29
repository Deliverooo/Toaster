#pragma once

#include "toast_math.hpp"

#include <immintrin.h>

namespace toaster::math
{
	// Macro to automatically define the operators for the storage type (non-SIMD) vector types. 
	#define TST_MATH_DECLARE_VECTOR_OPERATORS(__vec_type)\
	\
	constexpr auto operator[](uint32 p_index) -> Type & { return data[p_index]; }\
	constexpr auto operator[](uint32 p_index) const -> const Type & { return data[p_index]; }\
	\
	constexpr auto operator+(const __vec_type &p_other) const -> __vec_type { __vec_type out; for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { out[i] = data[i] + p_other.data[i]; } return out; }\
	constexpr auto operator+=(const __vec_type &p_other) -> __vec_type & { for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { data[i] += p_other.data[i]; } return *this; } \
	\
	constexpr auto operator-(const __vec_type &p_other) const -> __vec_type { __vec_type out; for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { out[i] = data[i] - p_other.data[i]; } return out; }\
	constexpr auto operator-=(const __vec_type &p_other) -> __vec_type & { for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { data[i] -= p_other.data[i]; } return *this; } \
	\
	constexpr auto operator*(const __vec_type &p_other) const -> __vec_type { __vec_type out; for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { out[i] = data[i] * p_other.data[i]; } return out; }\
	constexpr auto operator*=(const __vec_type &p_other) -> __vec_type & { for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { data[i] *= p_other.data[i]; } return *this; } \
	\
	constexpr auto operator/(const __vec_type &p_other) const -> __vec_type { __vec_type out; for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { out[i] = data[i] / p_other.data[i]; } return out; }\
	constexpr auto operator/=(const __vec_type &p_other) -> __vec_type & { for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { data[i] /= p_other.data[i]; } return *this; }\
	\
	constexpr auto operator*(__vec_type::DataType p_scalar) const -> __vec_type { __vec_type out; for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { out[i] = data[i] * p_scalar; } return out; }\
	constexpr auto operator*=(__vec_type::DataType p_scalar) -> __vec_type & { for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { data[i] *= p_scalar; } return *this; } \
	\
	constexpr auto operator/(__vec_type::DataType p_scalar) const -> __vec_type { __vec_type out; for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { out[i] = data[i] / p_scalar; } return out; }\
	constexpr auto operator/=(__vec_type::DataType p_scalar) -> __vec_type & { for (uint32 i{0u}; i < __vec_type::c_dim; ++i) { data[i] /= p_scalar; } return *this; }

	template<typename Type> requires std::is_arithmetic_v<Type>
	struct Vec2
	{
		static constexpr uint32 c_dim{2u};

		using DataType      = Type;
		using DataArrayType = Array<Type, c_dim>;

		constexpr Vec2() = default;

		constexpr Vec2(Type p_x, Type p_y) : x{p_x}, y{p_y}
		{
		}

		constexpr Vec2(Type p_s) : x{p_s}, y{p_s}
		{
		}

		constexpr Vec2(DataArrayType p_data) : data{p_data}
		{
		}

		TST_MATH_DECLARE_VECTOR_OPERATORS(Vec2)

		union
		{
			struct
			{
				Type x;
				Type y;
			};

			DataArrayType data;
		};
	};

	template<typename Type> requires std::is_arithmetic_v<Type>
	struct Vec3
	{
		static constexpr uint32 c_dim{3u};

		using DataType      = Type;
		using DataArrayType = Array<Type, c_dim>;

		constexpr Vec3() = default;

		constexpr Vec3(Type p_x, Type p_y, Type p_z) : x{p_x}, y{p_y}, z{p_z}
		{
		}

		constexpr Vec3(Type p_s) : x{p_s}, y{p_s}, z{p_s}
		{
		}

		constexpr Vec3(const DataArrayType &p_data) : data{p_data}
		{
		}

		TST_MATH_DECLARE_VECTOR_OPERATORS(Vec3)

		union
		{
			struct
			{
				Type x;
				Type y;
				Type z;
			};

			DataArrayType data;
		};
	};

	template<typename Type> requires std::is_arithmetic_v<Type>
	struct Vec4
	{
		static constexpr uint32 c_dim{4u};

		using DataType      = Type;
		using DataArrayType = Array<Type, c_dim>;

		constexpr Vec4() = default;

		constexpr Vec4(Type p_x, Type p_y, Type p_z, Type p_w) : x{p_x}, y{p_y}, z{p_z}, w{p_w}
		{
		}

		constexpr Vec4(Type p_s) : x{p_s}, y{p_s}, z{p_s}, w{p_s}
		{
		}

		constexpr Vec4(const DataArrayType &p_data) : data{p_data}
		{
		}

		TST_MATH_DECLARE_VECTOR_OPERATORS(Vec4)
		
		union
		{
			struct
			{
				Type x;
				Type y;
				Type z;
				Type w;
			};

			DataArrayType data;
		};
	};

	using Float2 = Vec2<float32>;
	using Float3 = Vec3<float32>;
	using Float4 = Vec4<float32>;

	using Int2 = Vec2<int32>;
	using Int3 = Vec3<int32>;
	using Int4 = Vec4<int32>;

	using UInt2 = Vec2<uint32>;
	using UInt3 = Vec3<uint32>;
	using UInt4 = Vec4<uint32>;

	struct Rect
	{
		constexpr Rect() = default;

		constexpr Rect(UInt2 p_size) : size(p_size), offset(0, 0)
		{
		}

		UInt2 size{0u, 0u};
		Int2  offset{0, 0};
	};

	struct Viewport // Should map directly to VkViewport
	{
		constexpr Viewport() = default;

		constexpr Viewport(Float2 p_size) : offset(0.0f, 0.0f), size(p_size), depthBounds(0.0f, 1.0f)
		{
		}

		constexpr Viewport(const Rect &p_rect, Float2 p_depth_bounds = Float2{0.0f, 1.0f}) : offset(static_cast<float32>(p_rect.offset.x),
																									static_cast<float32>(p_rect.offset.y)),
																							 size(static_cast<float32>(p_rect.size.x),
																								  static_cast<float32>(p_rect.size.y)), depthBounds(p_depth_bounds)
		{
		}

		Float2 offset{0.0f, 0.0f};
		Float2 size{0.0f, 0.0f};
		Float2 depthBounds{0.0f, 1.0f}; // Min depth and max depth
	};

	using M128 = __m128;

	constexpr M128 c_vectorZero{0.0f, 0.0f, 0.0f, 0.0f};

	// _mm_shuffle_ps creates a new vector by combining the two vectors,
	// placing two indices from 'a' into the first half and two indices from 'b' into the latter half.
	// TST_SHUFFLE_PS provides the mask that specifies these indices from 'a' and 'b' to select.
	#define TST_SHUFFLE_PS(__a_0, __a_1, __b_0, __b_1) _MM_SHUFFLE(__b_1, __b_0, __a_1, __a_0)

	struct alignas(alignof(M128)) Vector
	{
		constexpr Vector(M128 p_m128) : data{p_m128}
		{
		}

		constexpr Vector() : data{c_vectorZero}
		{
		}

		Vector(float32 p_x, float32 p_y, float32 p_z, float32 p_w) : data{_mm_set_ps(p_x, p_y, p_z, p_w)}
		{
		}

		Vector(float32 p_s) : data{_mm_load_ss(&p_s)}
		{
		}

		Vector(Float2 p_vector) : data{_mm_castpd_ps(_mm_loadu_pd(reinterpret_cast<const float64 *>(&p_vector)))}
		{
		}

		Vector(const Float3 &p_vector) : data{_mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const float64 *>(&p_vector))), _mm_load_ss(&p_vector.z))}
		{
		}

		Vector(const Float4 &p_vector) : data{_mm_loadu_ps(p_vector.data.data())}
		{
		}

		static auto TST_MATH_CALLCONV replicate(float32 p_s) -> Vector { return _mm_set_ps1(p_s); }

		auto store(float32 &p_out) const -> void { _mm_store_ss(&p_out, data); }

		auto store(Float2 &p_out) const -> void
		{
			// Because a float is half a double's size,
			// we can cast the __m128 into a __m128d and reinterpret it's first lower double as two floats and store it in the Float2
			_mm_store_sd(reinterpret_cast<float64 *>(p_out.data.data()), _mm_castps_pd(data));
		}

		auto store(Float3 &p_out) const -> void
		{
			// Because a float is half a double's size,
			// we can cast the __m128 into a __m128d and reinterpret it's first lower double as two floats and store it in the Float2's xy
			_mm_store_sd(reinterpret_cast<float64 *>(p_out.data.data()), _mm_castps_pd(data));

			// Finally, to get the z component, extract the z component from data into an __m128 by permuting out it's third index.
			M128 z{_mm_permute_ps(data, TST_SHUFFLE_PS(2, 2, 2, 2))};
			_mm_store_ss(&p_out.z, z);
		}

		auto store(Float4 &p_out) const -> void { _mm_storeu_ps(p_out.data.data(), data); }

		auto TST_MATH_CALLCONV operator+(Vector p_other) const -> Vector { return _mm_add_ps(data, p_other.data); }

		auto TST_MATH_CALLCONV operator+=(Vector p_other) -> Vector &
		{
			data = _mm_add_ps(data, p_other.data);
			return *this;
		}

		auto TST_MATH_CALLCONV operator-(Vector p_other) const -> Vector { return _mm_sub_ps(data, p_other.data); }

		auto TST_MATH_CALLCONV operator-=(Vector p_other) -> Vector &
		{
			data = _mm_sub_ps(data, p_other.data);
			return *this;
		}

		auto TST_MATH_CALLCONV operator*(float32 p_scalar) const -> Vector { return _mm_mul_ps(data, _mm_set_ps1(p_scalar)); }

		auto TST_MATH_CALLCONV operator*=(float32 p_scalar) -> Vector &
		{
			data = _mm_mul_ps(data, _mm_set_ps1(p_scalar));
			return *this;
		}

		auto TST_MATH_CALLCONV operator*(Vector p_other) const -> Vector { return _mm_mul_ps(data, p_other.data); }

		auto TST_MATH_CALLCONV operator*=(Vector p_other) -> Vector &
		{
			data = _mm_mul_ps(data, p_other.data);
			return *this;
		}

		auto TST_MATH_CALLCONV operator/(float32 p_scalar) const -> Vector { return _mm_div_ps(data, _mm_set_ps1(p_scalar)); }

		auto TST_MATH_CALLCONV operator/=(float32 p_scalar) -> Vector &
		{
			data = _mm_div_ps(data, _mm_set_ps1(p_scalar));
			return *this;
		}

		// auto TST_MATH_CALLCONV dot(Vector p_other) -> float32
		// {
		// return _mm_dp_ps()
		// }

		M128 data;
	};

	struct alignas(alignof(M128)) Matrix
	{
		constexpr Matrix() = default;

		Array<M128, 4u> data;
	};
}
