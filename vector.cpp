#include "vector.h"

template<typename T>
typename std::remove_reference<T>::type&& my_move(T&& arg) {
    return static_cast<typename std::remove_reference<T>::type&&>(arg);
}
void Vector::reallocate_vector(unsigned long long newCapacity) 
{
    unsigned long long* newData = new unsigned long long[newCapacity];
    // Move elements to new array
    for (unsigned long long i = 0; i < vectorSize; ++i) 
    {
        //newData[i] = data[i]; 
        newData[i] = data[i];
       // newData[i] = my_move(data[i]);
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}


Vector::Vector() : data(nullptr), vectorSize(0), capacity(0) 
{}

Vector::Vector(unsigned long long size) : vectorSize(size), capacity(2 * size)// data(nullptr)//data(new unsigned long long[capacity])
{
    data = new unsigned long long[capacity];
}

Vector::Vector(unsigned long long size, unsigned long long value) : vectorSize(0), capacity(2*size)
{
    data = new unsigned long long[capacity]{value};
}

Vector::~Vector()
{
    delete[] data;
}

void Vector::push_back(unsigned long long value)
{
    if (vectorSize == capacity)
    {
        reallocate_vector(capacity == 0 ? 1 : capacity * 4);
    }
    data[vectorSize++] = value;
    //vectorSize++;
}

void Vector::setElement(unsigned long long index, unsigned long long value)
{
    data[index] = value;
}

unsigned long long Vector::operator[](unsigned long long index)
{
    return data[index];
}

const unsigned long long Vector::operator[](unsigned long long index) const
{
    return data[index];
}

unsigned long long Vector::getSize() const
{
    return vectorSize;
}

unsigned long long Vector::getCapacity() const
{
    return capacity;
}

void Vector::setSize(unsigned long long value)
{
    vectorSize = value;
}

void Vector::clear()
{
    delete[] data;
    data = nullptr;
    vectorSize = 0;
    capacity = 0;
}

void Vector::display()
{
    for (unsigned long long i = 0; i < vectorSize; ++i)
    {
        std::cout << data[i] << " ";
    }
    std::cout << "\n";
}