#ifndef COLOR_H
#define COLOR_H

#include "interval.h"
#include "vec3.h"
using color = vec3;

inline double linear_to_gamma(double linear_component) {
    if (linear_component > 0)
        return std::sqrt(linear_component);

    return 0;
}

// Dims a color too bright for the screen until its strongest channel is 1. Cutting each
// channel separately would change the color: a bright orange lamp would turn yellow.
inline color fit_to_screen(const color &c) {
    auto brightest = std::fmax(c.x(), std::fmax(c.y(), c.z()));
    return brightest > 1 ? c / brightest : c;
}

inline void write_color(std::ostream &out, const color &pixel_color) {
    auto fitted = fit_to_screen(pixel_color);
    auto r = fitted.x();
    auto g = fitted.y();
    auto b = fitted.z();

    r = linear_to_gamma(r);
    g = linear_to_gamma(g);
    b = linear_to_gamma(b);
    static const interval intensity(0.000, 0.999);
    int rbyte = int(256 * intensity.clamp(r));
    int gbyte = int(256 * intensity.clamp(g));
    int bbyte = int(256 * intensity.clamp(b));
    // Write out the pixel color components.
    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif
