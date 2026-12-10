#include "str_ops.hh"

#include <string.h>

namespace mc::internal::str_ops
{
	int32_t compare(char const* str1, uint32_t len1, char const* str2, uint32_t len2)
	{
		uint32_t len = len1 < len2 ? len1 : len2;
		int32_t  res = strncmp(str1, str2, len);

		if (res == 0)
		{
			if (len1 < len2)
				return -1;
			else if (len1 > len2)
				return 1;
		}

		return res;
	}

	bool starts_with(char const* str1, char c, uint32_t len2)
	{
		for (uint32_t i {0}; i < len2; ++i)
			if (str1[i] != c)
				return false;
		return true;
	}

	bool starts_with(char const* str1, char const* str2, uint32_t len2)
	{
		return strncmp(str1, str2, len2) == 0;
	}

	bool ends_with(char const* str1, uint32_t len1, char c, uint32_t len2)
	{
		for (uint32_t i {len1}; i > len1 - len2; --i)
			if (str1[i - 1] != c)
				return false;
		return true;
	}

	bool ends_with(char const* str1, uint32_t len1, char const* str2, uint32_t len2)
	{
		return strncmp(str1 + len1 - len2, str2, len2) == 0;
	}

	bool contains(char const* str1, uint32_t len1, char c, uint32_t len2)
	{
		uint32_t crt_count {0};
		for (uint32_t i {0}; i < len1; ++i)
		{
			if (str1[i] == c)
			{
				++crt_count;
				if (crt_count == len2)
					return true;
			}
			else
				crt_count = 0;
		}
		return false;
	}

	bool contains(char const* str1, uint32_t len1, char const* str2, uint32_t len2)
	{
		if (len2 > len1 || len2 == 0)
			return false;

		for (uint32_t i {0}, j {0}; i < len1; ++i)
		{
			if (len1 - i < len2 - j)
				return false;

			if (str1[i] == str2[j])
			{
				++j;
				if (j == len2)
					return true;
			}
			else
				j = 0;
		}
		return false;
	}

	uint32_t find(char const* str1, uint32_t len1, uint32_t pos1, char c, uint32_t len2)
	{
		uint32_t crt_count {0};
		for (uint32_t i {pos1}; i < len1; ++i)
		{
			if (str1[i] == c)
			{
				++crt_count;
				if (crt_count == len2)
					return i - (crt_count - 1);
			}
		}
		return UINT32_MAX;
	}

	uint32_t find(char const* str1, uint32_t len1, uint32_t pos1, char const* str2,
	              uint32_t len2)
	{
		if (len2 > len1 - pos1 || len2 == 0)
			return UINT32_MAX;

		uint32_t max_len {len1 - len2 + 1};
		char     first_char {str2[0]};

		while (pos1 < max_len)
		{
			while ((str1[pos1] != first_char) && (pos1 < max_len))
				++pos1;

			uint32_t j {1}, k {pos1 + 1};
			while (str1[k] == str2[j])
			{
				++j;
				++k;

				if (k == pos1 + len2)
					return pos1;

				if (k == len1)
					return UINT32_MAX;
			}

			++pos1;
		}

		return UINT32_MAX;
	}

	uint32_t rfind(char const* str1, uint32_t pos1, char c, uint32_t len2)
	{
		uint32_t crt_count {0};
		for (uint32_t i {pos1 + 1}; i > 0; --i)
		{
			if (str1[i - 1] == c)
			{
				++crt_count;
				if (crt_count == len2)
					return i - crt_count;
			}
		}
		return UINT32_MAX;
	}

	uint32_t rfind(char const* str1, uint32_t pos1, char const* str2, uint32_t len2)
	{
		if (len2 + 1 > pos1 || len2 == 0)
			return UINT32_MAX;

		char first_char {str2[len2 - 1]};

		while (pos1 > 0)
		{
			while ((pos1 > 0) && (str1[pos1 - 1] != first_char))
				--pos1;

			if (pos1 == 0)
				return UINT32_MAX;

			uint32_t j {len2 - 1}, k {pos1 - 1};
			while (str1[k - 1] == str2[j - 1])
			{
				--j;
				--k;

				if (k == pos1 - len2)
					return k;

				if (k == 0)
					return UINT32_MAX;
			}

			--pos1;
		}
		return UINT32_MAX;
	}

	bool equal(char const* str1, uint32_t len1, char const* str2, uint32_t len2)
	{
		if (len1 != len2)
			return false;

		return strncmp(str1, str2, len1) == 0;
	}
}