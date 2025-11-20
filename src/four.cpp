#include "../include/four.hpp"
#include <string>
#include <iostream>
#include <algorithm>

void Four::resize(size_t new_capacity) {
    if (new_capacity <= capacity) return;

    unsigned char* new_digits = new unsigned char[new_capacity];
    
    for (size_t i = 0; i < size_; i++)
        new_digits[i] = digits[i];
    
    for (size_t i = size_; i < new_capacity; i++)
        new_digits[i] = '0';
    
    if (digits != nullptr)
        delete[] digits;
    
    digits = new_digits;
    capacity = new_capacity;
}

bool Four::isValidDigit(unsigned char c) const {
    return c >= '0' && c <= '3';
}

void Four::removeLeadingZeros() {
    size_t new_size = size_;
    
    while (new_size > 1 && digits[new_size - 1] == '0') {
        new_size--;
    }
    
    if (new_size != size_) {
        size_ = new_size;
    }
}

Four::Four() : digits(new unsigned char[1]), size_(1), capacity(1) {
    digits[0] = '0';
}

Four::Four(const size_t& n, unsigned char t) {
    if (n == 0) {
        throw std::invalid_argument("Размер не может быть 0");
    }
    
    if (!isValidDigit(t)) {
        throw std::invalid_argument("Недопустимая цифра");
    }
    
    size_ = n;
    capacity = n;
    digits = new unsigned char[capacity];

    for (size_t i = 0; i < size_; i++)
        digits[i] = t;

    removeLeadingZeros();
}

Four::Four(const std::initializer_list<unsigned char>& t) {
    if (t.size() == 0)
        throw std::invalid_argument("Строка не может быть пустой");
    
    for (unsigned char c : t) 
        if (!isValidDigit(c))
            throw std::invalid_argument("Недопустимый символ");
    
    capacity = t.size();
    size_ = t.size();
    digits = new unsigned char[capacity];
    
    size_t i = 0;
    for (unsigned char c : t)
        digits[i++] = c;
    
    removeLeadingZeros();
}

Four::Four(const std::string& t) {
    if (t.size() == 0)
        throw std::invalid_argument("Строка не может быть пустой");
    
    for (unsigned char c : t) 
        if (!isValidDigit(c))
            throw std::invalid_argument("Недопустимый символ");
    
    capacity = t.size();
    size_ = t.size();
    digits = new unsigned char[capacity];
    
    for (size_t i = 0; i < size_; i++)
        digits[i] = t[size_ - 1 - i];
    
    removeLeadingZeros();
}

Four::Four(const Four& other) {
    capacity = other.capacity;
    size_ = other.size_;
    digits = new unsigned char[capacity];
    
    for (size_t i = 0; i < size_; i++)
        digits[i] = other.digits[i];
}

Four::Four(Four&& other) noexcept {
    capacity = other.capacity;
    size_ = other.size_;
    digits = other.digits;

    other.digits = nullptr;
    other.capacity = 0;
    other.size_ = 0;
}

Four::~Four() noexcept {
    if (digits != nullptr) {
        delete[] digits;
        digits = nullptr;
    }
    capacity = 0;
    size_ = 0;
}

Four Four::add(const Four& other) const {
    size_t max_size = std::max(size_, other.size_) + 1;
    
    Four result;
    result.resize(max_size);
    result.size_ = max_size;
    
    int carry = 0;
    for (size_t i = 0; i < max_size; i++) {
        int digit1 = (i < size_) ? (digits[i] - '0') : 0;
        int digit2 = (i < other.size_) ? (other.digits[i] - '0') : 0;
        
        int sum = digit1 + digit2 + carry;
        result.digits[i] = '0' + (sum % 4);
        carry = sum / 4;
    }
    
    result.removeLeadingZeros();
    return result;
}

Four Four::subtract(const Four& other) const {
    if (less(other)) {
        throw std::invalid_argument("Вычитаемое больше уменьшаемого");
    }
    
    size_t max_size = size_;
    Four result;
    result.resize(max_size);
    result.size_ = max_size;
    
    int borrow = 0;
    for (size_t i = 0; i < max_size; i++) {
        int digit1 = (i < size_) ? (digits[i] - '0') : 0;
        int digit2 = (i < other.size_) ? (other.digits[i] - '0') : 0;
        
        int diff = digit1 - digit2 - borrow;
        
        if (diff < 0) {
            diff += 4;
            borrow = 1;
        } else {
            borrow = 0;
        }
        
        result.digits[i] = '0' + diff;
    }
    
    if (borrow != 0) {
        throw std::invalid_argument("Ошибка вычитания");
    }
    
    result.removeLeadingZeros();
    return result;
}

Four Four::copy() const {
    return Four(*this);
}

int Four::compare(const Four& other) const {
    if (size_ > other.size_) return 1;
    if (size_ < other.size_) return -1;
    
    for (size_t i = size_; i > 0; i--) {
        size_t idx = i - 1;
        if (digits[idx] > other.digits[idx]) return 1;
        if (digits[idx] < other.digits[idx]) return -1;
    }
    
    return 0;
}

bool Four::equals(const Four& other) const {
    return compare(other) == 0;
}

bool Four::greater(const Four& other) const {
    return compare(other) > 0;
}

bool Four::less(const Four& other) const {
    return compare(other) < 0;
}

unsigned char* Four::getDigits() const {
    return digits;
}

size_t Four::getSize() const {
    return size_;
}

void Four::print() const {
    for (size_t i = size_; i > 0; i--) {
        std::cout << digits[i - 1];
    }
    std::cout << std::endl;
}