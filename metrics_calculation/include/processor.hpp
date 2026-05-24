#pragma once
#include <string>
#include <vector>

// Описывает одну пару изображений: пути к эталону и предсказанию.
struct ImagePair {
    std::string gt_path;
    std::string pred_path;
};

// Результат обработки всего набора данных.
struct DatasetResult {
    double time_seconds; // общее WallTime
    int num_pairs; // количество успешно обработанных пар
    double pixel_accuracy;
    double iou;
    double dice;
};

// Обрабатывает все пары изображений параллельно с помощью OpenMP.
// Каждый поток сам загружает свою пару и накапливает локальную статистику.
DatasetResult process_dataset(const std::vector<ImagePair>& pairs, int num_threads = 0);