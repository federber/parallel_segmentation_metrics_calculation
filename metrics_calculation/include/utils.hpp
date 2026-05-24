#pragma once
#include <string>
#include <chrono>

class Timer {
public:
    Timer(); // запускает отсчёт
    double elapsed() const; // возвращает секунды с момента создания
private:
    std::chrono::high_resolution_clock::time_point start_;
};

// Проверяет, заканчивается ли строка заданным суффиксом
bool ends_with(const std::string& str, const std::string& suffix);