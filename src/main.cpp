#include <string>

#include "camera.h"
#include "hittable_list.h"
#include "material.h"
#include "plane.h"
#include "quad.h"
#include "rtweekend.h"
#include "sphere.h"

// The cover scene of "Ray Tracing in One Weekend". The small spheres are placed
// randomly, so the layout is different on every run.
void random_spheres() {
    hittable_list world;

    auto ground = make_shared<lambertian>(color(0.5, 0.5, 0.5));
    world.add(make_shared<sphere>(point3(0, -1000, 0), 1000, ground));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            point3 center(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());
            if ((center - point3(4, 0.2, 0)).length() <= 0.9)
                continue;

            auto choose_mat = random_double();
            shared_ptr<material> mat;
            if(choose_mat<0.3){
              mat = make_shared<diffuse_light>(5*color::random());
            }
            else  if (choose_mat < 0.8)
                mat = make_shared<lambertian>(color::random() * color::random());
            else if (choose_mat < 0.95)
                mat = make_shared<metal>(color::random(0.5, 1), random_double(0, 0.5));
            else
                mat = make_shared<dielectric>(1.5);

            world.add(make_shared<sphere>(center, 0.2, mat));
        }
    }

    world.add(make_shared<sphere>(point3(0, 1, 0), 1.0, make_shared<dielectric>(1.5)));
    world.add(make_shared<sphere>(point3(-4, 1, 0), 1.0, make_shared<lambertian>(color(0.4, 0.2, 0.1))));
    world.add(make_shared<sphere>(point3(4, 1, 0), 1.0, make_shared<metal>(color(0.7, 0.6, 0.5), 0.0)));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1200;
    cam.samples_per_pixel = 1000;
    cam.max_depth = 50;
    cam.bloom_strength = 0.25;
    cam.bloom_radius   = 0.015;
    cam.sky = false;

    cam.vfov = 20;
    cam.lookfrom = point3(13, 2, 3);
    cam.lookat = point3(0, 0, 0);
    cam.vup = vec3(0, 1, 0);

    cam.render(world);
}

// Three spheres on a plane, lit by a quad lamp.
void three_spheres() {
    hittable_list world;

    auto ground = make_shared<lambertian>(color(0.7, 0.5, 0.5));
    world.add(make_shared<plane>(point3(0, -1.5, 0), vec3(0, 1, 0), ground));

    auto glass = make_shared<dielectric>(1.5);
    world.add(make_shared<sphere>(point3(-2.5, 0, -2), 1.0, glass));

    auto light = make_shared<diffuse_light>(color(5, 5, 5));
    world.add(make_shared<quad>(point3(0, 10, -2), vec3(4.0, 0, 0), vec3(0, 0, 3.0), light));

    auto matte = make_shared<lambertian>(color(0.7, 0.2, 0.2));
    world.add(make_shared<sphere>(point3(2.5, 0, -2), 1.0, matte));

    auto mirror = make_shared<metal>(color(0.7, 0.2, 0.2), 0);
    world.add(make_shared<sphere>(point3(0, 0, -2), 1.0, mirror));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 800;
    cam.samples_per_pixel = 1000;
    cam.max_depth = 50;
    cam.bloom_strength = 0.1;

    cam.vfov = 20;
    cam.lookfrom = point3(0, 5, 10);
    cam.lookat = point3(0, 0, -2);
    cam.vup = vec3(0, 1, 0);

    cam.render(world);
}

// A 10 x 10 x 10 room, open towards the camera (z = 10).
void cornell_box() {
    hittable_list world;

    auto white = make_shared<lambertian>(color(0.73, 0.73, 0.73));
    auto red = make_shared<lambertian>(color(0.65, 0.05, 0.05));
    auto green = make_shared<lambertian>(color(0.12, 0.45, 0.15));
    auto light = make_shared<diffuse_light>(color(12, 12, 12));
    auto glass = make_shared<dielectric>(1.5);
    auto mirror = make_shared<metal>(color(0.8, 0.8, 0.8), 0.0);

    // Each quad: a corner, then the two edges starting from it.
    // In order: floor, ceiling, back wall, left wall, right wall.
    world.add(make_shared<quad>(point3(0, 0, 0), vec3(10, 0, 0), vec3(0, 0, 10), white));
    world.add(make_shared<quad>(point3(0, 10, 0), vec3(10, 0, 0), vec3(0, 0, 10), white));
    world.add(make_shared<quad>(point3(0, 0, 0), vec3(10, 0, 0), vec3(0, 10, 0), white));
    world.add(make_shared<quad>(point3(0, 0, 0), vec3(0, 10, 0), vec3(0, 0, 10), red));
    world.add(make_shared<quad>(point3(10, 0, 0), vec3(0, 10, 0), vec3(0, 0, 10), green));

    // Lamp, just below the ceiling so the two don't overlap.
    world.add(make_shared<quad>(point3(3.5, 9.99, 3.5), vec3(3, 0, 0), vec3(0, 0, 3), light));

    // Centre height = radius, so both spheres rest on the floor.
    world.add(make_shared<sphere>(point3(3, 2, 3), 2.0, mirror));
    world.add(make_shared<sphere>(point3(7, 2, 6), 2.0, glass));

    camera cam;

    cam.aspect_ratio = 1.0;
    cam.image_width = 1080;
    cam.samples_per_pixel = 1000;
    cam.max_depth = 50;
    cam.bloom_strength = 0.04;

    cam.vfov = 40;
    cam.lookfrom = point3(5, 5, 24.4);
    cam.lookat = point3(5, 5, 0);
    cam.vup = vec3(0, 1, 0);

    cam.render(world);
}

int main(int argc, char *argv[]) {
    std::string scene = argc > 1 ? argv[1] : "cornell";

    if (scene == "cornell")
        cornell_box();
    else if (scene == "spheres")
        three_spheres();
    else if (scene == "random")
        random_spheres();
    else {
        std::cerr << "Unknown scene: " << scene << "\n"
                  << "Usage: caustic [cornell|spheres|random] > image.ppm\n";
        return 1;
    }
}
