#pragma once
#include <string>

class StringArray
{
private:
    struct MyString
    {
        size_t length;
        char* str;
    };

    size_t size;
    size_t capacity;
    MyString* data;

    void copyString(MyString& dest, const MyString& src);

public:
    StringArray();
    StringArray(size_t capacityValue);
    StringArray(const StringArray& other);
    ~StringArray();

    size_t getSize() const;
    size_t getCapacity() const;

    std::string getAt(size_t index) const;
    bool setAt(size_t index, const std::string& value);

    bool Init(size_t capacityValue);

    bool Read();
    void Display() const;
    void DisplayAt(size_t index) const;
    std::string toString() const;

    StringArray elementWiseConcat(const StringArray& other) const;
    StringArray mergeUnique(const StringArray& other) const;
};