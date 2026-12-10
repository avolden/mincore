#pragma once

#include <stdint.h>

#include "concepts.hh"
#include "initializer_list.hh"

using nullptr_t = decltype(nullptr);

namespace mc
{
	template <typename T, typename S>
	class array_view_impl
	{
	public:
		constexpr array_view_impl() = default;
		constexpr array_view_impl(nullptr_t) = delete;
		constexpr array_view_impl(nullptr_t, uint32_t) = delete;

		template <typename S2>
		constexpr array_view_impl(array_view_impl<T, S2> const& other)
			requires(constant<typename S::type> && !constant<typename S2::type>);
		template <uint32_t N>
		constexpr array_view_impl(S::type (&arr)[N]);
		constexpr array_view_impl(S::ptr data, uint32_t len);
		constexpr array_view_impl(std::initializer_list<T> ilist)
			requires constant<typename S::type>;

		constexpr bool     empty() const;
		constexpr uint32_t size() const;
		constexpr S::ptr   data() const;

		constexpr S::ref operator[](uint32_t idx) const;
		constexpr S::ref front() const;
		constexpr S::ref back() const;

		constexpr array_view_impl<T, S> subarr(uint32_t idx, uint32_t len) const;

	private:
		S::ptr   arr_ {nullptr};
		uint32_t len_ {0};
	};

	namespace internal
	{
		template <typename T>
		struct mut_array_view_types
		{
			using type = T;
			using ptr = T*;
			using ref = T&;
		};

		template <typename T>
		struct array_view_types
		{
			using type = T const;
			using ptr = T const*;
			using ref = T const&;
		};
	}

	template <typename T>
	using array_view = array_view_impl<T, internal::array_view_types<T>>;

	// Deduction guides for array_view
	template <typename T>
	array_view_impl(T const*) -> array_view_impl<T, internal::array_view_types<T>>;
	template <typename T>
	array_view_impl(T const*, uint32_t)
		-> array_view_impl<T, internal::array_view_types<T>>;
	template <typename T>
	array_view_impl(std::initializer_list<T>)
		-> array_view_impl<T, internal::array_view_types<T>>;

	template <typename T>
	using mut_array_view = array_view_impl<T, internal::mut_array_view_types<T>>;

	// Deduction guides for mut_array_view
	template <typename T>
	array_view_impl(T*) -> array_view_impl<T, internal::mut_array_view_types<T>>;
	template <typename T>
	array_view_impl(T*, uint32_t)
		-> array_view_impl<T, internal::mut_array_view_types<T>>;
}

namespace mc
{
	template <typename T, typename S>
	template <typename S2>
	constexpr array_view_impl<T, S>::array_view_impl(array_view_impl<T, S2> const& other)
		requires(constant<typename S::type> && !constant<typename S2::type>)
	: arr_ {other.data()}
	, len_ {other.size()}
	{}

	template <typename T, typename S>
	template <uint32_t N>
	constexpr array_view_impl<T, S>::array_view_impl(S::type (&arr)[N])
	: arr_ {arr}
	, len_ {N}
	{}

	template <typename T, typename S>
	constexpr array_view_impl<T, S>::array_view_impl(S::ptr data, uint32_t len)
	: arr_ {data}
	, len_ {len}
	{}

	template <typename T, typename S>
	constexpr array_view_impl<T, S>::array_view_impl(std::initializer_list<T> ilist)
		requires constant<typename S::type>
	: arr_ {ilist.begin()}
	, len_ {static_cast<uint32_t>(ilist.size())}
	{}

	template <typename T, typename S>
	constexpr bool array_view_impl<T, S>::empty() const
	{
		return len_ == 0;
	}

	template <typename T, typename S>
	constexpr uint32_t array_view_impl<T, S>::size() const
	{
		return len_;
	}

	template <typename T, typename S>
	constexpr S::ptr array_view_impl<T, S>::data() const
	{
		return arr_;
	}

	template <typename T, typename S>
	constexpr S::ref array_view_impl<T, S>::operator[](uint32_t idx) const
	{
		return arr_[idx];
	}

	template <typename T, typename S>
	constexpr S::ref array_view_impl<T, S>::front() const
	{
		return arr_[0];
	}

	template <typename T, typename S>
	constexpr S::ref array_view_impl<T, S>::back() const
	{
		return arr_[len_ - 1];
	}

	template <typename T, typename S>
	constexpr array_view_impl<T, S> array_view_impl<T, S>::subarr(uint32_t idx,
	                                                              uint32_t len) const
	{
		return {arr_ + idx, len};
	}
}
