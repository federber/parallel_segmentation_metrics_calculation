#include "utils.hpp"
#include <algorithm>

// Конструктор таймера: запоминаем текущее время
Timer::Timer() : start_(std::chrono::high_resolution_clock::now()) {}

// Вычисляем прошедшее время в секундах с плавающей точкой
double Timer::elapsed() const {
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double>(end - start_).count();
}

bool ends_with(const std::string& str, const std::string& suffix) {
    if (suffix.size() > str.size()) return false;
    return std::equal(suffix.rbegin(), suffix.rend(), str.rbegin());
}