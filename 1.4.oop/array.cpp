#include "array.h"
#include <iostream>
#include <cstring>
#include <sstream>

using namespace std;

void StringArray::copyString(MyString& dest, const MyString& src)
{
    dest.length = src.length;

    dest.str = new char[dest.length + 1];

    strcpy_s(dest.str, dest.length + 1, src.str);
}

StringArray::StringArray()
{
    size = 0;
    capacity = 0;
    data = nullptr;
}

StringArray::StringArray(size_t capacityValue)
{
    data = nullptr;
    size = 0;
    capacity = 0;

    Init(capacityValue);
}

StringArray::StringArray(const StringArray& other)
{
    size = 0;
    capacity = 0;
    data = nullptr;

    if (other.data == nullptr || other.capacity == 0 || other.size == 0)
        return;

    capacity = other.capacity;
    size = other.size;

    data = new MyString[capacity];

    for (size_t i = 0; i < size; i++)
        copyString(data[i], other.data[i]);
}

StringArray::~StringArray()
{
    if (data != nullptr)
    {
        for (size_t i = 0; i < size; i++)
            delete[] data[i].str;

        delete[] data;
    }
}

bool StringArray::Init(size_t capacityValue)
{
    if (capacityValue == 0)
        return false;

    if (data != nullptr)
    {
        for (size_t i = 0; i < size; i++)
            delete[] data[i].str;

        delete[] data;
    }

    capacity = capacityValue;
    size = 0;

    data = new MyString[capacity];

    return true;
}

size_t StringArray::getSize() const { return size; }
size_t StringArray::getCapacity() const { return capacity; }

string StringArray::getAt(size_t index) const
{
    if (data == nullptr || index >= size)
        return "";

    return string(data[index].str);
}

bool StringArray::setAt(size_t index, const string& value)
{
    if (data == nullptr)
        return false;

    if (index >= capacity)
        return false;

    if (index < size)
        delete[] data[index].str;

    data[index].length = static_cast<size_t>(value.length());

    data[index].str = new char[data[index].length + 1];

    strcpy_s(data[index].str,
        data[index].length + 1,
        value.c_str());

    if (index >= size)
        size = index + 1;

    return true;
}

bool StringArray::Read()
{
    if (data == nullptr)
        return false;

    cout << "Enter number of elements: ";

    size_t n;

    if (!(cin >> n) || n > capacity)
        return false;

    cin.ignore();

    size = 0;

    for (size_t i = 0; i < n; i++)
    {
        string temp;

        cout << "Element [" << i << "]: ";
        getline(cin, temp);

        setAt(i, temp);
    }

    return true;
}

void StringArray::Display() const
{
    if (data == nullptr)
        return;

    for (size_t i = 0; i < size; i++)
        cout << "[" << i << "] " << data[i].str << endl;
}

void StringArray::DisplayAt(size_t index) const
{
    if (data == nullptr || index >= size)
    {
        cout << "Index out of range!\n";
        return;
    }

    cout << data[index].str << endl;
}

string StringArray::toString() const
{
    if (data == nullptr)
        return "{}";

    stringstream ss;

    ss << "{ ";

    for (size_t i = 0; i < size; i++)
    {
        ss << data[i].str;

        if (i != size - 1)
            ss << ", ";
    }

    ss << " }";

    return ss.str();
}

StringArray StringArray::elementWiseConcat(const StringArray& other) const
{
    size_t minSize = (size < other.size) ? size : other.size;

    StringArray result(minSize);

    for (size_t i = 0; i < minSize; i++)
    {
        string combined =
            string(data[i].str) +
            string(other.data[i].str);

        result.setAt(i, combined);
    }

    return result;
}

StringArray StringArray::mergeUnique(const StringArray& other) const
{
    StringArray result(size + other.size);

    size_t index = 0;

    for (size_t i = 0; i < size; i++)
        result.setAt(index++, data[i].str);

    for (size_t j = 0; j < other.size; j++)
    {
        bool exists = false;

        for (size_t i = 0; i < size; i++)
        {
            if (strcmp(other.data[j].str,
                data[i].str) == 0)
            {
                exists = true;
                break;
            }
        }

        if (!exists)
            result.setAt(index++, other.data[j].str);
    }

    return result;
}