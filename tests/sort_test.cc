#include "unit.hh"

#include <cmath>
#include <stdint.h>

#include <sort.hh>
#include <vector.hh>

GROUP(sort)
{
	namespace
	{
		constexpr int sorted_arr_int[] {11, 12, 22, 25, 34, 64, 90};
		constexpr int sorted_arr_int_partial[] {34, 11, 12, 22, 25, 64, 90};
		constexpr int sorted_arr_int_desc[] {90, 64, 34, 25, 22, 12, 11};

		struct movable_data
		{
			int val;

			bool operator==(movable_data const& other) const
			{
				return val == other.val;
			}

			bool operator<(movable_data const& other) const
			{
				return val < other.val;
			}
		};

		constexpr movable_data sorted_arr_struct[] {{11}, {12}, {22}, {25},
		                                            {34}, {64}, {90}};
		constexpr movable_data sorted_arr_struct_desc[] {{90}, {64}, {34}, {25},
		                                                 {22}, {12}, {11}};

		bool compare_int_desc(int& a, int& b)
		{
			return a > b;
		}

		bool compare_struct_desc(movable_data& a, movable_data& b)
		{
			return a.val > b.val;
		}
	}

	TEST(heap)
	{
		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::heap>(arr);
			mc::sort<mc::sort_algo::heap>(vec);

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int[i]);
				CHECK_EQ(vec[i], sorted_arr_int[i]);
			}
		}

		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::heap>(arr, {compare_int_desc});
			mc::sort<mc::sort_algo::heap>(vec, {compare_int_desc});

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int_desc[i]);
				CHECK_EQ(vec[i], sorted_arr_int_desc[i]);
			}
		}

		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::heap>(
				arr, 1, vec.size() - 1, 0,
				mc::function_ref(mc::internal::default_compare<int>));
			mc::sort<mc::sort_algo::heap>(
				vec.data(), 1, vec.size() - 1, 0,
				mc::function_ref(mc::internal::default_compare<int>));

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int_partial[i]);
				CHECK_EQ(vec[i], sorted_arr_int_partial[i]);
			}
		}

		{
			movable_data             arr[] {{34}, {25}, {12}, {64}, {22}, {11}, {90}};
			mc::vector<movable_data> vec {{34}, {25}, {12}, {64}, {22}, {11}, {90}};

			mc::sort<mc::sort_algo::heap>(arr);
			mc::sort<mc::sort_algo::heap>(vec);

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_struct[i]);
				CHECK_EQ(vec[i], sorted_arr_struct[i]);
			}
		}

		{
			movable_data             arr[] {{34}, {25}, {12}, {64}, {22}, {11}, {90}};
			mc::vector<movable_data> vec {{34}, {25}, {12}, {64}, {22}, {11}, {90}};

			mc::sort<mc::sort_algo::heap>(arr, {compare_struct_desc});
			mc::sort<mc::sort_algo::heap>(vec, {compare_struct_desc});

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_struct_desc[i]);
				CHECK_EQ(vec[i], sorted_arr_struct_desc[i]);
			}
		}
	}

	TEST(quick)
	{
		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::quick>(arr);
			mc::sort<mc::sort_algo::quick>(vec);

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int[i]);
				CHECK_EQ(vec[i], sorted_arr_int[i]);
			}
		}

		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::quick>(arr, {compare_int_desc});
			mc::sort<mc::sort_algo::quick>(vec, {compare_int_desc});

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int_desc[i]);
				CHECK_EQ(vec[i], sorted_arr_int_desc[i]);
			}
		}

		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::quick>(
				arr, 1, vec.size() - 1, 0,
				mc::function_ref(mc::internal::default_compare<int>));
			mc::sort<mc::sort_algo::quick>(
				vec.data(), 1, vec.size() - 1, 0,
				mc::function_ref(mc::internal::default_compare<int>));

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int_partial[i]);
				CHECK_EQ(vec[i], sorted_arr_int_partial[i]);
			}
		}

		{
			movable_data             arr[] {{34}, {25}, {12}, {64}, {22}, {11}, {90}};
			mc::vector<movable_data> vec {{34}, {25}, {12}, {64}, {22}, {11}, {90}};

			mc::sort<mc::sort_algo::quick>(arr);
			mc::sort<mc::sort_algo::quick>(vec);

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_struct[i]);
				CHECK_EQ(vec[i], sorted_arr_struct[i]);
			}
		}

		{
			movable_data             arr[] {{34}, {25}, {12}, {64}, {22}, {11}, {90}};
			mc::vector<movable_data> vec {{34}, {25}, {12}, {64}, {22}, {11}, {90}};

			mc::sort<mc::sort_algo::quick>(arr, {compare_struct_desc});
			mc::sort<mc::sort_algo::quick>(vec, {compare_struct_desc});

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_struct_desc[i]);
				CHECK_EQ(vec[i], sorted_arr_struct_desc[i]);
			}
		}
	}

	TEST(insertion)
	{
		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::insertion>(arr);
			mc::sort<mc::sort_algo::insertion>(vec);

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int[i]);
				CHECK_EQ(vec[i], sorted_arr_int[i]);
			}
		}

		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::insertion>(arr, {compare_int_desc});
			mc::sort<mc::sort_algo::insertion>(vec, {compare_int_desc});

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int_desc[i]);
				CHECK_EQ(vec[i], sorted_arr_int_desc[i]);
			}
		}

		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::insertion>(
				arr, 1, vec.size() - 1, 0,
				mc::function_ref(mc::internal::default_compare<int>));
			mc::sort<mc::sort_algo::insertion>(
				vec.data(), 1, vec.size() - 1, 0,
				mc::function_ref(mc::internal::default_compare<int>));

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int_partial[i]);
				CHECK_EQ(vec[i], sorted_arr_int_partial[i]);
			}
		}

		{
			movable_data             arr[] {{34}, {25}, {12}, {64}, {22}, {11}, {90}};
			mc::vector<movable_data> vec {{34}, {25}, {12}, {64}, {22}, {11}, {90}};

			mc::sort<mc::sort_algo::insertion>(arr);
			mc::sort<mc::sort_algo::insertion>(vec);

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_struct[i]);
				CHECK_EQ(vec[i], sorted_arr_struct[i]);
			}
		}

		{
			movable_data             arr[] {{34}, {25}, {12}, {64}, {22}, {11}, {90}};
			mc::vector<movable_data> vec {{34}, {25}, {12}, {64}, {22}, {11}, {90}};

			mc::sort<mc::sort_algo::insertion>(arr, {compare_struct_desc});
			mc::sort<mc::sort_algo::insertion>(vec, {compare_struct_desc});

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_struct_desc[i]);
				CHECK_EQ(vec[i], sorted_arr_struct_desc[i]);
			}
		}
	}

	TEST(intro)
	{
		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::intro>(arr);
			mc::sort<mc::sort_algo::intro>(vec);

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int[i]);
				CHECK_EQ(vec[i], sorted_arr_int[i]);
			}
		}

		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			mc::sort<mc::sort_algo::intro>(arr, {compare_int_desc});
			mc::sort<mc::sort_algo::intro>(vec, {compare_int_desc});

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int_desc[i]);
				CHECK_EQ(vec[i], sorted_arr_int_desc[i]);
			}
		}

		{
			int             arr[] {34, 25, 12, 64, 22, 11, 90};
			mc::vector<int> vec {34, 25, 12, 64, 22, 11, 90};

			uint32_t depth = log2(vec.size() - 2);

			mc::sort<mc::sort_algo::intro>(
				arr, 1, vec.size() - 1, depth,
				mc::function_ref(mc::internal::default_compare<int>));
			mc::sort<mc::sort_algo::intro>(
				vec.data(), 1, vec.size() - 1, depth,
				mc::function_ref(mc::internal::default_compare<int>));

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_int_partial[i]);
				CHECK_EQ(vec[i], sorted_arr_int_partial[i]);
			}
		}

		{
			movable_data             arr[] {{34}, {25}, {12}, {64}, {22}, {11}, {90}};
			mc::vector<movable_data> vec {{34}, {25}, {12}, {64}, {22}, {11}, {90}};

			mc::sort<mc::sort_algo::intro>(arr);
			mc::sort<mc::sort_algo::intro>(vec);

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_struct[i]);
				CHECK_EQ(vec[i], sorted_arr_struct[i]);
			}
		}

		{
			movable_data             arr[] {{34}, {25}, {12}, {64}, {22}, {11}, {90}};
			mc::vector<movable_data> vec {{34}, {25}, {12}, {64}, {22}, {11}, {90}};

			mc::sort<mc::sort_algo::intro>(arr, {compare_struct_desc});
			mc::sort<mc::sort_algo::intro>(vec, {compare_struct_desc});

			for (uint32_t i {0}; i < vec.size(); ++i)
			{
				CHECK_EQ(arr[i], sorted_arr_struct_desc[i]);
				CHECK_EQ(vec[i], sorted_arr_struct_desc[i]);
			}
		}
	}
}
