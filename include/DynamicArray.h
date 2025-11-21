#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <memory_resource>
#include <stdexcept>
#include <iterator>

template<typename T>
class DynamicArray {
private:
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;
    std::pmr::polymorphic_allocator<T> allocator_;

public:
    class iterator {
    private:
        T* ptr_;
    
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        iterator(T* ptr = nullptr) : ptr_(ptr) {}
        
        reference operator*() const { return *ptr_; }
        pointer operator->() const { return ptr_; }
        
        iterator& operator++() {
            ++ptr_;
            return *this;
        }
        
        iterator operator++(int) {
            iterator temp = *this;
            ++ptr_;
            return temp;
        }
        
        bool operator==(const iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const iterator& other) const { return ptr_ != other.ptr_; }
    };

    DynamicArray(std::pmr::memory_resource* mr = std::pmr::get_default_resource()) 
        : allocator_(mr) {}
    
    DynamicArray(const DynamicArray& other) 
        : allocator_(other.allocator_) {
        reserve(other.size_);
        for (size_t i = 0; i < other.size_; ++i) {
            push_back(other.data_[i]);
        }
    }
    
    DynamicArray(DynamicArray&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_), 
          allocator_(std::move(other.allocator_)) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    
    ~DynamicArray() {
        clear();
        if (data_) {
            allocator_.deallocate(data_, capacity_);
        }
    }
    
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            clear();
            reserve(other.size_);
            for (size_t i = 0; i < other.size_; ++i) {
                push_back(other.data_[i]);
            }
        }
        return *this;
    }
    
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            clear();
            if (data_) {
                allocator_.deallocate(data_, capacity_);
            }
            
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            allocator_ = std::move(other.allocator_);
            
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }
    
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
        }
        std::allocator_traits<decltype(allocator_)>::construct(
            allocator_, data_ + size_, value);
        ++size_;
    }
    
    void pop_back() {
        if (size_ > 0) {
            --size_;
            std::allocator_traits<decltype(allocator_)>::destroy(
                allocator_, data_ + size_);
        }
    }
    
    void reserve(size_t new_capacity) {
        if (new_capacity <= capacity_) return;
        
        T* new_data = allocator_.allocate(new_capacity);
        
        for (size_t i = 0; i < size_; ++i) {
            std::allocator_traits<decltype(allocator_)>::construct(
                allocator_, new_data + i, std::move_if_noexcept(data_[i]));
            std::allocator_traits<decltype(allocator_)>::destroy(
                allocator_, data_ + i);
        }
        
        if (data_) {
            allocator_.deallocate(data_, capacity_);
        }
        
        data_ = new_data;
        capacity_ = new_capacity;
    }
    
    void resize(size_t new_size, const T& value = T{}) {
        if (new_size > capacity_) {
            reserve(new_size);
        }
        
        if (new_size > size_) {
            for (size_t i = size_; i < new_size; ++i) {
                std::allocator_traits<decltype(allocator_)>::construct(
                    allocator_, data_ + i, value);
            }
        } else {
            for (size_t i = new_size; i < size_; ++i) {
                std::allocator_traits<decltype(allocator_)>::destroy(
                    allocator_, data_ + i);
            }
        }
        
        size_ = new_size;
    }
    
    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            std::allocator_traits<decltype(allocator_)>::destroy(
                allocator_, data_ + i);
        }
        size_ = 0;
    }
    
    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }
    
    T& at(size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }
    
    const T& at(size_t index) const {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }
    
    T& front() { return data_[0]; }
    const T& front() const { return data_[0]; }
    
    T& back() { return data_[size_ - 1]; }
    const T& back() const { return data_[size_ - 1]; }
    
    iterator begin() { return iterator(data_); }
    iterator end() { return iterator(data_ + size_); }
    
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
};

#endif