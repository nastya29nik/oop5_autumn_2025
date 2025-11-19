#include <gtest/gtest.h>
#include <string>
#include <vector>

#include "memory_resource.hpp"
#include "queue.hpp"

struct S {
    std::string str;
    int num;

    bool operator==(const S& other) const {
        return str == other.str && num == other.num;
    }
};

TEST(QueueTest, CreateEmpty) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q(&resource);
    EXPECT_TRUE(q.Empty());
    EXPECT_EQ(q.Size(), 0);
}

TEST(QueueTest, PushAndPop) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q(&resource);

    q.Push(10);
    q.Push(20);

    ASSERT_EQ(q.Size(), 2);
    EXPECT_EQ(q.Front(), 10);

    q.Pop();
    ASSERT_EQ(q.Size(), 1);
    EXPECT_EQ(q.Front(), 20);

    q.Pop();
    EXPECT_TRUE(q.Empty());
}

TEST(QueueTest, BackAndFront) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q(&resource);
    q.Push(1);
    EXPECT_EQ(q.Front(), 1);
    EXPECT_EQ(q.Back(), 1);

    q.Push(2);
    EXPECT_EQ(q.Front(), 1);
    EXPECT_EQ(q.Back(), 2);

    q.Push(3);
    EXPECT_EQ(q.Front(), 1);
    EXPECT_EQ(q.Back(), 3);

    q.Pop();
    EXPECT_EQ(q.Front(), 2);
    EXPECT_EQ(q.Back(), 3);
}

TEST(QueueTest, ExceptionsOnEmpty) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q(&resource);
    EXPECT_THROW(q.Front(), except::EmptyQueueExcept);
    EXPECT_THROW(q.Back(), except::EmptyQueueExcept);
    EXPECT_THROW(q.Pop(), except::EmptyQueueExcept);
}

TEST(QueueTest, Clear) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q(&resource);
    q.Push(10);
    q.Push(20);
    ASSERT_FALSE(q.Empty());

    q.Clear();
    EXPECT_TRUE(q.Empty());
    EXPECT_EQ(q.Size(), 0);
    EXPECT_THROW(q.Front(), except::EmptyQueueExcept);
}

TEST(QueueTest, Iterator) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q(&resource);

    q.Push(1);
    q.Push(2);
    q.Push(3);

    auto it = q.Begin();
    ASSERT_NE(it, q.End());
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, q.End());
}

TEST(QueueTest, IteratorPostIncrement) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q(&resource);
    q.Push(1);
    q.Push(2);

    auto it = q.Begin();
    EXPECT_EQ(*(it++), 1);
    ASSERT_NE(it, q.End());
    EXPECT_EQ(*it, 2);
    it++;
    EXPECT_EQ(it, q.End());
}

TEST(QueueTest, RangeBasedFor) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q(&resource);

    q.Push(100);
    q.Push(200);
    q.Push(300);

    std::vector<int> results;
    for (auto it = q.Begin(); it != q.End(); ++it) {
        results.push_back(*it);
    }
    ASSERT_EQ(results.size(), 3);
    EXPECT_EQ(results[0], 100);
    EXPECT_EQ(results[1], 200);
    EXPECT_EQ(results[2], 300);
}

TEST(QueueTest, MoveConstructor) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q1(&resource);
    q1.Push(1);
    q1.Push(2);

    queue::Queue<int> q2 = std::move(q1);

    EXPECT_TRUE(q1.Empty());
    ASSERT_EQ(q2.Size(), 2);
    EXPECT_EQ(q2.Front(), 1);
}

TEST(QueueTest, MoveAssignment) {
    mem_res::MemoryResource resource;
    queue::Queue<int> q1(&resource);
    q1.Push(1);
    q1.Push(2);

    queue::Queue<int> q2(&resource);
    q2.Push(99);
    
    q2 = std::move(q1);

    EXPECT_TRUE(q1.Empty());
    ASSERT_EQ(q2.Size(), 2);
    EXPECT_EQ(q2.Front(), 1);
}

TEST(QueueTest, ComplexType) {
    mem_res::MemoryResource resource;
    queue::Queue<S> q(&resource);

    S val1 = {"one", 1};
    S val2 = {"two", 2};

    q.Push(val1);
    q.Push(val2);
    
    ASSERT_EQ(q.Size(), 2);
    EXPECT_EQ(q.Front(), val1);
    EXPECT_EQ(q.Back(), val2);

    q.Pop();
    ASSERT_EQ(q.Size(), 1);
    EXPECT_EQ(q.Front(), val2);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}