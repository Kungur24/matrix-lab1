#pragma once
#include "List.h"
#include <stdexcept>
#include <utility>
#include <type_traits>

template <typename T>
class ArrayList : public List<T>
{
private:
    T* data_;
    std::size_t size_;
    std::size_t capacity_;

    void reallocate(std::size_t newCapacity)
    {
        T* newData = new T[newCapacity];
        for (std::size_t i = 0; i < size_&& i < newCapacity; ++i)
        {
            newData[i] = std::move(data_[i]);
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

public:
    ArrayList() : data_(nullptr), size_(0), capacity_(0) {}

    explicit ArrayList(std::size_t initialCapacity)
        : data_(initialCapacity > 0 ? new T[initialCapacity] : nullptr),
        size_(0),
        capacity_(initialCapacity) {
    }

    ArrayList(const ArrayList& other)
        : data_(other.capacity_ > 0 ? new T[other.capacity_] : nullptr),
        size_(other.size_),
        capacity_(other.capacity_)
    {
        if constexpr (std::is_copy_assignable_v<T>)
        {
            for (std::size_t i = 0; i < size_; ++i)
                data_[i] = other.data_[i];
        }
    }

    ArrayList& operator=(const ArrayList& other)
    {
        if (this != &other)
        {
            delete[] data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            data_ = capacity_ > 0 ? new T[capacity_] : nullptr;
            if constexpr (std::is_copy_assignable_v<T>)
            {
                for (std::size_t i = 0; i < size_; ++i)
                    data_[i] = other.data_[i];
            }
        }
        return *this;
    }

    ArrayList(ArrayList&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    ArrayList& operator=(ArrayList&& other) noexcept
    {
        if (this != &other)
        {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    ~ArrayList() override
    {
        delete[] data_;
    }

    void reserve(std::size_t newCapacity)
    {
        if (newCapacity > capacity_)
            reallocate(newCapacity);
    }

    void pushBack(const T& value) override
    {
        if constexpr (std::is_copy_assignable_v<T>)
        {
            if (size_ == capacity_)
                reallocate(capacity_ == 0 ? 4 : capacity_ * 2);
            data_[size_++] = value;
        }
        else
        {
            throw std::logic_error("Type is not copy-assignable");
        }
    }

    void pushBack(T&& value) override
    {
        if (size_ == capacity_)
            reallocate(capacity_ == 0 ? 4 : capacity_ * 2);
        data_[size_++] = std::move(value);
    }

    void insertAt(std::size_t index, const T& value) override
    {
        if constexpr (std::is_copy_assignable_v<T>)
        {
            if (index > size_)
                throw std::out_of_range("ArrayList insert index out of range");

            if (size_ == capacity_)
                reallocate(capacity_ == 0 ? 4 : capacity_ * 2);

            for (std::size_t i = size_; i > index; --i)
                data_[i] = std::move(data_[i - 1]);

            data_[index] = value;
            ++size_;
        }
        else
        {
            throw std::logic_error("Type is not copy-assignable");
        }
    }

    void insertAt(std::size_t index, T&& value) override
    {
        if (index > size_)
            throw std::out_of_range("ArrayList insert index out of range");

        if (size_ == capacity_)
            reallocate(capacity_ == 0 ? 4 : capacity_ * 2);

        for (std::size_t i = size_; i > index; --i)
            data_[i] = std::move(data_[i - 1]);

        data_[index] = std::move(value);
        ++size_;
    }

    void removeAt(std::size_t index) override
    {
        if (index >= size_)
            throw std::out_of_range("ArrayList remove index out of range");

        for (std::size_t i = index; i + 1 < size_; ++i)
            data_[i] = std::move(data_[i + 1]);

        --size_;
    }

    std::size_t size() const override
    {
        return size_;
    }

    T& operator[](std::size_t index) override
    {
        if (index >= size_)
            throw std::out_of_range("ArrayList index out of range");
        return data_[index];
    }

    const T& operator[](std::size_t index) const override
    {
        if (index >= size_)
            throw std::out_of_range("ArrayList index out of range");
        return data_[index];
    }

    void clear() override
    {
        size_ = 0;
    }

    void sort()
    {
        for (std::size_t i = 1; i < size_; ++i)
        {
            T key = std::move(data_[i]);
            std::size_t j = i;
            while (j > 0 && key < data_[j - 1])
            {
                data_[j] = std::move(data_[j - 1]);
                --j;
            }
            data_[j] = std::move(key);
        }
    }

    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }
};
