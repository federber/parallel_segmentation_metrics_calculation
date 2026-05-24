#include "metrics.hpp"

void compute_binary_stats(const uint8_t* gt, const uint8_t* pred,
                          int total_pixels,
                          long& tp, long& fp, long& fn) {
    tp = fp = fn = 0;
    for (int i = 0; i < total_pixels; ++i) {
        uint8_t g = gt[i];
        uint8_t p = pred[i];
        if (g == 1 && p == 1)       tp++;
        else if (g == 0 && p == 1)  fp++;
        else if (g == 1 && p == 0)  fn++;
    }
}

BinaryResult compute_metrics(long tp, long fp, long fn, long total_pixels) {
    BinaryResult res;
    long correct = tp + (total_pixels - tp - fp - fn); // TP + TN
    res.pixel_accuracy = (total_pixels > 0) ? static_cast<double>(correct) / total_pixels : 0.0;
    
    // IoU = TP / (TP + FP + FN)
    long denom_iou = tp + fp + fn;
    // Если в эталоне нет пикселей переднего плана, считаем IoU = 1 (идеально)
    res.iou = (denom_iou > 0) ? static_cast<double>(tp) / denom_iou : 1.0;
    
    // Dice = 2*TP / (2*TP + FP + FN)
    long denom_dice = 2 * tp + fp + fn;
    res.dice = (denom_dice > 0) ? static_cast<double>(2 * tp) / denom_dice : 1.0;

    return res;
}