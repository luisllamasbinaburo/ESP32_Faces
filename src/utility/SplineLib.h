/*
 * SplineLib - smooth B-spline curves of any dimension for Arduino
 *
 * Copyright (c) 2019 Arkan (original C++ spline class, rodolphe-vaillant.fr)
 * Copyright (c) 2026 Luis Llamas (www.luisllamas.es) (Arduino port)
 *
 * MIT License. See the LICENSE file for details.
 */
#ifndef SPLINE_LIB_H
#define SPLINE_LIB_H

#include <stdint.h>

/// How the spline behaves with its first and last control points.
enum class SplineType : uint8_t {
    Clamped,  ///< Starts at the first point and ends at the last one (open uniform knots)
    Uniform,  ///< Uniform knots: smoothest, but does not reach the first and last points
    Closed    ///< Closed loop through all the points: eval(0) == eval(1)
};

/**
 * @brief B-spline curve over an array of control points.
 *
 * The spline does not copy the points: it reads them from the array you pass,
 * so the array must stay alive while the spline is used. Changing the array
 * changes the curve immediately. No dynamic memory is used.
 *
 * @tparam T      Point type: float, double, SplineVec2, SplineVec3 or your own
 *                type with T + T, T - T, T * Real and a default constructor
 *                that returns zero.
 * @tparam Degree Polynomial degree (1 = straight lines, 2 = quadratic,
 *                3 = cubic). The order is Degree + 1.
 * @tparam Real   Floating point type of the curve parameter (float or double).
 */
template<typename T, uint8_t Degree = 3, typename Real = float>
class Spline {
    static_assert(Degree >= 1 && Degree <= 7, "Spline degree must be between 1 and 7");

public:
    Spline() : _points(nullptr), _count(0), _type(SplineType::Clamped) {}

    Spline(const T* points, uint16_t count, SplineType type = SplineType::Clamped)
        : _points(points), _count(count), _type(type) {}

    /// Set the array of control points (not copied).
    void setPoints(const T* points, uint16_t count) {
        _points = points;
        _count = count;
    }

    const T* getPoints() const { return _points; }
    uint16_t getCount() const { return _count; }

    void setType(SplineType type) { _type = type; }
    SplineType getType() const { return _type; }

    /// Degree requested in the template.
    static constexpr uint8_t getDegree() { return Degree; }

    /// Degree actually used: lower than getDegree() when there are too few
    /// points (with n points the degree is at most n - 1).
    uint8_t getEffectiveDegree() const {
        if (_count < 2) return 0;
        return (_count - 1 < Degree) ? (uint8_t)(_count - 1) : Degree;
    }

    /// Number of polynomial pieces that make up the curve.
    uint16_t getSegments() const {
        if (_count < 2) return 0;
        const uint8_t p = getEffectiveDegree();
        return virtualCount(p) - p;
    }

    /// Position on the curve. u goes from 0 (start) to 1 (end); it is clamped.
    T eval(Real u) const {
        if (_count == 0 || _points == nullptr) return T();
        if (_count == 1) return _points[0];

        const uint8_t p = getEffectiveDegree();
        const uint16_t s = span(u, p);

        T d[Degree + 1];
        for (uint8_t j = 0; j <= p; ++j)
            d[j] = point(s - p + j);

        // de Boor's algorithm (blossoming): repeated linear interpolation
        for (uint8_t r = 1; r <= p; ++r) {
            for (uint8_t j = p; j >= r; --j) {
                const uint16_t i = s - p + j;
                const Real t0 = knot(i, p);
                const Real a = (u - t0) / (knot(i + p + 1 - r, p) - t0);
                d[j] = d[j - 1] * ((Real)1 - a) + d[j] * a;
            }
        }
        return d[p];
    }

    /// Velocity: derivative of the position with respect to u.
    /// Its direction is the tangent of the curve.
    T derivative(Real u) const {
        if (_count < 2 || _points == nullptr) return T();

        const uint8_t p = getEffectiveDegree();
        const uint16_t s = span(u, p);

        // The derivative is a spline of degree p - 1 over the scaled
        // differences of the control points.
        T q[Degree];
        for (uint8_t j = 0; j < p; ++j) {
            const uint16_t i = s - p + j;
            const Real scale = (Real)p / (knot(i + p + 1, p) - knot(i + 1, p));
            q[j] = (point(i + 1) - point(i)) * scale;
        }

        for (uint8_t r = 1; r < p; ++r) {
            for (uint8_t j = p - 1; j >= r; --j) {
                const uint16_t i = s - p + j;
                const Real t0 = knot(i + 1, p);
                const Real a = (u - t0) / (knot(i + p + 1 - r, p) - t0);
                q[j] = q[j - 1] * ((Real)1 - a) + q[j] * a;
            }
        }
        return q[p - 1];
    }

    /// Same as eval(u).
    T operator()(Real u) const { return eval(u); }

private:
    const T* _points;
    uint16_t _count;
    SplineType _type;

    // A closed spline repeats its first p points at the end.
    uint16_t virtualCount(uint8_t p) const {
        return (_type == SplineType::Closed) ? (uint16_t)(_count + p) : _count;
    }

    const T& point(uint16_t i) const {
        return _points[(_type == SplineType::Closed && i >= _count) ? i - _count : i];
    }

    // Knot vector, computed on the fly instead of stored.
    // Its useful range [knot(p), knot(segments + p)] is always [0, 1].
    Real knot(int32_t i, uint8_t p) const {
        const Real k = (Real)(i - (int32_t)p) / (Real)(virtualCount(p) - p);
        if (_type == SplineType::Clamped) {
            if (k < 0) return 0;
            if (k > 1) return 1;
        }
        return k;
    }

    // Index of the knot interval that contains u (and clamps u to [0, 1]).
    uint16_t span(Real& u, uint8_t p) const {
        if (!(u > 0)) u = 0;  // also catches NaN
        if (u > 1) u = 1;
        const uint16_t segments = virtualCount(p) - p;
        uint16_t seg = (uint16_t)(u * segments);
        if (seg >= segments) seg = segments - 1;
        return seg + p;
    }
};

// -----------------------------------------------------------------------------
// Ready-made point types
// -----------------------------------------------------------------------------

/// 2D point / vector of floats.
struct SplineVec2 {
    float x, y;

    SplineVec2() : x(0), y(0) {}
    SplineVec2(float x_, float y_) : x(x_), y(y_) {}

    SplineVec2 operator+(const SplineVec2& o) const { return SplineVec2(x + o.x, y + o.y); }
    SplineVec2 operator-(const SplineVec2& o) const { return SplineVec2(x - o.x, y - o.y); }
    SplineVec2 operator*(float k) const { return SplineVec2(x * k, y * k); }
};

/// 3D point / vector of floats.
struct SplineVec3 {
    float x, y, z;

    SplineVec3() : x(0), y(0), z(0) {}
    SplineVec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    SplineVec3 operator+(const SplineVec3& o) const { return SplineVec3(x + o.x, y + o.y, z + o.z); }
    SplineVec3 operator-(const SplineVec3& o) const { return SplineVec3(x - o.x, y - o.y, z - o.z); }
    SplineVec3 operator*(float k) const { return SplineVec3(x * k, y * k, z * k); }
};

#endif // SPLINE_LIB_H
