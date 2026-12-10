#pragma once

#include <stdint.h>

#include "alloc.hh"
#include "array_view.hh"
#include "concepts.hh"
#include "initializer_list.hh"

namespace mc
{
	// There are multiple instance of !is_complete<T> requirements. This is to prevent
	// vector creation being unusable when forward declaring a class, or declaring a
	// vector of T inside T (parent/children relation). This breaks the requirements,
	// because no capabilities are checked, but this is necessary to prevent always
	// defining the class to use the vector.

	template <internal::vector_type T>
	class vector
	{
	public:
		vector() = default;
		vector(uint32_t size)
			requires(!is_complete<T> || default_constructible<T>);
		vector(uint32_t size, T const& val)
			requires(!is_complete<T> || copy_constructible<T>);
		// TODO ctor first last
		vector(std::initializer_list<T> ilist)
			requires(!is_complete<T> || copy_constructible<T>);
		vector(vector const& other)
			requires(!is_complete<T> || copy_constructible<T>);
		// Doesn't need move_constructible<T> since arr_ is moved, not its content
		vector(vector&& other);
		~vector();

		bool     empty() const;
		uint32_t size() const;
		uint32_t capacity() const;
		T*       data() &;
		T const* data() const&;

		operator array_view<T>() const&;
		operator mut_array_view<T>() &;

		array_view<T>     to_view() const&;
		mut_array_view<T> to_view() &;

		T&       operator[](uint32_t idx) &;
		T const& operator[](uint32_t idx) const&;
		T&       front() &;
		T const& front() const&;
		T&       back() &;
		T const& back() const&;

		void clear();
		void reserve(uint32_t cap);
		void fit();

		vector& operator=(vector const& other)
			requires(!is_complete<T> || copy_constructible<T>);
		// Doesn't need move_constructible<T> since arr_ is moved, not its content
		vector& operator=(vector&& other);

		void resize(uint32_t size)
			requires default_constructible<T>;
		void resize(uint32_t size, T const& val)
			requires copy_constructible<T>;

		template <typename... Args>
		T& emplace_back(Args&&... args)
			requires constructible_from<T, Args...>;
		void pop_back();

		template <typename... Args>
		uint32_t emplace(uint32_t idx, Args&&... args)
			requires constructible_from<T, Args...>;

		uint32_t insert(uint32_t idx, T const& val, uint32_t count = 1)
			requires copy_constructible<T> && copy_assignable<T>;
		uint32_t insert(uint32_t idx, T&& val)
			requires move_constructible<T> && move_assignable<T>;
		uint32_t insert(uint32_t idx, std::initializer_list<T> ilist)
			requires copy_constructible<T> && copy_assignable<T>;
		// TODO Insert first last

		void swap(uint32_t idx1, uint32_t idx2)
			requires move_constructible<T> && move_assignable<T>;

		uint32_t erase(uint32_t idx, uint32_t count = 1)
			requires move_assignable<T>;
		void swap_pop_back(uint32_t idx)
			requires move_assignable<T>;

		// Delete const rvalue version of these functions, to prevent implicit conversion
		// from rvalue to const lvalue
		T const*          data() const&& = delete;
						  operator array_view<T>() const&& = delete;
						  operator mut_array_view<T>() && = delete;
		array_view<T>     to_view() const&& = delete;
		mut_array_view<T> to_view() && = delete;
		T const&          operator[](uint32_t idx) const&& = delete;
		T const&          front() const&& = delete;
		T const&          back() const&& = delete;

	private:
		void realloc(uint32_t cap);

		T*       arr_ {nullptr};
		uint32_t size_ {0};
		uint32_t cap_ {0};
	};
}

namespace mc
{
	template <internal::vector_type T>
	vector<T>::vector(uint32_t size)
		requires(!is_complete<T> || default_constructible<T>)
	: size_ {size}
	, cap_ {size}
	{
		arr_ = reinterpret_cast<T*>(alloc(sizeof(T) * cap_, alignof(T)));
		for (uint32_t i {0}; i < size_; ++i)
			new (arr_ + i) T;
	}

	template <internal::vector_type T>
	vector<T>::vector(uint32_t size, T const& val)
		requires(!is_complete<T> || copy_constructible<T>)
	: size_ {size}
	, cap_ {size}
	{
		arr_ = reinterpret_cast<T*>(alloc(sizeof(T) * cap_, alignof(T)));
		for (uint32_t i {0}; i < size_; ++i)
			new (arr_ + i) T(val);
	}

	template <internal::vector_type T>
	vector<T>::vector(std::initializer_list<T> ilist)
		requires(!is_complete<T> || copy_constructible<T>)
	: size_ {static_cast<uint32_t>(ilist.size())}
	, cap_ {static_cast<uint32_t>(ilist.size())}
	{
		arr_ = reinterpret_cast<T*>(alloc(sizeof(T) * cap_, alignof(T)));
		for (uint32_t i {0}; i < size_; ++i)
			new (arr_ + i) T(ilist.begin()[i]);
	}

	template <internal::vector_type T>
	vector<T>::vector(vector const& other)
		requires(!is_complete<T> || copy_constructible<T>)
	: size_ {other.size_}
	, cap_ {other.cap_}
	{
		arr_ = reinterpret_cast<T*>(alloc(sizeof(T) * cap_, alignof(T)));
		for (uint32_t i {0}; i < size_; ++i)
			new (arr_ + i) T(other.arr_[i]);
	}

	template <internal::vector_type T>
	vector<T>::vector(vector&& other)
	: arr_ {other.arr_}
	, size_ {other.size_}
	, cap_ {other.cap_}
	{
		other.arr_ = nullptr;
		other.size_ = 0;
		other.cap_ = 0;
	}

	template <internal::vector_type T>
	vector<T>::~vector()
	{
		for (uint32_t i {0}; i < size_; ++i)
			arr_[i].~T();

		if (arr_)
			free(arr_, cap_, alignof(T));
	}

	template <internal::vector_type T>
	bool vector<T>::empty() const
	{
		return size_ == 0;
	}

	template <internal::vector_type T>
	uint32_t vector<T>::size() const
	{
		return size_;
	}

	template <internal::vector_type T>
	uint32_t vector<T>::capacity() const
	{
		return cap_;
	}

	template <internal::vector_type T>
	T* vector<T>::data() &
	{
		return arr_;
	}

	template <internal::vector_type T>
	T const* vector<T>::data() const&
	{
		return arr_;
	}

	template <internal::vector_type T>
	vector<T>::operator array_view<T>() const&
	{
		return {arr_, size_};
	}

	template <internal::vector_type T>
	vector<T>::operator mut_array_view<T>() &
	{
		return {arr_, size_};
	}

	template <internal::vector_type T>
	array_view<T> vector<T>::to_view() const&
	{
		return {arr_, size_};
	}

	template <internal::vector_type T>
	mut_array_view<T> vector<T>::to_view() &
	{
		return {arr_, size_};
	}

	template <internal::vector_type T>
	T& vector<T>::operator[](uint32_t idx) &
	{
		return arr_[idx];
	}

	template <internal::vector_type T>
	T const& vector<T>::operator[](uint32_t idx) const&
	{
		return arr_[idx];
	}

	template <internal::vector_type T>
	T& vector<T>::front() &
	{
		return arr_[0];
	}

	template <internal::vector_type T>
	T const& vector<T>::front() const&
	{
		return arr_[0];
	}

	template <internal::vector_type T>
	T& vector<T>::back() &
	{
		return arr_[size_ - 1];
	}

	template <internal::vector_type T>
	T const& vector<T>::back() const&
	{
		return arr_[size_ - 1];
	}

	template <internal::vector_type T>
	void vector<T>::clear()
	{
		for (uint32_t i {0}; i < size_; ++i)
			arr_[i].~T();

		size_ = 0;
	}

	template <internal::vector_type T>
	void vector<T>::reserve(uint32_t cap)
	{
		if (cap > cap_)
			realloc(cap);
	}

	template <internal::vector_type T>
	void vector<T>::fit()
	{
		if (cap_ > size_)
			realloc(size_);
	}

	template <internal::vector_type T>
	vector<T>& vector<T>::operator=(vector const& other)
		requires(!is_complete<T> || copy_constructible<T>)
	{
		for (uint32_t i {0}; i < size_; ++i)
			arr_[i].~T();

		if (arr_)
			free(arr_, cap_, alignof(T));

		size_ = other.size_;
		cap_ = other.cap_;
		arr_ = reinterpret_cast<T*>(alloc(sizeof(T) * cap_, alignof(T)));
		for (uint32_t i {0}; i < size_; ++i)
			new (arr_ + i) T(other.arr_[i]);

		return *this;
	}

	template <internal::vector_type T>
	vector<T>& vector<T>::operator=(vector&& other)
	{
		for (uint32_t i {0}; i < size_; ++i)
			arr_[i].~T();

		if (arr_)
			free(arr_, cap_, alignof(T));

		arr_ = other.arr_;
		size_ = other.size_;
		cap_ = other.cap_;

		other.arr_ = nullptr;
		other.size_ = 0;
		other.cap_ = 0;

		return *this;
	}

	template <internal::vector_type T>
	void vector<T>::resize(uint32_t size)
		requires default_constructible<T>
	{
		if (size > size_)
		{
			if (size > cap_)
			{
				if (!cap_)
					realloc(size);
				else
				{
					uint32_t new_cap = cap_;
					while (new_cap < size)
						new_cap *= 2;

					realloc(new_cap);
				}
			}

			for (uint32_t i {size_}; i < size; ++i)
				new (arr_ + i) T;
		}
		else
		{
			for (uint32_t i {size_ + 1}; i > size; --i)
				arr_[i - 1].~T();
		}

		size_ = size;
	}

	template <internal::vector_type T>
	void vector<T>::resize(uint32_t size, T const& val)
		requires copy_constructible<T>
	{
		if (size > size_)
		{
			if (size > cap_)
			{
				if (!cap_)
					realloc(size);
				else
				{
					uint32_t new_cap = cap_;
					while (new_cap < size)
						new_cap *= 2;

					realloc(new_cap);
				}
			}

			for (uint32_t i {size_}; i < size; ++i)
				new (arr_ + i) T(val);
		}
		else
		{
			for (uint32_t i {size_ + 1}; i > size; --i)
				arr_[i - 1].~T();
		}

		size_ = size;
	}

	template <internal::vector_type T>
	template <typename... Args>
	T& vector<T>::emplace_back(Args&&... args)
		requires constructible_from<T, Args...>
	{
		if (size_ + 1 > cap_)
		{
			if (!cap_)
				realloc(1);
			else
				realloc(cap_ * 2);
		}

		new (arr_ + size_) T(static_cast<Args&&>(args)...);
		++size_;

		return arr_[size_ - 1];
	}

	template <internal::vector_type T>
	void vector<T>::pop_back()
	{
		arr_[size_ - 1].~T();
		--size_;
	}

	template <internal::vector_type T>
	template <typename... Args>
	uint32_t vector<T>::emplace(uint32_t idx, Args&&... args)
		requires constructible_from<T, Args...>
	{
		bool realloc = size_ + 1 > cap_;
		if (realloc)
		{
			uint32_t new_cap = 0;
			if (!cap_)
				new_cap = 1;
			else
				new_cap = cap_ * 2;

			T* new_arr = reinterpret_cast<T*>(alloc(sizeof(T) * new_cap, alignof(T)));

			if constexpr (move_constructible<T>)
			{
				for (uint32_t i {0}; i < idx; ++i)
				{
					new (new_arr + i) T(static_cast<T&&>(arr_[i]));
					arr_[i].~T();
				}

				for (uint32_t i {idx + 1}; i < size_ + 1; ++i)
				{
					new (new_arr + i) T(static_cast<T&&>(arr_[i - 1]));
					arr_[i - 1].~T();
				}
			}
			else
			{
				for (uint32_t i {0}; i < idx; ++i)
				{
					new (new_arr + i) T(arr_[i]);
					arr_[i].~T();
				}

				for (uint32_t i {idx + 1}; i < size_ + 1; ++i)
				{
					new (new_arr + i) T(arr_[i - 1]);
					arr_[i - 1].~T();
				}
			}

			free(arr_, sizeof(T) * cap_, alignof(T));
			cap_ = new_cap;
			arr_ = new_arr;
		}

		if (idx == size_)
		{
			new (arr_ + idx) T(static_cast<Args&&>(args)...);
		}
		else
		{
			if (!realloc)
			{
				if constexpr (move_constructible<T>)
					new (arr_ + size_) T(static_cast<T&&>(arr_[size_ - 1]));
				else
					new (arr_ + size_) T(arr_[size_ - 1]);

				for (uint32_t i {size_ - 1}; i > idx; --i)
				{
					if constexpr (move_assignable<T>)
						arr_[i] = static_cast<T&&>(arr_[i - 1]);
					else
					{
						arr_[i] = arr_[i - 1];
						arr_[i - 1].~T();
					}
				}

				if constexpr (move_assignable<T>)
					arr_[idx].~T();
			}
			new (arr_ + idx) T(static_cast<Args&&>(args)...);
		}
		++size_;
		return idx;
	}

	template <internal::vector_type T>
	uint32_t vector<T>::insert(uint32_t idx, T const& val, uint32_t count)
		requires copy_constructible<T> && copy_assignable<T>
	{
		bool realloc = size_ + count > cap_;
		if (size_ + count > cap_)
		{
			uint32_t new_cap = 0;
			if (!cap_)
				new_cap = count;
			else
			{
				new_cap = cap_;
				while (new_cap < size_ + count)
					new_cap *= 2;
			}

			T* new_arr = reinterpret_cast<T*>(alloc(sizeof(T) * new_cap, alignof(T)));

			if constexpr (move_constructible<T>)
			{
				for (uint32_t i {0}; i < idx; ++i)
				{
					new (new_arr + i) T(static_cast<T&&>(arr_[i]));
					arr_[i].~T();
				}

				for (uint32_t i {idx + count}; i < size_ + count; ++i)
				{
					new (new_arr + i) T(static_cast<T&&>(arr_[i - count]));
					arr_[i - count].~T();
				}
			}
			else
			{
				for (uint32_t i {0}; i < idx; ++i)
				{
					new (new_arr + i) T(arr_[i]);
					arr_[i].~T();
				}

				for (uint32_t i {idx + count}; i < size_ + count; ++i)
				{
					new (new_arr + i) T(arr_[i - count]);
					arr_[i - count].~T();
				}
			}

			free(arr_, sizeof(T) * cap_, alignof(T));
			cap_ = new_cap;
			arr_ = new_arr;
		}

		if (idx == size_)
		{
			for (uint32_t i {idx}; i < idx + count; ++i)
				new (arr_ + i) T(val);
		}
		else
		{
			if (!realloc)
			{
				for (uint32_t i {size_}; i > size_ - count; --i)
					if constexpr (move_constructible<T>)
						new (arr_ + i - 1 + count) T(static_cast<T&&>(arr_[i - 1]));
					else
						new (arr_ + i - 1 + count) T(arr_[i - 1]);

				for (uint32_t i {size_ - count}; i > idx; --i)
				{
					if constexpr (move_assignable<T>)
						arr_[i - 1 + count] = static_cast<T&&>(arr_[i - 1]);
					else
					{
						arr_[i - 1 + count] = arr_[i - 1];
						arr_[i - 1].~T();
					}
				}
			}

			for (uint32_t i {idx}; i < idx + count; ++i)
				arr_[i] = val;
		}

		size_ += count;

		return idx;
	}

	template <internal::vector_type T>
	uint32_t vector<T>::insert(uint32_t idx, T&& val)
		requires move_constructible<T> && move_assignable<T>
	{
		bool realloc = size_ + 1 > cap_;
		if (realloc)
		{
			uint32_t new_cap = 0;
			if (!cap_)
				new_cap = 1;
			else
				new_cap = cap_ * 2;

			T* new_arr = reinterpret_cast<T*>(alloc(sizeof(T) * new_cap, alignof(T)));

			if constexpr (move_constructible<T>)
			{
				for (uint32_t i {0}; i < idx; ++i)
				{
					new (new_arr + i) T(static_cast<T&&>(arr_[i]));
					arr_[i].~T();
				}

				for (uint32_t i {idx + 1}; i < size_ + 1; ++i)
				{
					new (new_arr + i) T(static_cast<T&&>(arr_[i - 1]));
					arr_[i - 1].~T();
				}
			}
			else
			{
				for (uint32_t i {0}; i < idx; ++i)
				{
					new (new_arr + i) T(arr_[i]);
					arr_[i].~T();
				}

				for (uint32_t i {idx + 1}; i < size_ + 1; ++i)
				{
					new (new_arr + i) T(arr_[i - 1]);
					arr_[i - 1].~T();
				}
			}

			free(arr_, sizeof(T) * cap_, alignof(T));
			cap_ = new_cap;
			arr_ = new_arr;
		}

		if (idx == size_)
		{
			new (arr_ + size_) T(static_cast<T&&>(val));
		}
		else
		{
			if (!realloc)
			{
				if constexpr (move_constructible<T>)
					new (arr_ + size_) T(static_cast<T&&>(arr_[size_ - 1]));
				else
					new (arr_ + size_) T(arr_[size_ - 1]);

				for (uint32_t i {size_ - 1}; i > idx; --i)
					arr_[i] = static_cast<T&&>(arr_[i - 1]);
			}

			arr_[idx] = static_cast<T&&>(val);
		}

		++size_;
		return idx;
	}

	template <internal::vector_type T>
	uint32_t vector<T>::insert(uint32_t idx, std::initializer_list<T> ilist)
		requires copy_constructible<T> && copy_assignable<T>
	{
		bool realloc = size_ + ilist.size() > cap_;
		if (realloc)
		{
			uint32_t new_cap = 0;
			if (!cap_)
				new_cap = ilist.size();
			else
			{
				new_cap = cap_;
				while (new_cap < size_ + ilist.size())
					new_cap *= 2;
			}

			T* new_arr = reinterpret_cast<T*>(alloc(sizeof(T) * new_cap, alignof(T)));

			if constexpr (move_constructible<T>)
			{
				for (uint32_t i {0}; i < idx; ++i)
				{
					new (new_arr + i) T(static_cast<T&&>(arr_[i]));
					arr_[i].~T();
				}

				for (uint32_t i {idx + static_cast<uint32_t>(ilist.size())};
				     i < size_ + ilist.size(); ++i)
				{
					new (new_arr + i) T(static_cast<T&&>(arr_[i - ilist.size()]));
					arr_[i - ilist.size()].~T();
				}
			}
			else
			{
				for (uint32_t i {0}; i < idx; ++i)
				{
					new (new_arr + i) T(arr_[i]);
					arr_[i].~T();
				}

				for (uint32_t i {idx + static_cast<uint32_t>(ilist.size())};
				     i < size_ + ilist.size(); ++i)
				{
					new (new_arr + i) T(arr_[i - ilist.size()]);
					arr_[i - ilist.size()].~T();
				}
			}

			free(arr_, sizeof(T) * cap_, alignof(T));
			cap_ = new_cap;
			arr_ = new_arr;
		}

		if (idx == size_)
		{
			T const* it = ilist.begin();
			for (uint32_t i {idx}; i < idx + ilist.size(); ++i)
			{
				new (arr_ + i) T(*it);
				++it;
			}
		}
		else
		{
			if (!realloc)
			{
				for (uint32_t i {size_}; i > size_ - ilist.size(); --i)
					if constexpr (move_constructible<T>)
						new (arr_ + i - 1 + ilist.size())
							T(static_cast<T&&>(arr_[i - 1]));
					else
						new (arr_ + i - 1 + ilist.size()) T(arr_[i - 1]);

				for (uint32_t i {size_ - static_cast<uint32_t>(ilist.size())}; i > idx;
				     --i)
				{
					if constexpr (move_assignable<T>)
						arr_[i - 1 + ilist.size()] = static_cast<T&&>(arr_[i - 1]);
					else
					{
						arr_[i - 1 + ilist.size()] = arr_[i - 1];
						arr_[i - 1].~T();
					}
				}
			}

			T const* it = ilist.begin();
			for (uint32_t i {idx}; i < idx + ilist.size(); ++i)
			{
				arr_[i] = *it;
				++it;
			}
		}

		size_ += ilist.size();
		return idx;
	}

	template <internal::vector_type T>
	void vector<T>::swap(uint32_t idx1, uint32_t idx2)
		requires move_constructible<T> && move_assignable<T>
	{
		T tmp {static_cast<T&&>(arr_[idx1])};
		arr_[idx1] = static_cast<T&&>(arr_[idx2]);
		arr_[idx2] = static_cast<T&&>(tmp);
	}

	template <internal::vector_type T>
	uint32_t vector<T>::erase(uint32_t idx, uint32_t count)
		requires move_assignable<T>
	{
		for (uint32_t i {idx}; i < size_ - count; ++i)
			arr_[i] = static_cast<T&&>(arr_[i + count]);

		for (uint32_t i {size_ - count}; i < size_; ++i)
			arr_[i].~T();

		size_ -= count;
		return idx;
	}

	template <internal::vector_type T>
	void vector<T>::swap_pop_back(uint32_t idx)
		requires move_assignable<T>
	{
		if (idx != size_ - 1)
			arr_[idx] = static_cast<T&&>(arr_[size_ - 1]);
		pop_back();
	}

	template <internal::vector_type T>
	void vector<T>::realloc(uint32_t cap)
	{
		T* new_arr = reinterpret_cast<T*>(alloc(sizeof(T) * cap, alignof(T)));
		if constexpr (move_constructible<T>)
		{
			for (uint32_t i {0}; i < size_; ++i)
			{
				new (new_arr + i) T(static_cast<T&&>(arr_[i]));
				arr_[i].~T();
			}
		}
		else
		{
			for (uint32_t i {0}; i < size_; ++i)
			{
				new (new_arr + i) T(arr_[i]);
				arr_[i].~T();
			}
		}

		free(arr_, sizeof(T) * cap_, alignof(T));
		cap_ = cap;
		arr_ = new_arr;
	}
} // namespace mc