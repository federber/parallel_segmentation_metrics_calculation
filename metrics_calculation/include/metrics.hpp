#pragma once
#include <cstdint>

// Вычисляет TP, FP, FN
// для класса переднего плана(1) по двум бинарным маскам.
// gt - указатель на данные эталонной маски
// pred - указатель на данные предсказанной маски
// total_pixels - количество сравниваемых пикселей
// tp, fp, fn - выходные параметры (изменяются по ссылке)
void compute_binary_stats(const uint8_t* gt, const uint8_t* pred,
                          int total_pixels,
                          long& tp, long& fp, long& fn);

// Содержит Pixel Accuracy, IoU, Dice из накопленных TP, FP, FN.
struct BinaryResult {
    double pixel_accuracy; // (TP + TN) / total_pixels
    double iou; // TP / (TP+FP+FN)
    double dice; // 2*TP / (2*TP+FP+FN)
};

// Вычисляет все метрики по агрегированной статистике.
BinaryResult compute_metrics(long tp, long fp, long fn, long total_pixels);