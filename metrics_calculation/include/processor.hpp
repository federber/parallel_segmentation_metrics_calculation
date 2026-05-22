#pragma once
#include <string>
#include <vector>

struct ImagePair {
    std::string gt_path;
    std::string pred_path;
};

struct DatasetResult {
    double time_seconds;
    int num_pairs;
    double pixel_accuracy;
    double iou;
    double dice;
};

/// Параллельная обработка набора пар (каждый поток берёт свою пару)
DatasetResult process_dataset(const std::vector<ImagePair>& pairs, int num_threads = 0);