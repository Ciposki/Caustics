#ifndef CAMERA_H
#define CAMERA_H

#include "bloom.h"
#include "color.h"
#include "hittable.h"
#include "material.h"
#include "vec3.h"
#include <algorithm>
#include <vector>

// Quality settings from the command line. They replace the scene's own; 0 keeps them.
struct render_options {
    int width = 0;
    int samples = 0;
    int depth = 0;
};
inline render_options options;

// Positions the view and renders the scene to standard output as a PPM image.
class camera {
  public:
    double aspect_ratio = 1.0;  // Ratio of image width over height
    int image_width = 100;      // Rendered image width in pixel count
    int samples_per_pixel = 10; // More samples: less grain, longer render
    int max_depth = 10;         // Maximum number of bounces per ray
    bool sky = false;           // Blue sky gradient; black background if false
    double focus_dist = 10;
    double defocus_angle = 0;
    double bloom_strength = 0;   // Glow around bright areas; 0 turns it off
    double bloom_radius = 0.015; // Spread of the glow, as a fraction of the image width

    double vfov = 90;                  // Vertical view angle (field of view)
    point3 lookfrom = point3(0, 0, 0); // Point camera is looking from
    point3 lookat = point3(0, 0, -1);  // Point camera is looking at
    vec3 vup = vec3(0, 1, 0);          // Camera-relative "up" direction

    void render(const hittable &world) {
        if (options.width > 0)
            image_width = options.width;
        if (options.samples > 0)
            samples_per_pixel = options.samples;
        if (options.depth > 0)
            max_depth = options.depth;

        initialize();

        std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

        // One slot per pixel, stored row after row.
        std::vector<color> framebuffer(image_width * image_height);

        // Threads share the rows between them; each pixel is written only once.
        int rows_done = 0;

#pragma omp parallel for schedule(dynamic)
        for (int j = 0; j < image_height; j++) {
            for (int i = 0; i < image_width; i++) {
                color pixel_color(0, 0, 0);
                for (int sample = 0; sample < samples_per_pixel; sample++) {
                    ray r = get_ray(i, j);
                    pixel_color += ray_color(r, max_depth, world);
                }
                framebuffer[j * image_width + i] = pixel_samples_scale * pixel_color;
            }

#pragma omp critical
            {
                // Only one thread at a time may run this block.
                rows_done++;
                std::clog << "\rProgress: " << (100 * rows_done / image_height) << "% " << std::flush;
            }
        }

        if (bloom_strength > 0) {
            int radius = std::max(1, int(bloom_radius * image_width));
            add_bloom(framebuffer, image_width, image_height, bloom_strength, radius);
        }

        // Back to a single thread: write the pixels in order.
        for (const auto &pixel : framebuffer)
            write_color(std::cout, pixel);

        std::clog << "\rDone.           \n";
    }

  private:
    int image_height; // Rendered image height
    point3 center;    // Camera center
    double pixel_samples_scale;
    point3 pixel00_loc; // Location of pixel 0, 0
    vec3 pixel_delta_u; // Offset to pixel to the right
    vec3 pixel_delta_v; // Offset to pixel below
    vec3 u, v, w, defocus_disk_u, defocus_disk_v;

    void initialize() {
        image_height = int(image_width / aspect_ratio);
        image_height = (image_height < 1) ? 1 : image_height;
        pixel_samples_scale = 1.0 / samples_per_pixel;

        center = lookfrom;

        // Determine viewport dimensions.
        auto theta = degrees_to_radians(vfov);
        auto h = std::tan(theta / 2);
        auto viewport_height = 2 * h * focus_dist;
        auto viewport_width = viewport_height * (double(image_width) / image_height);

        w = unit_vector(lookfrom - lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        vec3 viewport_u = viewport_width * u;   // Vector across viewport horizontal edge
        vec3 viewport_v = viewport_height * -v; // Vector down viewport vertical edge
        // Calculate the horizontal and vertical delta vectors from pixel to pixel.
        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        // Calculate the location of the upper left pixel.
        auto viewport_upper_left = center - (focus_dist * w) - viewport_u / 2 - viewport_v / 2;
        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
        auto lens_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
        defocus_disk_u = lens_radius * u;
        defocus_disk_v = lens_radius * v;
    }

    ray get_ray(int i, int j) const {
        // Construct a ray from the camera center towards a
        // randomly sampled point around the pixel location i, j.

        auto offset = sample_square();
        auto pixel_sample =
            pixel00_loc + ((i + offset.x()) * pixel_delta_u) + ((j + offset.y()) * pixel_delta_v);

        auto ray_origin = center;
        if (defocus_angle > 0) {
            auto p = random_in_unit_disk();
            ray_origin = center + p.x() * defocus_disk_u + p.y() * defocus_disk_v;
        }
        auto ray_direction = pixel_sample - ray_origin;

        return ray(ray_origin, ray_direction);
    }

    vec3 sample_square() const {
        // Returns the vector to a random point in the [-.5,-.5]-[+.5,+.5] unit
        // square.
        return vec3(random_double() - 0.5, random_double() - 0.5, 0);
    }

    color ray_color(const ray &r, int depth, const hittable &world) const {
        if (depth <= 0)
            return color(0, 0, 0);
        hit_record rec;

        if (world.hit(r, interval(0.001, infinity), rec)) {
            ray scattered;
            color attenuation;
            if (rec.mat->scatter(r, rec, attenuation, scattered))
                return rec.mat->emit() + attenuation * ray_color(scattered, depth - 1, world);
            return rec.mat->emit();
        }

        if (!sky)
            return color(0, 0, 0);

        vec3 unit_direction = unit_vector(r.direction());
        auto a = 0.5 * (unit_direction.y() + 1.0);
        return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
    }
};

#endif
