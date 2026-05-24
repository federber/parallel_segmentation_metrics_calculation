#include "processor.hpp"
#include "image_io.hpp"
#include "metrics.hpp"
#include "utils.hpp"
#include <iostream>
#include <stdexcept>
#include <omp.h>

DatasetResult process_dataset(const std::vector<ImagePair>& pairs, int num_threads) {
    // Устанавливаем количество потоков OpenMP, если запрошено (0 оставляет системе)
    if (num_threads > 0)
        omp_set_num_threads(num_threads);

    // Глобальные аккумуляторы (будут обновляться внутри критических секций)
    long global_tp = 0, global_fp = 0, global_fn = 0, global_pixels = 0;
    int processed = 0;
    Timer timer; // запускаем замер времени

    // Параллельная область – каждый поток работает над своей частью пар
    #pragma omp parallel
    {
        long local_tp = 0, local_fp = 0, local_fn = 0, local_pixels = 0;
        int local_processed = 0;

        // Распределяем итерации цикла между потоками динамически
        #pragma omp for schedule(dynamic) nowait
        for (int i = 0; i < static_cast<int>(pairs.size()); ++i) {
            const auto& pair = pairs[i];
            try {
                // Каждый поток загружает свою пару
                Image gt = load_png(pair.gt_path);
                Image pred = load_png(pair.pred_path);

                // Проверяем совпадение размеров, иначе пропускаем пару
                if (gt.width != pred.width || gt.height != pred.height) {
                    std::cerr << "Size mismatch: " << pair.gt_path << " vs " << pair.pred_path << std::endl;
                    continue;
                }

                long tp, fp, fn;
                compute_binary_stats(gt.data.data(), pred.data.data(),
                                     gt.width * gt.height, tp, fp, fn);
                local_tp += tp;
                local_fp += fp;
                local_fn += fn;
                local_pixels += gt.width * gt.height;
                local_processed++;

            } catch (const std::exception& e) {
                std::cerr << "Error processing " << pair.gt_path << ": " << e.what() << std::endl;
            }
        }

        // Сливаем локальные результаты потока в глобальные переменные
        // Критическая секция гарантирует, что только один поток обновляет глобальные данные за раз
        #pragma omp critical
        {
            global_tp += local_tp;
            global_fp += local_fp;
            global_fn += local_fn;
            global_pixels += local_pixels;
            processed += local_processed;
        }
    }

    double elapsed = timer.elapsed();
    BinaryResult br = compute_metrics(global_tp, global_fp, global_fn, global_pixels);

    DatasetResult result;
    result.time_seconds = elapsed;
    result.num_pairs = processed;
    result.pixel_accuracy = br.pixel_accuracy;
    result.iou = br.iou;
    result.dice = br.dice;
    return result;
}