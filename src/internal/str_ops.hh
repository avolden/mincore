#pragma once

#include <stdint.h>

namespace mc::internal::str_ops
{
	int32_t compare(char const* str1, uint32_t len1, char const* str2, uint32_t len2);

	bool starts_with(char const* str1, char c, uint32_t len2);
	bool starts_with(char const* str1, char const* str2, uint32_t len2);

	bool ends_with(char const* str1, uint32_t len1, char c, uint32_t len2);
	bool ends_with(char const* str1, uint32_t len1, char const* str2, uint32_t len2);

	bool contains(char const* str1, uint32_t len1, char c, uint32_t len2);
	bool contains(char const* str1, uint32_t len1, char const* str2, uint32_t len2);

	uint32_t find(char const* str1, uint32_t len1, uint32_t pos1, char c, uint32_t len2);
	uint32_t find(char const* str1, uint32_t len1, uint32_t pos1, char const* str2,
	              uint32_t len2);
	uint32_t rfind(char const* str1, uint32_t pos1, char c, uint32_t len2);
	uint32_t rfind(char const* str1, uint32_t pos1, char const* str2, uint32_t len2);

	bool equal(char const* str1, uint32_t len1, char const* str2, uint32_t len2);
}