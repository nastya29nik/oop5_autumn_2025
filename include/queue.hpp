#pragma once

#include <iterator>
#include <memory_resource>

#include "exceptions.hpp"

namespace queue {

template <typename T>
class Queue {
private:
    class Node {
        friend class Queue<T>;
        friend class QueueIterator;
    
    public:
        explicit Node(const T& val);

    private:
        T val_;
        Node* next_ = nullptr;   
    };

public:
    class QueueIterator {
        friend class Queue<T>;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        bool operator==(const QueueIterator& other) const;

        bool operator!=(const QueueIterator& other) const;

        reference operator*() const;

        pointer operator->() const;

        QueueIterator& operator++();

        QueueIterator operator++(int);

    private:
        Node* curr_;

        explicit QueueIterator(Node* node) : curr_(node) {}


    };

    explicit Queue(std::pmr::memory_resource* res = std::pmr::get_default_resource());

    ~Queue();

    Queue(const Queue&) = delete;

    Queue& operator=(const Queue&) = delete;

    Queue(Queue&& other) noexcept;

    Queue& operator=(Queue&& other) noexcept;

    void Push(const T& value);

    void Pop();

    T& Front();

    T& Back();

    bool Empty() const noexcept;
    
    size_t Size() const noexcept;
    
    QueueIterator Begin() noexcept;

    QueueIterator End() noexcept;

    void Clear() noexcept;

private:
    std::pmr::polymorphic_allocator<Node> alloc_;
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    size_t sz_ = 0;
};

} // namespace queue

#include "queue.ipp"