#include <gtest/gtest.h>
#include "include/VectorMemoryResource.h"
#include "include/DynamicArray.h"
#include "include/ComplexType.h"

// Тесты для memory_resource
TEST(MemoryResourceTest, BasicAllocation) {
    VectorMemoryResource mr;
    EXPECT_EQ(mr.get_used_memory(), 0);
    
    void* block = mr.allocate(64, 8);
    EXPECT_NE(block, nullptr);
    EXPECT_GT(mr.get_used_memory(), 0);
    
    mr.deallocate(block, 64, 8);
    EXPECT_EQ(mr.get_used_memory(), 0);
}

TEST(MemoryResourceTest, MemoryReuse) {
    VectorMemoryResource mr;
    
    void* block1 = mr.allocate(128, 8);
    size_t used1 = mr.get_used_memory();
    mr.deallocate(block1, 128, 8);
    
    void* block2 = mr.allocate(128, 8);
    EXPECT_EQ(mr.get_used_memory(), used1);
    EXPECT_EQ(block1, block2);
    
    mr.deallocate(block2, 128, 8);
}

// Тесты для DynamicArray
TEST(DynamicArrayTest, BasicOperations) {
    VectorMemoryResource mr;
    DynamicArray<int> array(&mr);
    
    EXPECT_TRUE(array.empty());
    EXPECT_EQ(array.size(), 0);
    
    array.push_back(1);
    array.push_back(2);
    array.push_back(3);
    
    EXPECT_FALSE(array.empty());
    EXPECT_EQ(array.size(), 3);
    EXPECT_EQ(array[0], 1);
    EXPECT_EQ(array[1], 2);
    EXPECT_EQ(array[2], 3);
}

TEST(DynamicArrayTest, ElementAccess) {
    VectorMemoryResource mr;
    DynamicArray<int> array(&mr);
    
    array.push_back(10);
    array.push_back(20);
    array.push_back(30);
    
    EXPECT_EQ(array.front(), 10);
    EXPECT_EQ(array.back(), 30);
    EXPECT_EQ(array.at(1), 20);
    
    EXPECT_THROW(array.at(5), std::out_of_range);
}

TEST(DynamicArrayTest, Iterator) {
    VectorMemoryResource mr;
    DynamicArray<int> array(&mr);
    
    array.push_back(1);
    array.push_back(2);
    array.push_back(3);
    
    int sum = 0;
    for (const auto& item : array) {
        sum += item;
    }
    EXPECT_EQ(sum, 6);
    
    auto it = array.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
}

TEST(DynamicArrayTest, ResizeAndClear) {
    VectorMemoryResource mr;
    DynamicArray<int> array(&mr);
    
    array.resize(5, 42);
    EXPECT_EQ(array.size(), 5);
    for (size_t i = 0; i < array.size(); ++i) {
        EXPECT_EQ(array[i], 42);
    }
    
    array.clear();
    EXPECT_TRUE(array.empty());
    EXPECT_EQ(array.size(), 0);
}

// Тесты для сложных типов
TEST(ComplexTypeTest, BasicUsage) {
    VectorMemoryResource mr;
    DynamicArray<ComplexType> array(&mr);
    
    array.push_back(ComplexType(1, 3.14, "Pi"));
    array.push_back(ComplexType(2, 2.71, "Euler"));
    
    EXPECT_EQ(array.size(), 2);
    EXPECT_EQ(array[0].id, 1);
    EXPECT_DOUBLE_EQ(array[0].value, 3.14);
    EXPECT_EQ(array[0].name, "Pi");
}

// Интеграционные тесты
TEST(IntegrationTest, MemoryReuseBetweenContainers) {
    VectorMemoryResource mr;
    
    {
        DynamicArray<int> temp_array(&mr);
        temp_array.push_back(1);
        temp_array.push_back(2);
        temp_array.push_back(3);
    }
    
    DynamicArray<int> new_array(&mr);
    new_array.push_back(4);
    new_array.push_back(5);
    
    EXPECT_EQ(new_array.size(), 2);
    EXPECT_GT(mr.get_used_memory(), 0);
}

TEST(IntegrationTest, CopyAndMoveSemantics) {
    VectorMemoryResource mr;
    
    DynamicArray<int> original(&mr);
    original.push_back(100);
    original.push_back(200);
    
    // Копирование
    DynamicArray<int> copied = original;
    EXPECT_EQ(copied.size(), original.size());
    EXPECT_EQ(copied[0], original[0]);
    EXPECT_EQ(copied[1], original[1]);
    
    // Перемещение
    DynamicArray<int> moved = std::move(original);
    EXPECT_EQ(moved.size(), 2);
    EXPECT_EQ(moved[0], 100);
    EXPECT_EQ(moved[1], 200);
    EXPECT_TRUE(original.empty());
}