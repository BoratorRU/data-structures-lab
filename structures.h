#pragma once
#include <iostream>
#include <stdexcept>
#include <string>

// Стек на базе динамического массива
template <typename T>
class ArrayStack {
private:
    T* buffer;
    size_t capacity;
    size_t count;

    void resize(size_t new_capacity) {
        T* new_buffer = new T[new_capacity];
        for (size_t i = 0; i < count; ++i) {
            new_buffer[i] = buffer[i];
        }
        delete[] buffer;
        buffer = new_buffer;
        capacity = new_capacity;
    }

public:
    ArrayStack(size_t init_cap = 8) : capacity(init_cap), count(0) {
        buffer = new T[capacity];
    }

    ~ArrayStack() {
        delete[] buffer;
    }

    ArrayStack(const ArrayStack&) = delete;
    ArrayStack& operator=(const ArrayStack&) = delete;

    bool isEmpty() const { return count == 0; }
    size_t getSize() const { return count; }

    void push(const T& item) {
        if (count == capacity) {
            resize(capacity * 2);
        }
        buffer[count++] = item;
    }

    void pop() {
        if (isEmpty()) {
            throw std::underflow_error("Нельзя выполнить pop() из пустого стека");
        }
        --count;
    }

    T& top() {
        if (isEmpty()) {
            throw std::underflow_error("Стек пуст");
        }
        return buffer[count - 1];
    }

    const T& top() const {
        if (isEmpty()) {
            throw std::underflow_error("Стек пуст");
        }
        return buffer[count - 1];
    }
};

// Очередь на односвязном списке
template <typename T>
class LinkedQueue {
private:
    struct ListNode {
        T data;
        ListNode* next;
        ListNode(const T& val) : data(val), next(nullptr) {}
    };

    ListNode* head;
    ListNode* tail;
    size_t count;

public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}

    ~LinkedQueue() {
        while (!isEmpty()) {
            pop();
        }
    }

    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    bool isEmpty() const { return head == nullptr; }
    size_t getSize() const { return count; }

    void push(const T& val) {
        ListNode* node = new ListNode(val);
        if (isEmpty()) {
            head = tail = node;
        }
        else {
            tail->next = node;
            tail = node;
        }
        ++count;
    }

    void pop() {
        if (isEmpty()) {
            throw std::underflow_error("Нельзя выполнить pop из пустой очереди");
        }
        ListNode* temp = head;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete temp;
        --count;
    }

    T& front() {
        if (isEmpty()) {
            throw std::underflow_error("Очередь пуста");
        }
        return head->data;
    }

    const T& front() const {
        if (isEmpty()) {
            throw std::underflow_error("Очередь пуста");
        }
        return head->data;
    }
};

// Стек с поддержкой поиска минимума за O(1)
template <typename T>
class StackWithMin {
private:
    ArrayStack<T> main_stack;
    ArrayStack<T> mins_stack;

public:
    bool isEmpty() const { return main_stack.isEmpty(); }

    void push(const T& val) {
        main_stack.push(val);
        if (mins_stack.isEmpty() || val <= mins_stack.top()) {
            mins_stack.push(val);
        }
    }

    void pop() {
        if (isEmpty()) {
            throw std::underflow_error("StackWithMin пуст");
        }
        if (main_stack.top() == mins_stack.top()) {
            mins_stack.pop();
        }
        main_stack.pop();
    }

    const T& top() const { return main_stack.top(); }

    const T& getMin() const {
        if (mins_stack.isEmpty()) {
            throw std::underflow_error("StackWithMin пуст");
        }
        return mins_stack.top();
    }
};

// Очередь на двух стеках
template <typename T>
class TwoStackQueue {
private:
    ArrayStack<T> in_stack;
    ArrayStack<T> out_stack;

    void transfer() {
        while (!in_stack.isEmpty()) {
            out_stack.push(in_stack.top());
            in_stack.pop();
        }
    }

public:
    bool isEmpty() const { return in_stack.isEmpty() && out_stack.isEmpty(); }

    void push(const T& val) { in_stack.push(val); }

    void pop() {
        if (isEmpty()) {
            throw std::underflow_error("TwoStackQueue пуст");
        }
        if (out_stack.isEmpty()) {
            transfer();
        }
        out_stack.pop();
    }

    const T& front() {
        if (isEmpty()) {
            throw std::underflow_error("TwoStackQueue пуст");
        }
        if (out_stack.isEmpty()) {
            transfer();
        }
        return out_stack.top();
    }
};

// Сортировка стека
inline void sortStackAsc(ArrayStack<int>& st) {
    ArrayStack<int> temp_stack;
    while (!st.isEmpty()) {
        int current = st.top();
        st.pop();
        while (!temp_stack.isEmpty() && temp_stack.top() > current) {
            st.push(temp_stack.top());
            temp_stack.pop();
        }
        temp_stack.push(current);
    }
    while (!temp_stack.isEmpty()) {
        st.push(temp_stack.top());
        temp_stack.pop();
    }
}

// Проверка баланса скобок
inline bool checkBrackets(const std::string& expr) {
    ArrayStack<char> expected;
    for (size_t i = 0; i < expr.length(); ++i) {
        char ch = expr[i];
        if (ch == '(') expected.push(')');
        else if (ch == '[') expected.push(']');
        else if (ch == '{') expected.push('}');
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (expected.isEmpty() || expected.top() != ch) {
                return false;
            }
            expected.pop();
        }
    }
    return expected.isEmpty();
}
