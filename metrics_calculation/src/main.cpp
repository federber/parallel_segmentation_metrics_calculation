#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <filesystem>
#include <algorithm>
#include "processor.hpp"
#include "utils.hpp"

// Возвращает список всех обычных файлов в каталоге с заданным расширением.
// Пути сортируются в алфавитном порядке.
std::vector<std::string> list_files(const std::string& dir, const std::string& ext) {
    std::vector<std::string> files;
    for (const auto& entry : std::filesystem::directory_iterator(dir)) {
        if (entry.is_regular_file() && ends_with(entry.path().string(), ext)) {
            files.push_back(entry.path().string());
        }
    }
    std::sort(files.begin(), files.end());
    return files;
}

int main(int argc, char* argv[]) {
    // Ожидаем две директории: эталонную и с предсказаниями
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <gt_dir> <pred_dir> [num_threads]\n";
        std::cerr << "Example: " << argv[0] << " ./gt ./pred 4\n";
        return 1;
    }

    std::string gt_dir = argv[1];
    std::string pred_dir = argv[2];
    int num_threads = (argc >= 4) ? std::stoi(argv[3]) : 0;

    // Собираем все PNG-файлы из обеих директорий
    std::vector<std::string> gt_files = list_files(gt_dir, ".png");
    std::vector<std::string> pred_files = list_files(pred_dir, ".png");

    if (gt_files.empty() || pred_files.empty()) {
        std::cerr << "Error: no PNG files found in one of the directories.\n";
        return 1;
    }

    // Сопоставляем эталонные файлы с предсказаниями по имени файла
    std::vector<ImagePair> pairs;
    for (const auto& gt_path : gt_files) {
        std::string filename = std::filesystem::path(gt_path).filename().string();
        auto it = std::find_if(pred_files.begin(), pred_files.end(),
            [&](const std::string& p) { return std::filesystem::path(p).filename() == filename; });
        if (it != pred_files.end()) {
            pairs.push_back({gt_path, *it});
        } else {
            std::cerr << "Warning: no prediction for " << filename << std::endl;
        }
    }

    if (pairs.empty()) {
        std::cerr << "Error: no matching image pairs found.\n";
        return 1;
    }

    std::cout << "Processing " << pairs.size() << " pairs";
    if (num_threads > 0) std::cout << " with " << num_threads << " threads";
    std::cout << std::endl;

    DatasetResult result = process_dataset(pairs, num_threads);

    std::cout << "Total time: " << result.time_seconds << " s\n";
    std::cout << "Processed pairs: " << result.num_pairs << "\n";
    std::cout << "Pixel Accuracy: " << result.pixel_accuracy << "\n";
    std::cout << "IoU (class 1): " << result.iou << "\n";
    std::cout << "Dice (class 1): " << result.dice << "\n";

    return 0;
}