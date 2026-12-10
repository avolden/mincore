#pragma once

#include "concepts.hh"
#include "function_ref.hh"
// #include "vector.hh"

#include <math.h>
#include <stdint.h>

namespace mc
{
	template <internal::vector_type T>
	class vector;

	enum class sort_algo
	{
		heap,
		quick,
		insertion,
		intro
	};

	template <typename T>
	concept sortable = move_constructible<T> && move_assignable<T>;

	namespace internal
	{
		template <typename T>
		concept comparable = requires(T& a, T& b) {
			{ a < b } -> same_as<bool>;
		};

		template <typename T>
		bool default_compare(T& a, T& b)
			requires sortable<T> && comparable<T>;
	}

	template <sort_algo alg = sort_algo::intro, sortable T>
	void sort(mc::vector<T>& v, function_ref<bool(T&, T&)> compare =
	                                function_ref(internal::default_compare<T>));

	template <sort_algo alg = sort_algo::intro, sortable T, size_t N>
	void sort(T (&arr)[N],
	          function_ref<bool(T&, T&)> compare = internal::default_compare<T>);

	template <sort_algo alg = sort_algo::intro, sortable T>
	void sort(T* arr, uint32_t size,
	          function_ref<bool(T&, T&)> compare = internal::default_compare<T>);

	template <sort_algo alg = sort_algo::intro, sortable T>
	void sort(T* arr, uint32_t start, uint32_t end, uint32_t depth,
	          function_ref<bool(T&, T&)> compare);
}

namespace mc
{
	namespace internal
	{
		template <typename T>
		bool default_compare(T& a, T& b)
			requires sortable<T> && comparable<T>
		{
			return a < b;
		}

		template <sortable T>
		void swap(T& a, T& b)
		{
			T c {static_cast<T&&>(a)};
			a = static_cast<T&&>(b);
			b = static_cast<T&&>(c);
		}

		template <sortable T>
		void heapify(T* arr, uint32_t n, uint32_t i, function_ref<bool(T&, T&)>& compare)
		{
			while (true)
			{
				uint32_t largest {i};
				uint32_t left {2 * i + 1};
				uint32_t right {2 * i + 2};

				if (left < n && !compare(arr[left], arr[largest]))
					largest = left;
				if (right < n && !compare(arr[right], arr[largest]))
					largest = right;

				if (largest == i)
					break;

				swap(arr[i], arr[largest]);
				i = largest;
			}
		}

		template <sortable T>
		uint32_t partition(T* arr, uint32_t start, uint32_t end,
		                   function_ref<bool(T&, T&)>& compare)
		{
			uint32_t i {start};
			for (uint32_t j {start}; j < end; ++j)
			{
				if (compare(arr[j], arr[end - 1]))
				{
					swap(arr[i], arr[j]);
					++i;
				}
			}

			swap(arr[i], arr[end - 1]);
			return i;
		}
	}

	template <sort_algo alg, sortable T>
	void sort(mc::vector<T>& v, function_ref<bool(T&, T&)> compare)
	{
		uint32_t depth {0};
		if constexpr (alg == sort_algo::intro)
			depth = log2(v.size());

		sort<alg>(v.data(), 0, v.size(), depth, compare);
	}

	template <sort_algo alg, sortable T, size_t N>
	void sort(T (&arr)[N], function_ref<bool(T&, T&)> compare)
	{
		uint32_t depth {0};
		if constexpr (alg == sort_algo::intro)
			depth = log2(N);

		sort<alg>(arr, 0, N, depth, compare);
	}

	template <sort_algo alg, sortable T>
	void sort(T* arr, uint32_t size, function_ref<bool(T&, T&)> compare)
	{
		uint32_t depth {0};
		if constexpr (alg == sort_algo::intro)
			depth = log2(size);

		sort<alg>(arr, 0, size, depth, compare);
	}

	template <sort_algo alg, sortable T>
	void sort(T* arr, uint32_t start, uint32_t end, uint32_t depth,
	          function_ref<bool(T&, T&)> compare)
	{
		if constexpr (alg == sort_algo::heap)
		{
			for (uint32_t i = (end - start) / 2; i > 0; --i)
				internal::heapify(arr + start, end - start, i - 1, compare);

			for (uint32_t i = end - start; i > 1; --i)
			{
				internal::swap(arr[start], arr[start + i - 1]);

				internal::heapify(arr + start, i - 1, 0, compare);
			}
		}
		else if constexpr (alg == sort_algo::quick)
		{
			if (start >= end)
				return;

			uint32_t pivot = internal::partition(arr, start, end, compare);

			sort<sort_algo::quick>(arr, start, pivot, depth, compare);
			sort<sort_algo::quick>(arr, pivot + 1, end, depth, compare);
		}
		else if (alg == sort_algo::insertion)
		{
			for (uint32_t i {start + 1}; i < end; ++i)
			{
				T        key {static_cast<T&&>(arr[i])};
				uint32_t j {i};

				while (j > start && compare(key, arr[j - 1]))
				{
					arr[j] = static_cast<T&&>(arr[j - 1]);
					--j;
				}

				arr[j] = static_cast<T&&>(key);
			}
		}
		else
		{
			if ((end - start) < 16 /*TODO config ?*/)
				sort<sort_algo::insertion>(arr, start, end, depth, compare);
			else if (depth == 0)
				sort<sort_algo::heap>(arr, start, end, depth, compare);
			else
			{
				uint32_t pivot = internal::partition(arr, start, end, compare);

				sort<sort_algo::intro>(arr, 0, pivot, depth - 1, compare);
				sort<sort_algo::intro>(arr, pivot, end, depth - 1, compare);
			}
		}
	}
}