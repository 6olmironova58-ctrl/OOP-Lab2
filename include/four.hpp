#ifndef FOUR_H
#define FOUR_H

#include <string>

class Four {
public:

    Four();
    Four(const size_t& n, unsigned char t = '0');
    Four(const std::initializer_list<unsigned char>& t);
    Four(const std::string& t);
    Four(const Four& other);
    Four(Four&& other) noexcept;
    virtual ~Four() noexcept;

    Four add(const Four& other) const;
    Four subtract(const Four& other) const;
    Four copy() const;
    
    bool equals(const Four& other) const;
    bool greater(const Four& other) const;
    bool less(const Four& other) const;
    
    unsigned char* getDigits() const;
    size_t getSize() const;

    void print() const;

private:
    unsigned char* digits;
    size_t size_;
    size_t capacity;
    
    void resize(size_t new_capacity);
    bool isValidDigit(unsigned char c) const;
    void removeLeadingZeros();
    int compare(const Four& other) const;

};

#endif