#ifndef SCENES_H
#define SCENES_H

#include "camera.h"
#include "hittable_list.h"
#include "material.h"
#include "plane.h"
#include "quad.h"
#include "rtweekend.h"
#include "sphere.h"
#include "triangle.h"

// The cover scene of "Ray Tracing in One Weekend". The small spheres are placed
// randomly, so the layout is different on every run.
inline void random_spheres() {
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
            if (choose_mat < 0.3) {
                mat = make_shared<diffuse_light>(5 * color::random());
            } else if (choose_mat < 0.8)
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
    cam.bloom_radius = 0.015;
    cam.sky = false;

    cam.vfov = 20;
    cam.lookfrom = point3(13, 2, 3);
    cam.lookat = point3(0, 0, 0);
    cam.vup = vec3(0, 1, 0);

    cam.render(world);
}

// Three spheres on a plane, lit by a quad lamp.
inline void three_spheres() {
    hittable_list world;

    auto ground = make_shared<lambertian>(color(1.0, 1.0, 1.0));
    world.add(make_shared<plane>(point3(0, -1.5, 0), vec3(0, 1, 0), ground));

    auto glass = make_shared<dielectric>(1.5);
    world.add(make_shared<sphere>(point3(-2.5, 0, -2), 1.0, glass));

    auto light = make_shared<diffuse_light>(color(15, 15, 15));
    world.add(make_shared<quad>(point3(0, 10, -2), vec3(4.0, 0, 0), vec3(0, 0, 3.0), light));

    auto matte = make_shared<plastic>(color(1.0, 0.0, 0.0));
    world.add(make_shared<sphere>(point3(2.5, 0, -2), 1.0, matte));

    auto mirror = make_shared<metal>(color(0.7, 0.2, 0.2), 0);
    world.add(make_shared<sphere>(point3(0, 0, -2), 1.0, mirror));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 2256;
    cam.samples_per_pixel = 100;
    cam.max_depth = 50;
    cam.bloom_strength = 0.1;

    cam.vfov = 20;
    cam.lookfrom = point3(0, 5, 10);
    cam.lookat = point3(0, 0, -2);
    cam.vup = vec3(0, 1, 0);

    cam.render(world);
}

// Adds a pyramid standing on a square base, turned by an angle in degrees. The base is left out.
inline void add_pyramid(hittable_list &world, const point3 &base_center, double width, double height,
                        double angle, shared_ptr<material> mat) {
    point3 top = base_center + vec3(0, height, 0);
    double reach = width / std::sqrt(2.0); // from the center to a corner

    // Each side joins the top to two neighboring corners of the base.
    auto corner = [&](int k) {
        double turn = degrees_to_radians(angle + 45 + 90 * k);
        return base_center + reach * vec3(std::cos(turn), 0, std::sin(turn));
    };
    for (int k = 0; k < 4; k++)
        world.add(make_shared<triangle>(top, corner(k) - top, corner(k + 1) - top, mat));
}

// A 10 x 10 x 10 room, open towards the camera (z = 10).
inline void cornell_box() {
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

    // White plastic pyramid in front of the mirror, tinted by the red wall.
    auto white_plastic = make_shared<plastic>(color(0.8, 0.8, 0.8));
    add_pyramid(world, point3(2.5, 0, 7.5), 2.4, 2.4, 25, white_plastic);

    camera cam;

    cam.aspect_ratio = 1.0;
    cam.image_width = 1000;
    cam.samples_per_pixel = 2000;
    cam.max_depth = 50;
    cam.bloom_strength = 0.04;
    cam.defocus_angle = 5.5;
    cam.focus_dist = 16.4;

    cam.vfov = 40;
    cam.lookfrom = point3(5, 5, 24.4);
    cam.lookat = point3(5, 5, 0);
    cam.vup = vec3(0, 1, 0);

    cam.render(world);
}

// Adds a box standing between two opposite corners. The bottom is left out.
inline void add_box(hittable_list &world, const point3 &min, const point3 &max, shared_ptr<material> mat) {
    vec3 x(max.x() - min.x(), 0, 0), y(0, max.y() - min.y(), 0), z(0, 0, max.z() - min.z());

    world.add(make_shared<quad>(min, x, y, mat));     // back
    world.add(make_shared<quad>(min + z, x, y, mat)); // front
    world.add(make_shared<quad>(min, z, y, mat));     // left
    world.add(make_shared<quad>(min + x, z, y, mat)); // right
    world.add(make_shared<quad>(min + y, x, z, mat)); // top
}

// Glass spheres focusing a small, strong lamp onto a white floor.
inline void caustics() {
    hittable_list world;

    auto white = make_shared<lambertian>(color(0.73, 0.73, 0.73));
    auto glass = make_shared<dielectric>(1.5);
    auto light = make_shared<diffuse_light>(color(60, 54, 45));

    world.add(make_shared<plane>(point3(0, 0, 0), vec3(0, 1, 0), white));

    // Behind the spheres, so the light is thrown towards the camera.
    world.add(make_shared<quad>(point3(-4, 10, -7), vec3(2, 0, 0), vec3(0, 0, 2), light));

    // Some float: glass focuses light about half a radius below itself.
    world.add(make_shared<sphere>(point3(-2.8, 1.5, 0), 1.0, glass));
    world.add(make_shared<sphere>(point3(0.4, 1.5, -1.2), 1.5, glass));
    world.add(make_shared<sphere>(point3(3.2, 1.2, 0), 0.8, glass));
    world.add(make_shared<sphere>(point3(-0.9, 0.5, 1.8), 0.5, glass));
    world.add(make_shared<sphere>(point3(1.4, 0.4, 2.2), 0.4, glass));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1280;
    cam.samples_per_pixel = 1000;
    cam.max_depth = 50;
    cam.bloom_strength = 0.05;

    cam.vfov = 32;
    cam.lookfrom = point3(0, 5, 11);
    cam.lookat = point3(0.3, 0.8, 0);

    cam.render(world);
}

// Glowing spheres between two facing mirrors, repeated into the distance.
inline void mirrors() {
    hittable_list world;

    auto ground = make_shared<lambertian>(color(0.4, 0.4, 0.45));
    auto mirror = make_shared<metal>(color(0.92, 0.95, 0.93), 0.0);
    auto pink = make_shared<diffuse_light>(color(5, 0.8, 2.5));
    auto blue = make_shared<diffuse_light>(color(0.6, 1.8, 5));
    auto amber = make_shared<diffuse_light>(color(5, 2.4, 0.5));

    world.add(make_shared<plane>(point3(0, 0, 0), vec3(0, 1, 0), ground));

    // The camera stands between the two mirrors.
    world.add(make_shared<quad>(point3(-10, 0, -3), vec3(20, 0, 0), vec3(0, 5, 0), mirror));
    world.add(make_shared<quad>(point3(-10, 0, 5), vec3(20, 0, 0), vec3(0, 5, 0), mirror));

    world.add(make_shared<sphere>(point3(-1.6, 0.5, -1), 0.5, pink));
    world.add(make_shared<sphere>(point3(0, 0.5, 0.3), 0.5, blue));
    world.add(make_shared<sphere>(point3(1.5, 0.5, -1.4), 0.5, amber));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1280;
    cam.samples_per_pixel = 500;
    cam.max_depth = 100; // Light bounces between the mirrors many times
    cam.bloom_strength = 0.15;

    cam.vfov = 45;
    cam.lookfrom = point3(1.6, 1.8, 4.7);
    cam.lookat = point3(-0.2, 0.9, -3);

    cam.render(world);
}

// A dark room with thin glowing strips and a shiny floor.
inline void neon() {
    hittable_list world;

    auto wall = make_shared<lambertian>(color(0.25, 0.25, 0.3));
    auto ground = make_shared<metal>(color(0.5, 0.5, 0.55), 0.08);
    auto pink = make_shared<diffuse_light>(color(12, 1, 6));
    auto blue = make_shared<diffuse_light>(color(1, 4, 14));
    auto mirror = make_shared<metal>(color(0.9, 0.9, 0.9), 0.0);
    auto glass = make_shared<dielectric>(1.5);
    auto matte = make_shared<lambertian>(color(0.7, 0.7, 0.7));

    world.add(make_shared<plane>(point3(0, 0, 0), vec3(0, 1, 0), ground));
    world.add(make_shared<quad>(point3(-6, 0, -6), vec3(12, 0, 0), vec3(0, 8, 0), wall));
    world.add(make_shared<quad>(point3(-6, 0, -6), vec3(0, 0, 16), vec3(0, 8, 0), wall));
    world.add(make_shared<quad>(point3(6, 0, -6), vec3(0, 0, 16), vec3(0, 8, 0), wall));

    // Pink frame on the back wall: bottom, top, left, right.
    world.add(make_shared<quad>(point3(-3, 0.6, -5.95), vec3(6, 0, 0), vec3(0, 0.15, 0), pink));
    world.add(make_shared<quad>(point3(-3, 4.6, -5.95), vec3(6, 0, 0), vec3(0, 0.15, 0), pink));
    world.add(make_shared<quad>(point3(-3, 0.75, -5.95), vec3(0.15, 0, 0), vec3(0, 3.85, 0), pink));
    world.add(make_shared<quad>(point3(2.85, 0.75, -5.95), vec3(0.15, 0, 0), vec3(0, 3.85, 0), pink));

    // Blue strips on both side walls.
    for (double z : {-4.0, -1.0, 2.0}) {
        world.add(make_shared<quad>(point3(-5.95, 0.6, z), vec3(0, 0, 0.25), vec3(0, 4.15, 0), blue));
        world.add(make_shared<quad>(point3(5.95, 0.6, z), vec3(0, 0, 0.25), vec3(0, 4.15, 0), blue));
    }

    world.add(make_shared<sphere>(point3(0, 1.2, -2), 1.2, mirror));
    world.add(make_shared<sphere>(point3(-2.3, 0.7, -0.6), 0.7, matte));
    world.add(make_shared<sphere>(point3(2.3, 0.7, -0.6), 0.7, glass));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1280;
    cam.samples_per_pixel = 1000;
    cam.max_depth = 50;
    cam.bloom_strength = 0.12;

    cam.vfov = 40;
    cam.lookfrom = point3(0, 1.9, 9);
    cam.lookat = point3(0, 1.9, -3);

    cam.render(world);
}

// Adds a hollow glass sphere: an air sphere inside a slightly larger glass one.
inline void add_bubble(hittable_list &world, const point3 &center, double radius) {
    world.add(make_shared<sphere>(center, radius, make_shared<dielectric>(1.5)));
    world.add(make_shared<sphere>(center, 0.96 * radius, make_shared<dielectric>(1.0 / 1.5)));
}

// Hollow glass bubbles floating in daylight over a few colored spheres.
inline void bubbles() {
    hittable_list world;

    auto ground = make_shared<lambertian>(color(0.35, 0.5, 0.4));
    auto coral = make_shared<lambertian>(color(0.85, 0.3, 0.2));
    auto yellow = make_shared<lambertian>(color(0.9, 0.7, 0.2));
    auto violet = make_shared<lambertian>(color(0.4, 0.25, 0.7));

    world.add(make_shared<plane>(point3(0, 0, 0), vec3(0, 1, 0), ground));
    world.add(make_shared<sphere>(point3(-5.2, 0.9, -4), 0.9, coral));
    world.add(make_shared<sphere>(point3(0.4, 0.7, -3), 0.7, yellow));
    world.add(make_shared<sphere>(point3(5.4, 1.1, -5), 1.1, violet));

    add_bubble(world, point3(-1.8, 2.0, 0), 1.3);
    add_bubble(world, point3(1.7, 1.6, 0.8), 0.9);
    add_bubble(world, point3(0.5, 3.7, -1), 0.8);
    add_bubble(world, point3(3.6, 3.3, -0.5), 0.7);
    add_bubble(world, point3(-4.2, 3.6, -1), 0.6);
    add_bubble(world, point3(-0.1, 0.7, 2.2), 0.4);
    add_bubble(world, point3(3.4, 0.8, 1.6), 0.35);

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1280;
    cam.samples_per_pixel = 500;
    cam.max_depth = 50;
    cam.sky = true;

    cam.vfov = 35;
    cam.lookfrom = point3(0, 2.2, 10);
    cam.lookat = point3(0, 2.1, 0);

    cam.render(world);
}

// A huge sun sinking behind dark spheres, mirrored in a water-like floor.
inline void sunset() {
    hittable_list world;

    auto water = make_shared<metal>(color(0.6, 0.5, 0.55), 0.12);
    auto sun = make_shared<diffuse_light>(color(6, 1.7, 0.35));
    auto dark = make_shared<lambertian>(color(0.15, 0.12, 0.15));
    auto mirror = make_shared<metal>(color(0.8, 0.8, 0.8), 0.0);
    auto glass = make_shared<dielectric>(1.5);

    world.add(make_shared<plane>(point3(0, 0, 0), vec3(0, 1, 0), water));

    // Its lower part is hidden below the horizon.
    world.add(make_shared<sphere>(point3(0, 12, -150), 30, sun));

    world.add(make_shared<sphere>(point3(-2.4, 1.1, -2), 1.1, dark));
    world.add(make_shared<sphere>(point3(-0.6, 0.5, 0.6), 0.5, dark));
    world.add(make_shared<sphere>(point3(1, 0.8, -1), 0.8, glass));
    world.add(make_shared<sphere>(point3(3, 0.9, -2.5), 0.9, mirror));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1280;
    cam.samples_per_pixel = 500;
    cam.max_depth = 50;
    cam.bloom_strength = 0.12;
    cam.bloom_radius = 0.03;

    cam.vfov = 35;
    cam.lookfrom = point3(0, 1.5, 9);
    cam.lookat = point3(0, 2, 0);

    cam.render(world);
}

// A bright room with colored panels, a wall mirror and spheres on pedestals.
inline void gallery() {
    hittable_list world;

    auto white = make_shared<lambertian>(color(0.78, 0.77, 0.74));
    auto wood = make_shared<lambertian>(color(0.45, 0.28, 0.16));
    auto red = make_shared<lambertian>(color(0.7, 0.08, 0.06));
    auto yellow = make_shared<lambertian>(color(0.85, 0.6, 0.08));
    auto blue = make_shared<lambertian>(color(0.06, 0.15, 0.5));
    auto green = make_shared<lambertian>(color(0.08, 0.4, 0.25));
    auto mirror = make_shared<metal>(color(0.9, 0.9, 0.9), 0.0);
    auto gold = make_shared<metal>(color(0.9, 0.65, 0.3), 0.1);
    auto glass = make_shared<dielectric>(1.5);
    auto light = make_shared<diffuse_light>(color(9, 8.5, 7.5));

    // In order: floor, ceiling, back wall, wall behind the camera, left wall, right wall.
    world.add(make_shared<quad>(point3(-6, 0, -5), vec3(12, 0, 0), vec3(0, 0, 13), wood));
    world.add(make_shared<quad>(point3(-6, 5, -5), vec3(12, 0, 0), vec3(0, 0, 13), white));
    world.add(make_shared<quad>(point3(-6, 0, -5), vec3(12, 0, 0), vec3(0, 5, 0), white));
    world.add(make_shared<quad>(point3(-6, 0, 8), vec3(12, 0, 0), vec3(0, 5, 0), white));
    world.add(make_shared<quad>(point3(-6, 0, -5), vec3(0, 0, 13), vec3(0, 5, 0), white));
    world.add(make_shared<quad>(point3(6, 0, -5), vec3(0, 0, 13), vec3(0, 5, 0), white));

    // Two ceiling lamps.
    world.add(make_shared<quad>(point3(-4, 4.98, -2.5), vec3(3, 0, 0), vec3(0, 0, 3), light));
    world.add(make_shared<quad>(point3(1, 4.98, -2.5), vec3(3, 0, 0), vec3(0, 0, 3), light));

    // Panels on the back wall, one on the right wall, and a mirror on the left wall.
    world.add(make_shared<quad>(point3(-4.8, 2, -4.95), vec3(2.4, 0, 0), vec3(0, 1.8, 0), red));
    world.add(make_shared<quad>(point3(-1.2, 2, -4.95), vec3(2.4, 0, 0), vec3(0, 1.8, 0), yellow));
    world.add(make_shared<quad>(point3(2.4, 2, -4.95), vec3(2.4, 0, 0), vec3(0, 1.8, 0), blue));
    world.add(make_shared<quad>(point3(5.95, 1.5, -3.5), vec3(0, 0, 3.5), vec3(0, 2.3, 0), green));
    world.add(make_shared<quad>(point3(-5.95, 0.8, -4.5), vec3(0, 0, 2.8), vec3(0, 3.2, 0), mirror));

    // Three pedestals, each with a sphere resting on top.
    add_box(world, point3(-2.8, 0, -1.4), point3(-2, 1, -0.6), white);
    add_box(world, point3(-0.4, 0, -1.4), point3(0.4, 1, -0.6), white);
    add_box(world, point3(2, 0, -1.4), point3(2.8, 1, -0.6), white);
    world.add(make_shared<sphere>(point3(-2.4, 1.5, -1), 0.5, gold));
    world.add(make_shared<sphere>(point3(0, 1.5, -1), 0.5, glass));
    world.add(make_shared<sphere>(point3(2.4, 1.5, -1), 0.5, mirror));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1080;
    cam.samples_per_pixel = 2000;
    cam.max_depth = 50;
    cam.bloom_strength = 0.04;

    cam.vfov = 42;
    cam.lookfrom = point3(0, 2.1, 7.5);
    cam.lookat = point3(0, 2, -5);

    cam.render(world);
}

// A gold pyramid built from four triangles, between a warm and a cool lamp.
inline void pyramid() {
    hittable_list world;

    auto ground = make_shared<plastic>(color(0.3, 0.3, 0.33));
    auto gold = make_shared<plastic>(color(0.9, 0.65, 0.3));

    world.add(make_shared<plane>(point3(0, 0, 0), vec3(0, 1, 0), ground));

    // Warm lamp above on the left, cool lamp far behind on the right.
    auto warm = make_shared<diffuse_light>(color(14, 10, 6));
    auto cool = make_shared<diffuse_light>(color(1.5, 3.5, 8));
    world.add(make_shared<quad>(point3(-6.5, 7, 0), vec3(3, 0, 0), vec3(0, 0, 3), warm));
    world.add(make_shared<quad>(point3(6, 1, -13), vec3(5, 0, 0), vec3(0, 6, 0), cool));

    // Dim panel above the camera: it gives the front side something to reflect.
    auto soft = make_shared<diffuse_light>(color(0.5, 0.36, 0.24));
    world.add(make_shared<quad>(point3(-7, 7.5, 3.5), vec3(6, 0, 0), vec3(0, 0, 5), soft));

    add_pyramid(world, point3(0, 0, 0), 3, 2.4, 0, gold);

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1280;
    cam.samples_per_pixel = 500;
    cam.max_depth = 50;
    cam.bloom_strength = 0.08;

    cam.vfov = 35;
    cam.lookfrom = point3(3, 2.2, 7);
    cam.lookat = point3(0, 0.9, 0);

    cam.render(world);
}

#endif
