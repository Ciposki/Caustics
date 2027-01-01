#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "hittable.h"
#include "material.h"

// Triangle given by a corner and the two edges starting from it.
class triangle : public hittable {
  public:
    triangle(const point3 &point, const vec3 &u, const vec3 &v, shared_ptr<material> mat)
        : point(point), u(u), v(v), normal(unit_vector(cross(u, v))), mat(mat) {}

    bool hit(const ray &r, interval ray_t, hit_record &rec) const override {
        auto denom = dot(r.direction(), normal);
        if (std::fabs(denom) < 1e-8) {
            return false;
        }
        auto t = dot(point - r.origin(), normal) / denom;
        if (!ray_t.surrounds(t)) {
            return false;
        }
        auto p = r.at(t) - point;

        auto n = cross(u, v);
        auto a = dot(n, cross(p, v)) / dot(n, n);
        auto b = dot(n, cross(u, p)) / dot(n, n);

        if (a < 0 || b < 0 || a + b > 1)
            return false;

        rec.mat = mat.get();
        rec.set_face_normal(r, normal);
        rec.t = t;
        rec.p = r.at(t);
        return true;
    }

  private:
    point3 point;
    vec3 u;
    vec3 v;
    vec3 normal;
    shared_ptr<material> mat;
};

#endif
