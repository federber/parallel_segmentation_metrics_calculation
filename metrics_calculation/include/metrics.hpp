#pragma once
#include <cstdint>

/// Считает TP, FP, FN для класса 1 по паре масок
void compute_binary_stats(const uint8_t* gt, const uint8_t* pred,
                          int total_pixels,
                          long& tp, long& fp, long& fn);

/// Вычисляет Pixel Accuracy, IoU, Dice
struct BinaryResult {
    double pixel_accuracy;
    double iou;
    double dice;
};

BinaryResult compute_metrics(long tp, long fp, long fn, long total_pixels);