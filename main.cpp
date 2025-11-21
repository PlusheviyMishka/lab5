#include <iostream>
#include <windows.h>

#include "include/VectorMemoryResource.h"
#include "include/DynamicArray.h"
#include "include/ComplexType.h"

void demonstrate_int_array() {
    std::cout << "=== Демонстрация DynamicArray с int ===" << std::endl;
    
    VectorMemoryResource mr;
    DynamicArray<int> numbers(&mr);
    
    std::cout << "Добавляем элементы: ";
    for (int i = 1; i <= 5; i++) {
        numbers.push_back(i * 10);
        std::cout << i * 10 << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Через итератор: ";
    for (auto it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Range-based for: ";
    for (int num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Размер: " << numbers.size() << ", Емкость: " << numbers.capacity() << std::endl;
    std::cout << "Использовано памяти: " << mr.get_used_memory() << " байт" << std::endl;
}

void demonstrate_complex_type() {
    std::cout << "\n=== Демонстрация DynamicArray с ComplexType ===" << std::endl;
    
    VectorMemoryResource mr;
    DynamicArray<ComplexType> objects(&mr);
    
    objects.push_back(ComplexType(1, 3.14, "Pi"));
    objects.push_back(ComplexType(2, 2.71, "Euler"));
    objects.push_back(ComplexType(3, 1.41, "√2"));
    
    std::cout << "Объекты:" << std::endl;
    for (const auto& obj : objects) {
        std::cout << "  " << obj << std::endl;
    }
}

void demonstrate_memory_reuse() {
    std::cout << "\n=== Демонстрация повторного использования памяти ===" << std::endl;
    
    VectorMemoryResource mr;
    
    std::cout << "Начальное количество блоков: " << mr.get_block_count() << std::endl;
    
    {
        DynamicArray<int> temp(&mr);
        temp.push_back(100);
        temp.push_back(200);
        std::cout << "После добавления элементов: " << mr.get_block_count() << " блоков" << std::endl;
    }
    
    std::cout << "После удаления массива: " << mr.get_block_count() << " блоков" << std::endl;
    
    DynamicArray<int> new_array(&mr);
    new_array.push_back(300);
    new_array.push_back(400);
    std::cout << "После создания нового массива: " << mr.get_block_count() << " блоков" << std::endl;
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    std::cout << "Лабораторная работа №5: Итераторы и аллокаторы" << std::endl;
    std::cout << "Вариант 11: DynamicArray + VectorMemoryResource" << std::endl;
    std::cout << "================================================\n" << std::endl;
    
    demonstrate_int_array();
    demonstrate_complex_type();
    demonstrate_memory_reuse();
    
    std::cout << "\n=== Демонстрация завершена ===" << std::endl;
    return 0;
}