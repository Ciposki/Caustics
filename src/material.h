#ifndef MATERIAL_H
#define MATERIAL_H

#include "color.h"
#include "hittable.h"
#include "rtweekend.h"
#include "vec3.h"

class material {
  public:
    virtual ~material() = default;

    // Returns false if the ray is absorbed; otherwise sets the bounced ray and
    // how much of its light is kept (attenuation).
    virtual bool scatter(const ray &r_in, const hit_record &rec, color &attenuation, ray &scattered) const {
        return false;
    }

    // Light given off by the surface itself: black unless overridden.
    virtual color emit() const { return color(0, 0, 0); }
};

// Matte surface: scatters light in random directions.
class lambertian : public material {
  public:
    lambertian(const color &albedo) : albedo(albedo) {}

    bool scatter(const ray &r_in, const hit_record &rec, color &attenuation, ray &scattered) const override {
        auto scatter_direction = rec.normal + random_unit_vector();
        if (scatter_direction.near_zero()) {
            scatter_direction = rec.normal;
        }
        scattered = ray(rec.p, scatter_direction);
        attenuation = albedo;
        return true;
    }

  private:
    color albedo;
};

// Reflective surface; fuzz (0 to 1) blurs the reflection.
class metal : public material {
  public:
    metal(const color &albedo, double fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}

    bool scatter(const ray &r_in, const hit_record &rec, color &attenuation, ray &scattered) const override {
        vec3 reflected = reflect(r_in.direction(), rec.normal);
        reflected = unit_vector(reflected) + (fuzz * random_unit_vector());
        scattered = ray(rec.p, reflected);
        attenuation = albedo;
        return (dot(scattered.direction(), rec.normal) > 0);
    }

  private:
    color albedo;
    double fuzz;
};

// Schlick's approximation: how much light a clear surface reflects at this angle.
inline double reflectance(double cosine, double refraction_index) {
    auto r0 = (1 - refraction_index) / (1 + refraction_index);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow((1 - cosine), 5);
}

// Transparent surface such as glass: reflects or refracts each ray.
class dielectric : public material {
  public:
    dielectric(double refraction_index) : refraction_index(refraction_index) {}

    bool scatter(const ray &r_in, const hit_record &rec, color &attenuation, ray &scattered) const override {
        attenuation = color(1.0, 1.0, 1.0);
        double ri = rec.front_face ? (1.0 / refraction_index) : refraction_index;

        vec3 unit_direction = unit_vector(r_in.direction());
        double cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);
        double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

        bool cannot_refract = ri * sin_theta > 1.0;
        vec3 direction;

        if (cannot_refract || reflectance(cos_theta, ri) > random_double())
            direction = reflect(unit_direction, rec.normal);
        else
            direction = refract(unit_direction, rec.normal, ri);

        scattered = ray(rec.p, direction);
        return true;
    }

  private:
    // Refractive index in vacuum or air, or the ratio of the material's
    // refractive index over the refractive index of the enclosing media
    double refraction_index;
};

// Lamp: gives off light and does not scatter.
class diffuse_light : public material {
  public:
    diffuse_light(const color &emission) : emission(emission) {}
    color emit() const override { return emission; }

  private:
    color emission;
};

// Matte color under a clear, shiny coat.
class plastic : public material {
  public:
    plastic(const color &albedo) : albedo(albedo) {}
    bool scatter(const ray &r, const hit_record &rec, color &attenuation, ray &scattered) const override {
        vec3 unit_direction = unit_vector(r.direction());
        double cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);

        if (reflectance(cos_theta, 1.5) > random_double()) {
            // The coat reflects the ray and leaves its color unchanged.
            scattered = ray(rec.p, reflect(unit_direction, rec.normal));
            attenuation = color(1, 1, 1);
            return true;
        }

        // The ray reaches the color below and scatters like a matte surface.
        auto scatter_direction = rec.normal + random_unit_vector();
        if (scatter_direction.near_zero())
            scatter_direction = rec.normal;

        scattered = ray(rec.p, scatter_direction);
        attenuation = albedo;
        return true;
    }

  private:
    color albedo;
};

#endif
