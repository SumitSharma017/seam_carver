# C++ Seam Carver

A lightweight, zero-dependency C++ implementation of the **Seam Carving for Content-Aware Image Rescaling** algorithm (Avidan & Shamir, 2007). 

Instead of traditional cropping or scaling—which can distort key subjects or cut off details—seam carving uses **Dynamic Programming** to find and remove connected 1-pixel-wide paths ("seams") through low-importance areas of an image, leaving subjects intact.

---

## 🌟 Visual Results

| Original Image (1000px Wide) | Seam Carved (700px Wide) |
| :---: | :---: |
| ![Original Monolith Landscape](assets/img0.jpg) | ![Seam Carved Output](assets/output_img0.jpg) |

> **Notice how the background sky and hills contract while the planets, trees, and glowing central monolith stay centered and preserved!**

---

## 🚀 Features

* **Zero External Dependencies:** Built using standard modern C++ and header-only [`stb`](https://github.com/nothings/stb) libraries for JPEG/PNG decoding.
* **Cache-Friendly Data Layout:** Uses a contiguous flat 1D memory array (`std::vector<RGB>`) with flattened index mapping (`y * width + x`) to maximize L1/L2 CPU cache hits.
* **Dual-Gradient Energy Engine:** Measures per-pixel color contrast against neighboring pixels using Euclidean distance across RGB channels.
* **Dynamic Programming Pathfinding:** Computes $O(W \times H)$ minimum-energy paths with $O(H)$ backtracking to identify global optimal seams.
* **CLI Progress Tracking:** Real-time console progress indicator during multi-seam carving iterations.

---

## 🧠 How the Algorithm Works


```

+--------------------+     +-------------------+     +------------------+     +-------------------+
|  Raw Image Input   | --> | Dual-Gradient     | --> | Build DP Cost    | --> | Backtrack Seam    |
|  (JPEG/PNG)        |     | Energy Map        |     | Matrix M[y][x]   |     | Path (Top-Bottom) |
+--------------------+     +-------------------+     +------------------+     +-------------------+
|
+--------------------+                                                              |
| Output Image       | <------------------------------------------------------------+
| (Shrunk Width)     |         Remove Seam Pixels & Repeat Until Target Width
+--------------------+

```

1. **Energy Map Calculation:** For each pixel $(x, y)$, calculate horizontal ($\Delta x$) and vertical ($\Delta y$) color contrast gradients:
   $$E(x, y) = \sqrt{\Delta x^2 + \Delta y^2}$$
2. **Dynamic Programming Matrix:** Accumulate minimum-cost paths from top to bottom:
   $$M[y][x] = E[y][x] + \min\Big(M[y-1][x-1],\; M[y-1][x],\; M[y-1][x+1]\Big)$$
3. **Backtracking:** Find the smallest value on the bottom row $M[\text{height}-1]$ and backtrack upwards to extract the $x$-coordinates of the lowest-energy seam.
4. **Carving:** Delete those specific pixels, shift rows left, and update image metadata until the target width is reached.



---

## 🛠️ Building & Running

### Prerequisites

* A standard C++ compiler with **C++17** support (`g++`, `clang++`, or MSVC).
* `stb_image.h` and `stb_image_write.h` placed inside the `include/` directory.

### 1. Compile

Enable `-O3` compiler optimizations for maximum loop performance:

```bash
g++ -O3 -std=c++17 -Iinclude main.cpp -o seam_carver

```

### 2. Run

Pass the input image, desired output path, and target width (in pixels):

```bash
./seam_carver assets/img_1000x1000.jpg assets/output_700.png 700

```

---

```