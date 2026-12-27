#ifndef PLANE_H
#define PLANE_H

#include "hittable.h"
#include "material.h"

// Infinite flat surface through a point, facing along a normal.
class plane : public hittable {
  public:
    plane(const point3 &point, const vec3 &normal, shared_ptr<material> mat)
        : point(point), normal(unit_vector(normal)), mat(mat) {}

    bool hit(const ray &r, interval ray_t, hit_record &rec) const override {
        auto denom = dot(r.direction(), normal);
        if (std::fabs(denom) < 1e-8) {
            return false;
        }
        auto t = dot(point - r.origin(), normal) / denom;
        if (!ray_t.surrounds(t)) {
            return false;
        }
        rec.mat = mat.get();
        rec.set_face_normal(r, normal);
        rec.t = t;
        rec.p = r.at(t);
        return true;
    }

  private:
    point3 point;
    vec3 normal;
    shared_ptr<material> mat;
};

#endif
