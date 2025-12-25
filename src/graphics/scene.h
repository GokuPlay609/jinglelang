#pragma once
#include "vector3.h"
#include <vector>
#include <memory>
#include <cmath>
#include <limits>

class Ray {
public:
    Ray() {}
    Ray(const Vector3& origin, const Vector3& direction) : orig(origin), dir(direction) {}

    Vector3 origin() const { return orig; }
    Vector3 direction() const { return dir; }
    Vector3 at(double t) const { return orig + t*dir; }

    Vector3 orig;
    Vector3 dir;
};

struct HitRecord {
    Vector3 p;
    Vector3 normal;
    double t;
    bool front_face;

    inline void set_face_normal(const Ray& r, const Vector3& outward_normal) {
        front_face = dot(r.direction(), outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

class Hittable {
public:
    virtual bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const = 0;
    virtual Vector3 getColor() const = 0;
};

class Sphere : public Hittable {
public:
    Sphere() {}
    Sphere(Vector3 cen, double r, Vector3 c) : center(cen), radius(r), color(c) {}

    virtual Vector3 getColor() const override { return color; }

    virtual bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const override {
        Vector3 oc = r.origin() - center;
        auto a = r.direction().length_squared();
        auto half_b = dot(oc, r.direction());
        auto c = oc.length_squared() - radius*radius;
        auto discriminant = half_b*half_b - a*c;
        if (discriminant < 0) return false;
        auto sqrtd = sqrt(discriminant);

        // Find the nearest root that lies in the acceptable range.
        auto root = (-half_b - sqrtd) / a;
        if (root < t_min || root > t_max) {
            root = (-half_b + sqrtd) / a;
            if (root < t_min || root > t_max)
                return false;
        }

        rec.t = root;
        rec.p = r.at(rec.t);
        Vector3 outward_normal = (rec.p - center) / radius;
        rec.set_face_normal(r, outward_normal);
        
        // Quick hack: store color in the object for now
        // In full raytracer we use Materials.
        return true;
    }
    
    Vector3 center;
    double radius;
    Vector3 color; // RGB
};

class Cube : public Hittable {
public:
    Cube(Vector3 c, double s, Vector3 col) : center(c), size(s), color(col) {
        min = center - Vector3(size/2, size/2, size/2);
        max = center + Vector3(size/2, size/2, size/2);
    }

    virtual Vector3 getColor() const override { return color; }

    virtual bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const override {
        double t0 = (min.x() - r.origin().x()) / r.direction().x();
        double t1 = (max.x() - r.origin().x()) / r.direction().x();
        if (t0 > t1) std::swap(t0, t1);
        double tmin = t0;
        double tmax = t1;

        t0 = (min.y() - r.origin().y()) / r.direction().y();
        t1 = (max.y() - r.origin().y()) / r.direction().y();
        if (t0 > t1) std::swap(t0, t1);
        if (tmin < t0) tmin = t0;
        if (tmax > t1) tmax = t1;
        if (tmax <= tmin) return false;

        t0 = (min.z() - r.origin().z()) / r.direction().z();
        t1 = (max.z() - r.origin().z()) / r.direction().z();
        if (t0 > t1) std::swap(t0, t1);
        if (tmin < t0) tmin = t0;
        if (tmax > t1) tmax = t1;
        if (tmax <= tmin) return false;

        if (tmin < t_max && tmin > t_min) {
            rec.t = tmin;
            rec.p = r.at(rec.t);
            rec.normal = color;
            return true;
        }
        return false;
    }

    Vector3 center;
    double size;
    Vector3 color;
    Vector3 min, max;
};

class Triangle : public Hittable {
public:
    Triangle(Vector3 _v0, Vector3 _v1, Vector3 _v2, Vector3 c) 
        : v0(_v0), v1(_v1), v2(_v2), color(c) {}

    virtual Vector3 getColor() const override { return color; }

    virtual bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const override {
        Vector3 v0v1 = v1 - v0;
        Vector3 v0v2 = v2 - v0;
        Vector3 pvec = cross(r.direction(), v0v2);
        double det = dot(v0v1, pvec);

        // if det is near zero, ray lies in plane of triangle
        if (std::fabs(det) < 1e-8) return false;
        double invDet = 1.0 / det;

        Vector3 tvec = r.origin() - v0;
        double u = dot(tvec, pvec) * invDet;
        if (u < 0 || u > 1) return false;

        Vector3 qvec = cross(tvec, v0v1);
        double v = dot(r.direction(), qvec) * invDet;
        if (v < 0 || u + v > 1) return false;

        double t = dot(v0v2, qvec) * invDet;
        if (t < t_min || t > t_max) return false;

        rec.t = t;
        rec.p = r.at(t);
        rec.normal = unit_vector(cross(v0v1, v0v2));
        return true;
    }

    Vector3 v0, v1, v2;
    Vector3 color;
};

class HittableList : public Hittable {
public:
    HittableList() {}
    void add(std::shared_ptr<Hittable> object) { objects.push_back(object); }
    void clear() { objects.clear(); }

    virtual Vector3 getColor() const override { return Vector3(0,0,0); } // Not really used for list

    virtual bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const override {
        HitRecord temp_rec;
        bool hit_anything = false;
        auto closest_so_far = t_max;

        for (const auto& object : objects) {
            if (object->hit(r, t_min, closest_so_far, temp_rec)) {
                hit_anything = true;
                closest_so_far = temp_rec.t;
                rec = temp_rec;
                // Hack: Carry color back
                rec.normal = object->getColor(); 
            }
        }

        return hit_anything;
    }

public:
    std::vector<std::shared_ptr<Hittable>> objects;
};

class Mesh : public Hittable {
public:
    Mesh() {}
    
    void add_vertex(Vector3 v) { vertices.push_back(v); }
    void add_triangle(int i0, int i1, int i2) {
        if (i0>=0 && (size_t)i0<vertices.size() && i1>=0 && (size_t)i1<vertices.size() && i2>=0 && (size_t)i2<vertices.size()) {
             indices.push_back(i0);
             indices.push_back(i1);
             indices.push_back(i2);
             triangles.add(std::make_shared<Triangle>(vertices[i0], vertices[i1], vertices[i2], Vector3(1,1,1))); 
        }
    }
    
    virtual Vector3 getColor() const override { return Vector3(1,1,1); }

    virtual bool hit(const Ray& r, double t_min, double t_max, HitRecord& rec) const override {
        return triangles.hit(r, t_min, t_max, rec);
    }
    
    std::vector<Vector3> vertices;
    std::vector<int> indices;
    HittableList triangles;
};
