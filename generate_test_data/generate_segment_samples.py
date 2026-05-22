import os
import numpy as np
from PIL import Image

WIDTH, HEIGHT = 2000, 2000
NUM_CLASSES = 2             # 0 и 1
NUM_PAIRS = 100
NOISE_PROB = 0.1
OUTPUT_DIR = "test_data"
GT_DIR = os.path.join(OUTPUT_DIR, "gt")
PRED_DIR = os.path.join(OUTPUT_DIR, "pred")

os.makedirs(GT_DIR, exist_ok=True)
os.makedirs(PRED_DIR, exist_ok=True)
np.random.seed(42)

for i in range(NUM_PAIRS):
    gt_mask = np.random.randint(0, NUM_CLASSES, size=(HEIGHT, WIDTH), dtype=np.uint8)

    if i < 2:
        pred_mask = gt_mask.copy()
    else:
        pred_mask = gt_mask.copy()
        noise = np.random.rand(HEIGHT, WIDTH) < NOISE_PROB
        random_labels = np.random.randint(0, NUM_CLASSES, size=(HEIGHT, WIDTH), dtype=np.uint8)
        pred_mask[noise] = random_labels[noise]


    gt_vis  = (gt_mask * 255).astype(np.uint8)
    pred_vis = (pred_mask * 255).astype(np.uint8)

    gt_img  = Image.fromarray(gt_vis, mode='L')
    pred_img = Image.fromarray(pred_vis, mode='L')

    filename = f"mask_{i:04d}.png"
    gt_img.save(os.path.join(GT_DIR, filename))
    pred_img.save(os.path.join(PRED_DIR, filename))


print(f"\nДанные в '{OUTPUT_DIR}'.")
