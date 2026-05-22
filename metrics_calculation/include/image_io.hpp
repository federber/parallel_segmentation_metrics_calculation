#pragma once
#include <vector>
#include <cstdint>
#include <string>

struct Image {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> data;
};

/// Загружает 8-битный PNG, все ненулевые пиксели становятся 1
Image load_png(const std::string& path);