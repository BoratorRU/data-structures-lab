#include <iostream>
#include <exception>
#include <string>
#include <clocale>
#include "structures.h"

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        std::cout << "--- Тест сортировки стека ---\n";
        ArrayStack<int> s;
        s.push(42);
        s.push(15);
        s.push(8);
        s.push(23);
        sortStackAsc(s);

        std::cout << "Отсортированный стек: ";
        while (!s.isEmpty()) {
            std::cout << s.top() << " ";
            s.pop();
        }
        std::cout << "\n\n";

        std::cout << "--- Тест связной очереди ---\n";
        LinkedQueue<int> q;
        q.push(100);
        q.push(200);
        q.push(300);
        std::cout << "1-ый элемент очереди: " << q.front() << "\n";
        q.pop();
        std::cout << "Новый 1-ый элемент очереди: " << q.front() << "\n\n";

        std::cout << "--- Тест стека с минимумом ---\n";
        StackWithMin<int> ms;
        ms.push(12);
        ms.push(4);
        ms.push(9);
        ms.push(2);
        std::cout << "Текущий минимум: " << ms.getMin() << "\n";
        ms.pop();
        std::cout << "Минимум после pop(): " << ms.getMin() << "\n\n";

        std::cout << "--- Тест очереди на двух стеках ---\n";
        TwoStackQueue<std::string> tsq;
        tsq.push("первый");
        tsq.push("второй");
        tsq.push("третий");
        std::cout << "Первый в очереди: " << tsq.front() << "\n";
        tsq.pop();
        std::cout << "Следующий в очереди: " << tsq.front() << "\n\n";

        std::cout << "--- Тест скобок ---\n";
        std::string test1 = "{[()()]}";
        std::string test2 = "([}{])";
        std::cout << test1 << " -> " << (checkBrackets(test1) ? "Ок" : "Ошибка") << "\n";
        std::cout << test2 << " -> " << (checkBrackets(test2) ? "Ок" : "Ошибка") << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Исключение: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
