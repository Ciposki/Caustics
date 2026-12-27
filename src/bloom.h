#ifndef BLOOM_H
#define BLOOM_H

#include "color.h"
#include <vector>

// Replaces each pixel of one row or column with the average of its neighbors.
// stride is the distance between two pixels: 1 along a row, image width along a column.
inline void blur_line(std::vector<color> &image, int start, int stride, int count, int radius) {
    std::vector<color> line(count);
    for (int k = 0; k < count; k++)
        line[k] = image[start + k * stride];

    // Slide a window along the line: add the pixel entering it, drop the one leaving.
    color sum(0, 0, 0);
    for (int k = 0; k < radius && k < count; k++)
        sum += line[k];

    for (int k = 0; k < count; k++) {
        if (k + radius < count)
            sum += line[k + radius];
        if (k - radius - 1 >= 0)
            sum += -line[k - radius - 1];
        image[start + k * stride] = sum / (2 * radius + 1);
    }
}

// Makes bright areas glow, as they do through a real lens.
inline void add_bloom(std::vector<color> &image, int width, int height, double strength, int radius) {
    // Keep only the light too bright for the screen to show (above 1).
    std::vector<color> glow(image.size());
    for (size_t k = 0; k < image.size(); k++)
        for (int c = 0; c < 3; c++)
            glow[k][c] = std::fmax(0.0, image[k][c] - 1.0);

    // Three passes of a simple average look like a smooth, round blur.
    for (int pass = 0; pass < 3; pass++) {
        for (int j = 0; j < height; j++)
            blur_line(glow, j * width, 1, width, radius);
        for (int i = 0; i < width; i++)
            blur_line(glow, i, width, height, radius);
    }

    for (size_t k = 0; k < image.size(); k++)
        image[k] += strength * glow[k];
}

#endif
