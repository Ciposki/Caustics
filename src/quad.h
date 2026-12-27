#ifndef QUAD_H
#define QUAD_H

#include "hittable.h"
#include "material.h"

// Rectangle given by a corner and its two edges, which must be perpendicular.
class quad : public hittable {
  public:
    quad(const point3 &point, const vec3 &u, const vec3 &v, shared_ptr<material> mat)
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

        // Position along each edge: 0 to 1 means inside the rectangle.
        auto a = dot(p, u) / dot(u, u);
        auto b = dot(p, v) / dot(v, v);

        interval unit(0, 1);
        if (!unit.contains(a) || !unit.contains(b))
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
