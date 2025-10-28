#pragma once
#include <algorithm>

class myArray {
private:
    int* arr;
    size_t size;
    static const size_t max_capacity{ 10000 };  // capacity (англ.) - вместимость
    static const int max_value{ 100 };          // value (англ.) - значение

public:
    explicit myArray();                         // конструткор по умолчанию
    explicit myArray(size_t);                   // конструктор с параметром
    myArray(const myArray&);                    // конструктор копирования
    myArray& operator=(const myArray&);         // оператор присваивания
    ~myArray();                                 // деструктор


    void print() const;                         // вывод массива на экран
    myArray& generateValues();                  // заполнение массива
    myArray& sizeInit(size_t);                  // выделение памяти для пустого (!) экземпляра
    myArray& changeSize(size_t);                // изменение размера массива

    // Новые методы для выполнения задания
    myArray& sort();                            // сортировка массива
    int findMin() const;                        // поиск минимального значения
    int findMax() const;                        // поиск максимального значения
    size_t getSize() const { return size; }     // получение размера массива
};