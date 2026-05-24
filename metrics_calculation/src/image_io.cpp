#include "image_io.hpp"
#include <png.h>
#include <cstdio>
#include <stdexcept>

Image load_png(const std::string& path) {
    FILE* fp = fopen(path.c_str(), "rb");
    if (!fp) throw std::runtime_error("Cannot open file: " + path);
    
    // Создаём структуры libpng для чтения
    png_structp png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    if (!png_ptr) {
        fclose(fp);
        throw std::runtime_error("png_create_read_struct failed");
    }

    png_infop info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) {
        png_destroy_read_struct(&png_ptr, nullptr, nullptr);
        fclose(fp);
        throw std::runtime_error("png_create_info_struct failed");
    }

    // Настройка обработки ошибок: libpng сделает longjmp сюда при ошибке
    if (setjmp(png_jmpbuf(png_ptr))) {
        png_destroy_read_struct(&png_ptr, &info_ptr, nullptr);
        fclose(fp);
        throw std::runtime_error("Error during reading PNG");
    }

    // Привязываем файл к libpng
    png_init_io(png_ptr, fp);
    png_read_info(png_ptr, info_ptr);

    int width = png_get_image_width(png_ptr, info_ptr);
    int height = png_get_image_height(png_ptr, info_ptr);
    png_byte color_type = png_get_color_type(png_ptr, info_ptr);
    png_byte bit_depth = png_get_bit_depth(png_ptr, info_ptr);

    // Преобразуем изображение к известному формату: 8-битное полутоновое (один канал)
    if (bit_depth == 16) png_set_strip_16(png_ptr);
    if (color_type == PNG_COLOR_TYPE_PALETTE) png_set_palette_to_rgb(png_ptr);

    // Преобразуем RGB или RGBA в оттенки серого
    if (color_type == PNG_COLOR_TYPE_RGB || color_type == PNG_COLOR_TYPE_RGB_ALPHA)
        png_set_rgb_to_gray_fixed(png_ptr, 1, -1, -1);
    if (color_type == PNG_COLOR_TYPE_GRAY_ALPHA)
        png_set_strip_alpha(png_ptr);

    png_read_update_info(png_ptr, info_ptr);

    // Выделяем плоский буфер для данных изображения
    std::vector<uint8_t> data(width * height);
    std::vector<png_bytep> row_pointers(height);
    for (int y = 0; y < height; ++y)
        row_pointers[y] = data.data() + y * width;

    // Читаем всё изображение
    png_read_image(png_ptr, row_pointers.data());
    // Очищаем структуры libpng и закрываем файл
    png_destroy_read_struct(&png_ptr, &info_ptr, nullptr);
    fclose(fp);

    // Нормализация: 0 остаётся 0, любое положительное значение становится 1.
    // Преобразует полутоновую маску сегментации в строго бинарную маску.
    for (auto& p : data)
        if (p > 0) p = 1;

    return Image{width, height, std::move(data)};
}