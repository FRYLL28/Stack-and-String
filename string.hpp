#pragma once

#include <iostream>
#include <cstring>

class String {
private:
    char* data_;
    size_t size_;
    size_t capacity_;

public:
    String();
    String(const char* str);
    String(size_t n, char symb);
    String(const String& other);
    ~String();

    String& operator=(const String& other);
    char& operator[](size_t index);
    const char& operator[](size_t index) const;
    String& operator+=(char symb);
    String& operator+=(const String& other);

    size_t Length() const;
    size_t Size() const;
    size_t Capacity() const;

    void PushBack(char symb);
    void PopBack();

    void ShrinkToFit();

    char& Front();
    const char& Front() const;
    char& Back();
    const char& Back() const;

    String Substr(size_t start, size_t count) const;
    size_t Find(const String& substring) const;
    size_t Rfind(const String& substring) const;

    bool Empty() const;

    char* Data();
    const char* Data() const;

    void Clear();
};

bool operator==(const String& lhs, const String& rhs);
bool operator!=(const String& lhs, const String& rhs);
bool operator<(const String& lhs, const String& rhs);
bool operator>(const String& lhs, const String& rhs);
bool operator<=(const String& lhs, const String& rhs);
bool operator>=(const String& lhs, const String& rhs);

String operator+(const String& lhs, const String& rhs);
String operator+(char lhs, const String& rhs);
String operator+(const String& lhs, char rhs);

std::ostream& operator<<(std::ostream& out, const String& str);
std::istream& operator>>(std::istream& in, String& str);