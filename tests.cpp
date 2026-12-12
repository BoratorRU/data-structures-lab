#include <gtest/gtest.h>
#include "structures.h"

// 1. Тесты для ArrayStack
TEST(ArrayStackTest, PushPopAndResize) {
    ArrayStack<int> st(2); // маленькая начальная емкость для проверки resize
    EXPECT_TRUE(st.isEmpty());

    st.push(10);
    st.push(20);
    st.push(30); // тут сработает расширение массива

    EXPECT_EQ(st.getSize(), 3);
    EXPECT_EQ(st.top(), 30);

    st.pop();
    EXPECT_EQ(st.top(), 20);
}

TEST(ArrayStackTest, ThrowsOnEmpty) {
    ArrayStack<int> st;
    EXPECT_THROW(st.pop(), std::underflow_error);
    EXPECT_THROW(st.top(), std::underflow_error);
}

// 2. Тесты для LinkedQueue
TEST(LinkedQueueTest, FIFOOrder) {
    LinkedQueue<int> q;
    EXPECT_TRUE(q.isEmpty());

    q.push(1);
    q.push(2);
    q.push(3);

    EXPECT_EQ(q.getSize(), 3);
    EXPECT_EQ(q.front(), 1);

    q.pop();
    EXPECT_EQ(q.front(), 2);
}

TEST(LinkedQueueTest, ThrowsOnEmpty) {
    LinkedQueue<int> q;
    EXPECT_THROW(q.pop(), std::underflow_error);
    EXPECT_THROW(q.front(), std::underflow_error);
}

// 3. Тесты для StackWithMin
TEST(StackWithMinTest, TracksMinimumCorrectly) {
    StackWithMin<int> s;
    s.push(10);
    EXPECT_EQ(s.getMin(), 10);

    s.push(5);
    s.push(5); // дубликат минимума
    s.push(2);
    EXPECT_EQ(s.getMin(), 2);

    s.pop(); // убрали 2
    EXPECT_EQ(s.getMin(), 5);

    s.pop(); // убрали одну 5, вторая 5 осталась
    EXPECT_EQ(s.getMin(), 5);
}

// 4. Тесты для TwoStackQueue
TEST(TwoStackQueueTest, WorksLikeQueue) {
    TwoStackQueue<std::string> q;
    q.push("first");
    q.push("second");
    q.push("third");

    EXPECT_EQ(q.front(), "first");
    q.pop();
    EXPECT_EQ(q.front(), "second");

    q.push("fourth");
    q.pop();
    EXPECT_EQ(q.front(), "third");
}

// 5. Тесты для сортировки стека
TEST(AlgorithmsTest, SortStackAsc) {
    ArrayStack<int> st;
    st.push(42);
    st.push(15);
    st.push(8);
    st.push(23);

    sortStackAsc(st);

    // Минимум должен оказаться на вершине
    EXPECT_EQ(st.top(), 8); st.pop();
    EXPECT_EQ(st.top(), 15); st.pop();
    EXPECT_EQ(st.top(), 23); st.pop();
    EXPECT_EQ(st.top(), 42); st.pop();
    EXPECT_TRUE(st.isEmpty());
}

// 6. Тесты для проверки скобок
TEST(AlgorithmsTest, CheckBrackets) {
    EXPECT_TRUE(checkBrackets("{[()()]}"));
    EXPECT_TRUE(checkBrackets("a + (b * [c - d])"));
    EXPECT_TRUE(checkBrackets(""));

    EXPECT_FALSE(checkBrackets("([}{])"));
    EXPECT_FALSE(checkBrackets("((("));
    EXPECT_FALSE(checkBrackets(")"));
}
