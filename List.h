#pragma once
#include <cstddef>

template <typename T>
class List
{
public:
    virtual ~List() = default;

    virtual void pushBack(const T& value) = 0;
    virtual void pushBack(T&& value) = 0;
    virtual void insertAt(std::size_t index, const T& value) = 0;
    virtual void insertAt(std::size_t index, T&& value) = 0;
    virtual void removeAt(std::size_t index) = 0;
    virtual std::size_t size() const = 0;

    virtual T& operator[](std::size_t index) = 0;
    virtual const T& operator[](std::size_t index) const = 0;
    virtual bool empty() const { return size() == 0; }
    virtual void clear() = 0;
};
