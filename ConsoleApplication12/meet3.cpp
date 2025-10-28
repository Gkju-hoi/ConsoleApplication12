/* Коллективное творчество группы БВ521 (07.10.2025) */

/*
Домашнее задание:
    +/- заполнять массив значениями
    + сортировать массив
    + определять минимальное и максимальное значение
*/

/*
Создайте класс Array
Класс Array – это класс динамического массива.
Размер массива может быть передан в качестве:
    + параметра
    + задан с помощью вызова функции-члена
Класс должен позволять:
    + отображать содержимое массива
    + изменять размер массива

Класс должен содержать:
    + набор конструкторов (конструктор копирования обязателен)
    + оператор присваивания
    + деструктор
*/
#include <iostream>
#include <algorithm>
#include <ctime>
#include "meet3.h"

myArray::myArray() : myArray(0) {}

myArray::myArray(size_t sizeP)
    : size{ sizeP > max_capacity ? 0 : sizeP } {
    arr = sizeP ? new int[size]() : nullptr;
    //  std::cout << "p_constr called\n";
}

myArray::myArray(const myArray& other)
    : size{ other.size } {
    if (other.size) {
        this->arr = new int[size];
        std::copy(other.arr, other.arr + other.size, this->arr);
    }
    else
        this->arr = nullptr;
    //  std::cout << "copy called\n";
}

myArray& myArray::operator=(const myArray& other) {
    if (this == &other) return *this;
    delete[] arr;
    size = other.size;
    arr = other.size ? new int[size] : nullptr;
    for (size_t i = 0; i < size; i++)
        this->arr[i] = other.arr[i];
    return *this;
}

myArray::~myArray() {
    delete[] arr;
}

void myArray::print() const {
    std::cout << "Массив [" << size << "]: ";
    for (size_t i = 0; i < size; i++)
        std::cout << arr[i] << ' ';
    std::cout << '\n';
}

myArray& myArray::generateValues() {
    for (size_t i = 0; i < size; i++)
        arr[i] = rand() % max_value;
    return *this;
}

myArray& myArray::sizeInit(size_t sizeP) {
    if (0 == size) {
        size = sizeP;
        arr = new int[sizeP]();
    }
    return *this;
}

myArray& myArray::changeSize(size_t sizeP) {
    int* new_arr = (sizeP > max_capacity) ? nullptr : new int[sizeP]();
    if (nullptr == new_arr) {
        std::cerr << "changeSize: память не выделена!\n";
        return *this;
    }
    if (arr) {
        size_t limit = std::min(size, sizeP);
        std::copy(arr, arr + limit, new_arr);
    }
    delete[] arr;
    arr = new_arr;
    size = sizeP;
    return *this;
}

// Новые методы для выполнения задания

myArray& myArray::sort() {
    if (arr && size > 1) {
        std::sort(arr, arr + size);
    }
    return *this;
}

int myArray::findMin() const {
    if (size == 0) {
        std::cerr << "Массив пуст!\n";
        return 0;
    }
    return *std::min_element(arr, arr + size);
}

int myArray::findMax() const {
    if (size == 0) {
        std::cerr << "Массив пуст!\n";
        return 0;
    }
    return *std::max_element(arr, arr + size);
}

int main() {
    std::srand(static_cast<unsigned int>(time(nullptr)));

    std::cout << "=== Тестирование класса myArray ===\n\n";

    // Создание и заполнение массива
    myArray arr1(8);
    arr1.generateValues();
    std::cout << "Исходный массив:\n";
    arr1.print();

    // Поиск минимума и максимума
    std::cout << "Минимальное значение: " << arr1.findMin() << std::endl;
    std::cout << "Максимальное значение: " << arr1.findMax() << std::endl;

    // Сортировка массива
    arr1.sort();
    std::cout << "\nОтсортированный массив:\n";
    arr1.print();

    // Проверка минимума и максимума после сортировки
    std::cout << "Минимальное значение: " << arr1.findMin() << std::endl;
    std::cout << "Максимальное значение: " << arr1.findMax() << std::endl;

    // Тестирование изменения размера
    std::cout << "\n--- Тестирование изменения размера ---\n";
    arr1.changeSize(12).generateValues();
    std::cout << "Массив после увеличения размера:\n";
    arr1.print();

    arr1.changeSize(5);
    std::cout << "Массив после уменьшения размера:\n";
    arr1.print();

    // Тестирование с пустым массивом
    std::cout << "\n--- Тестирование с пустым массивом ---\n";
    myArray emptyArr;
    emptyArr.print();
    emptyArr.findMin(); // Должен вывести сообщение об ошибке
    emptyArr.findMax(); // Должен вывести сообщение об ошибке

    return 0;
}