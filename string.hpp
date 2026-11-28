#pragma once

#include <algorithm>
#include <iostream>
#include <cstring>


class String {
    std::size_t size, cap;
    char* data;

    void reallocate() {
        char* new_data = new char[cap + 1];
        memset(new_data, 0, cap + 1);
        memcpy(new_data, data, size);
        delete[] data;
        data = new_data;
    }

    void expand(std::size_t target) {
        if (cap >= target)
            return;
        cap += (cap == 0);
        while(cap < target)
            cap *= 2;
        reallocate();
    }

public:
    String(const char* str) : size(strlen(str)), cap(size), data(new char[size + 1]) {
        memcpy(data, str, size);
        data[size] = 0;
    }

    String(const char* str, std::size_t count) : size(count), cap(size), data(new char[size + 1]) {
        memcpy(data, str, size);
        data[size] = 0;
    }

    String(int n, char ch) : size(n), cap(size), data(new char[size + 1]) {
        memset(data, ch, n);
        data[n] = 0;
    }

    String() : size(0), cap(0), data(new char[1]{}) {}

    String(const String& str) : size(str.size), cap(size), data(new char[size + 1]) {
        memcpy(data, str.data, size);
        data[size] = 0;
    }

    String& operator=(const String& str) {
        if (this == &str)
            return *this;
        expand(str.size);
        memcpy(data, str.data, str.size);
        size = str.size;
        data[size] = 0;
        return *this;
    }

    ~String() {
        delete[] data;
    }

    friend bool operator==(const String& str1, const String& str2) {
        return str1.size == str2.size && memcmp(str1.data, str2.data, str2.size) == 0;
    }

    friend bool operator<(const String& str1, const String& str2) {
        int result = memcmp(str1.data, str2.data, std::min(str1.size, str2.size));
        if (result != 0)
            return result < 0;
        return str1.size < str2.size;
    }

    friend bool operator<=(const String& str1, const String& str2) {
        return str1 == str2 || str1 < str2;
    }

    friend bool operator>=(const String& str1, const String& str2) {
        return !(str1 < str2);
    }

    friend bool operator>(const String& str1, const String& str2) {
        return !(str1 == str2 || str1 < str2);
    }

    char& operator[](int n) {
        return data[n];
    }

    const char& operator[](int n) const {
        return data[n];
    }

    std::size_t Length() const {
        return size;
    }

    std::size_t Size() const {
        return size;
    }

    std::size_t Capacity() const {
        return cap;
    }

    void PushBack(char ch) {
        expand(size + 1);
        data[size++] = ch;
        data[size] = 0;
    }

    void PopBack() {
        if (size > 0)
            data[--size] = 0;
    }

    char& Front() {
        return data[0];
    }

    char& Back() {
        if (size == 0)
            return data[0];
        return data[size - 1];
    }

    const char& Front() const {
        return data[0];
    }

    const char& Back() const {
        if (size == 0)
            return data[0];
        return data[size - 1];
    }

    String& operator+=(const char ch) {
        PushBack(ch);
        return *this;
    }

    String& operator+=(const String &str) {
        expand(size + str.size);
        memcpy(data + size, str.data, str.size);
        size += str.size;
        data[size] = 0;
        return *this;
    }

    String operator+(char ch) const {
        String new_str(size + 1, ch);
        memcpy(new_str.data, data, size);
        return new_str;
    }

    String operator+(const String& str) const {
        String new_str(size + str.size, 0);
        memcpy(new_str.data, data, size);
        memcpy(new_str.data + size, str.data, str.size);
        return new_str;
    }

    std::size_t Find(const String& str) const {
        for (std::size_t i = 0; i + str.size <= size; i++)
            if (memcmp(data + i, str.data, str.size) == 0)
                return i;
        return size;
    }

    std::size_t Rfind(const String& str) const {
        if (str.size > size)
            return size;
        for (std::size_t i = size - str.size + 1; i-- > 0; )
            if (memcmp(data + i, str.data, str.size) == 0)
                return i;
        return size;
    }

    String Substr(std::size_t start, std::size_t count) const {
        return String(data + start, count);
    }

    bool Empty() const {
        return size == 0;
    }

    void Clear() {
        size = 0;
        data[0] = 0;
    }

    void ShrinkToFit() {
        if (cap == size)
            return;
        cap = size;
        reallocate();
    }

    char* Data() {
        return data;
    }

    const char* Data() const {
        return data;
    }
};

inline String operator+(char ch, const String& str) {
    return String(1, ch) + str;
}

inline String operator+(const char* cstr, const String& str) {
    return String(cstr) + str;
}

inline std::istream& operator>>(std::istream& is, String& str) {
    str.Clear();
    is >> std::ws;
    while (is.peek() != EOF && !isspace(is.peek()))
        str.PushBack(is.get());
    return is;
}

inline std::ostream& operator<<(std::ostream& os, const String& str) {
    return os.write(str.Data(), str.Size());
}
