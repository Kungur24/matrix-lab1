#pragma once
#include "List.h"
#include <stdexcept>
#include <utility>
#include <type_traits>

template <typename T>
class LinkedList : public List<T>
{
private:
    struct Node
    {
        T data;
        Node* prev;
        Node* next;

        Node(const T& val, Node* p = nullptr, Node* n = nullptr)
            : data(val), prev(p), next(n) {
        }

        Node(T&& val, Node* p = nullptr, Node* n = nullptr)
            : data(std::move(val)), prev(p), next(n) {
        }
    };

    Node* head_;
    Node* tail_;
    std::size_t size_;

    Node* getNode(std::size_t index) const
    {
        if (index >= size_)
            throw std::out_of_range("LinkedList index out of range");

        Node* current = nullptr;
        if (index < size_ / 2)
        {
            current = head_;
            for (std::size_t i = 0; i < index; ++i)
                current = current->next;
        }
        else
        {
            current = tail_;
            for (std::size_t i = size_ - 1; i > index; --i)
                current = current->prev;
        }
        return current;
    }

public:
    class Iterator
    {
    public:
        explicit Iterator(Node* node) : node_(node) {}
        T& operator*() const { return node_->data; }
        T* operator->() const { return &node_->data; }
        Iterator& operator++() { node_ = node_->next; return *this; }
        bool operator!=(const Iterator& other) const { return node_ != other.node_; }
    private:
        Node* node_;
    };

    class ConstIterator
    {
    public:
        explicit ConstIterator(const Node* node) : node_(node) {}
        const T& operator*() const { return node_->data; }
        const T* operator->() const { return &node_->data; }
        ConstIterator& operator++() { node_ = node_->next; return *this; }
        bool operator!=(const ConstIterator& other) const { return node_ != other.node_; }
    private:
        const Node* node_;
    };

    LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    LinkedList(const LinkedList& other) : head_(nullptr), tail_(nullptr), size_(0)
    {
        if constexpr (std::is_copy_constructible_v<T>)
        {
            for (Node* curr = other.head_; curr != nullptr; curr = curr->next)
                pushBack(curr->data);
        }
    }

    LinkedList& operator=(const LinkedList& other)
    {
        if (this != &other)
        {
            clear();
            if constexpr (std::is_copy_constructible_v<T>)
            {
                for (Node* curr = other.head_; curr != nullptr; curr = curr->next)
                    pushBack(curr->data);
            }
        }
        return *this;
    }

    LinkedList(LinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_)
    {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    LinkedList& operator=(LinkedList&& other) noexcept
    {
        if (this != &other)
        {
            clear();
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            other.head_ = nullptr;
            other.tail_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    ~LinkedList() override
    {
        clear();
    }

    void pushBack(const T& value) override
    {
        if constexpr (std::is_copy_constructible_v<T>)
        {
            Node* node = new Node(value, tail_, nullptr);
            if (tail_)
                tail_->next = node;
            else
                head_ = node;
            tail_ = node;
            ++size_;
        }
        else
        {
            throw std::logic_error("Type is not copy-constructible");
        }
    }

    void pushBack(T&& value) override
    {
        Node* node = new Node(std::move(value), tail_, nullptr);
        if (tail_)
            tail_->next = node;
        else
            head_ = node;
        tail_ = node;
        ++size_;
    }

    void insertAt(std::size_t index, const T& value) override
    {
        if constexpr (std::is_copy_constructible_v<T>)
        {
            if (index > size_)
                throw std::out_of_range("LinkedList insert index out of range");

            if (index == size_)
            {
                pushBack(value);
                return;
            }

            if (index == 0)
            {
                Node* node = new Node(value, nullptr, head_);
                if (head_)
                    head_->prev = node;
                else
                    tail_ = node;
                head_ = node;
                ++size_;
                return;
            }

            Node* target = getNode(index);
            Node* node = new Node(value, target->prev, target);
            target->prev->next = node;
            target->prev = node;
            ++size_;
        }
        else
        {
            throw std::logic_error("Type is not copy-constructible");
        }
    }

    void insertAt(std::size_t index, T&& value) override
    {
        if (index > size_)
            throw std::out_of_range("LinkedList insert index out of range");

        if (index == size_)
        {
            pushBack(std::move(value));
            return;
        }

        if (index == 0)
        {
            Node* node = new Node(std::move(value), nullptr, head_);
            if (head_)
                head_->prev = node;
            else
                tail_ = node;
            head_ = node;
            ++size_;
            return;
        }

        Node* target = getNode(index);
        Node* node = new Node(std::move(value), target->prev, target);
        target->prev->next = node;
        target->prev = node;
        ++size_;
    }

    void removeAt(std::size_t index) override
    {
        Node* target = getNode(index);

        if (target->prev)
            target->prev->next = target->next;
        else
            head_ = target->next;

        if (target->next)
            target->next->prev = target->prev;
        else
            tail_ = target->prev;

        delete target;
        --size_;
    }

    std::size_t size() const override
    {
        return size_;
    }

    T& operator[](std::size_t index) override
    {
        return getNode(index)->data;
    }

    const T& operator[](std::size_t index) const override
    {
        return getNode(index)->data;
    }

    void clear() override
    {
        Node* current = head_;
        while (current)
        {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }
    ConstIterator begin() const { return ConstIterator(head_); }
    ConstIterator end() const { return ConstIterator(nullptr); }
};
