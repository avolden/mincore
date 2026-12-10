#include "string_view.hh"
#include "internal/str_ops.hh"

#include <string.h>

namespace mc
{
	string_view::string_view(mut_string_view const& other)
	: str_ {other.str_}
	, len_ {other.len_}
	{}

	string_view::string_view(char const* str, uint32_t size)
	: str_ {str}
	{
		if (size == UINT32_MAX)
			len_ = strlen(str);
		else
			len_ = size;
	}

	bool string_view::empty() const
	{
		return len_ == 0;
	}

	uint32_t string_view::size() const
	{
		return len_;
	}

	char const* string_view::data() const
	{
		return str_;
	}

	char string_view::operator[](uint32_t idx) const
	{
		return str_[idx];
	}

	char string_view::front() const
	{
		return str_[0];
	}

	char string_view::back() const
	{
		return str_[len_ - 1];
	}

	void string_view::remove_prefix(uint32_t size)
	{
		str_ += size;
		len_ -= size;
	}

	void string_view::remove_suffix(uint32_t size)
	{
		len_ -= size;
	}

	string_view string_view::substr(uint32_t idx, uint32_t size) const
	{
		return {str_ + idx, size};
	}

	int32_t string_view::compare(string_view str) const
	{
		return internal::str_ops::compare(str_, len_, str.str_, str.len_);
	}

	bool string_view::starts_with(string_view str) const
	{
		return internal::str_ops::starts_with(str_, str.str_, str.len_);
	}

	bool string_view::starts_with(char c) const
	{
		return internal::str_ops::starts_with(str_, c, 1);
	}

	bool string_view::ends_with(string_view str) const
	{
		return internal::str_ops::ends_with(str_, len_, str.str_, str.len_);
	}

	bool string_view::ends_with(char c) const
	{
		return internal::str_ops::ends_with(str_, len_, c, 1);
	}

	bool string_view::contains(string_view str) const
	{
		return internal::str_ops::contains(str_, len_, str.str_, str.len_);
	}

	bool string_view::contains(char c) const
	{
		return internal::str_ops::contains(str_, len_, c, 1);
	}

	uint32_t string_view::find(string_view str, uint32_t pos) const
	{
		return internal::str_ops::find(str_, len_, pos, str.str_, str.len_);
	}

	uint32_t string_view::find(char c, uint32_t pos) const
	{
		return internal::str_ops::find(str_, len_, pos, c, 1);
	}

	uint32_t string_view::rfind(string_view str, uint32_t pos) const
	{
		if (pos == UINT32_MAX)
			pos = len_;

		return internal::str_ops::rfind(str_, pos, str.str_, str.len_);
	}

	uint32_t string_view::rfind(char c, uint32_t pos) const
	{
		if (pos == UINT32_MAX)
			pos = len_;

		return internal::str_ops::rfind(str_, pos, c, 1);
	}

	bool string_view::operator==(string_view str) const
	{
		return internal::str_ops::equal(str_, len_, str.str_, str.len_);
	}

	std::strong_ordering string_view::operator<=>(string_view str) const
	{
		if (this == &str)
			return std::strong_ordering::equal;

		int32_t res = compare(str);

		if (res > 0)
			return std::strong_ordering::greater;
		else if (res < 0)
			return std::strong_ordering::less;
		else
			return std::strong_ordering::equivalent;
	}

	mut_string_view::mut_string_view(char* str, uint32_t size)
	: str_ {str}
	{
		if (size == UINT32_MAX)
			len_ = strlen(str);
		else
			len_ = size;
	}

	bool mut_string_view::empty() const
	{
		return len_ == 0;
	}

	uint32_t mut_string_view::size() const
	{
		return len_;
	}

	char* mut_string_view::data() const
	{
		return str_;
	}

	char& mut_string_view::operator[](uint32_t idx) const
	{
		return str_[idx];
	}

	char& mut_string_view::front() const
	{
		return str_[0];
	}

	char& mut_string_view::back() const
	{
		return str_[len_ - 1];
	}

	void mut_string_view::remove_prefix(uint32_t size)
	{
		str_ += size;
		len_ -= size;
	}

	void mut_string_view::remove_suffix(uint32_t size)
	{
		len_ -= size;
	}

	mut_string_view mut_string_view::substr(uint32_t idx, uint32_t size) const
	{
		return {str_ + idx, size};
	}

	int32_t mut_string_view::compare(string_view str) const
	{
		return internal::str_ops::compare(str_, len_, str.str_, str.len_);
	}

	bool mut_string_view::starts_with(string_view str) const
	{
		return internal::str_ops::starts_with(str_, str.str_, str.len_);
	}

	bool mut_string_view::starts_with(char c) const
	{
		return internal::str_ops::starts_with(str_, c, 1);
	}

	bool mut_string_view::ends_with(string_view str) const
	{
		return internal::str_ops::ends_with(str_, len_, str.str_, str.len_);
	}

	bool mut_string_view::ends_with(char c) const
	{
		return internal::str_ops::ends_with(str_, len_, c, 1);
	}

	bool mut_string_view::contains(string_view str) const
	{
		return internal::str_ops::contains(str_, len_, str.str_, str.len_);
	}

	bool mut_string_view::contains(char c) const
	{
		return internal::str_ops::contains(str_, len_, c, 1);
	}

	uint32_t mut_string_view::find(string_view str, uint32_t pos) const
	{
		return internal::str_ops::find(str_, len_, pos, str.str_, str.len_);
	}

	uint32_t mut_string_view::find(char c, uint32_t pos) const
	{
		return internal::str_ops::find(str_, len_, pos, c, 1);
	}

	uint32_t mut_string_view::rfind(string_view str, uint32_t pos) const
	{
		if (pos == UINT32_MAX)
			pos = len_;

		return internal::str_ops::rfind(str_, pos, str.str_, str.len_);
	}

	uint32_t mut_string_view::rfind(char c, uint32_t pos) const
	{
		if (pos == UINT32_MAX)
			pos = len_;

		return internal::str_ops::rfind(str_, pos, c, 1);
	}

	bool mut_string_view::operator==(string_view str) const
	{
		return internal::str_ops::equal(str_, len_, str.str_, str.len_);
	}

	bool mut_string_view::operator==(mut_string_view str) const
	{
		return internal::str_ops::equal(str_, len_, str.str_, str.len_);
	}

	std::strong_ordering mut_string_view::operator<=>(string_view str) const
	{
		int32_t res = compare(str);

		if (res > 0)
			return std::strong_ordering::greater;
		else if (res < 0)
			return std::strong_ordering::less;
		else
			return std::strong_ordering::equivalent;
	}

	std::strong_ordering mut_string_view::operator<=>(mut_string_view str) const
	{
		int32_t res = compare(str);

		if (res > 0)
			return std::strong_ordering::greater;
		else if (res < 0)
			return std::strong_ordering::less;
		else
			return std::strong_ordering::equivalent;
	}
} // namespace mc