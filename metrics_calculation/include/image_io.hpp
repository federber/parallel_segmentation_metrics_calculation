#pragma once
#include <vector>
#include <cstdint>
#include <string>


// Представляет бинарное изображение после загрузки.
struct Image {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> data; //массив пикселей (построчно), каждый пиксель 0 или 1.
};

/// Загружает 8-битный PNG, все ненулевые пиксели становятся 1
Image load_png(const std::string& path);