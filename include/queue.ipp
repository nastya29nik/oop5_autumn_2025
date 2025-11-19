#include <utility>

namespace queue {

template <typename T>
Queue<T>::Node::Node(const T& val) : val_(val) {}

template <typename T>
bool Queue<T>::QueueIterator::operator==(const QueueIterator& other) const {
    return curr_ == other.curr_;
}

template <typename T>
bool Queue<T>::QueueIterator::operator!=(const QueueIterator& other) const {
    return !(*this == other);
}

template <typename T>
typename Queue<T>::QueueIterator::reference Queue<T>::QueueIterator::operator*() const {
    return curr_->val_;
}

template <typename T>
typename Queue<T>::QueueIterator::pointer Queue<T>::QueueIterator::operator->() const {
    return &curr_->val_;
}

template <typename T>
typename Queue<T>::QueueIterator& Queue<T>::QueueIterator::operator++() {
    if (curr_) {
        curr_ = curr_->next_;
    }
    return *this;
}

template <typename T>
typename Queue<T>::QueueIterator Queue<T>::QueueIterator::operator++(int) {
    QueueIterator temp = *this;
    ++(*this);
    return temp;
}

template <typename T>
Queue<T>::Queue(std::pmr::memory_resource* res) : alloc_(res) {}

template <typename T>
Queue<T>::~Queue() {
    Clear();
}

template <typename T>
Queue<T>::Queue(Queue&& other) noexcept : alloc_(other.alloc_), head_(other.head_), tail_(other.tail_), sz_(other.sz_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.sz_ = 0;
}

template <typename T>
Queue<T>& Queue<T>::operator=(Queue&& other) noexcept {
    if (this != &other) {
        this->Clear(); 
        head_ = other.head_;
        tail_ = other.tail_;
        sz_ = other.sz_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.sz_ = 0;
    }
    return *this;
}

template <typename T>
void Queue<T>::Push(const T& value) {
    Node* new_node = alloc_.allocate(1);
    alloc_.construct(new_node, value);

    if (Empty()) {
        head_ = tail_ = new_node;
    } else {
        tail_->next_ = new_node;
        tail_ = new_node;
    }
    sz_++;
}

template <typename T>
void Queue<T>::Pop() {
    if (Empty()) {
        throw except::EmptyQueueExcept("Cannot Pop from an empty queue.");
    }
    Node* old_head = head_;
    head_ = head_->next_;
    if (head_ == nullptr) {
        tail_ = nullptr;
    }

    std::destroy_at(old_head);
    alloc_.deallocate(old_head, 1);
    sz_--;
}

template <typename T>
T& Queue<T>::Front() {
    if (Empty()) {
        throw except::EmptyQueueExcept("Cannot get Front of an empty queue.");
    }
    return head_->val_;
}

template <typename T>
T& Queue<T>::Back() {
    if (Empty()) {
        throw except::EmptyQueueExcept("Cannot get Back of an empty queue.");
    }
    return tail_->val_;
}

template <typename T>
bool Queue<T>::Empty() const noexcept {
    return head_ == nullptr;
}

template <typename T>
size_t Queue<T>::Size() const noexcept {
    return sz_;
}

template <typename T>
typename Queue<T>::QueueIterator Queue<T>::Begin() noexcept {
    return QueueIterator(head_);
}

template <typename T>
typename Queue<T>::QueueIterator Queue<T>::End() noexcept {
    return QueueIterator(nullptr);
}

template <typename T>
void Queue<T>::Clear() noexcept {
    while (!Empty()) {
        Pop();
    }
}

} // namespace queue