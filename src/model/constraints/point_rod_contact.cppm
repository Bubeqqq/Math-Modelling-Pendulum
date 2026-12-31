module;

#include <optional>

export module model.constraints.point_rod_contact;

import model.math.geometry;
import model.math.vec2;
import model.scene.point;
import utils.epsilon;

export class PointRodContact final {
    struct Contact final {
        double t;
        double distance;
        Vec2 normal;
        double weight;
    };

    Point& point_;
    Point& rod_p1_;
    Point& rod_p2_;
    double distance_;
    double touching_distance_;

public:
    explicit PointRodContact(Point& point, Point& rod_p1, Point& rod_p2, const double distance, const double tolerance_ratio)
        : point_(point)
        , rod_p1_(rod_p1)
        , rod_p2_(rod_p2)
        , distance_(distance)
        , touching_distance_(distance * (1.0 + tolerance_ratio)) {}

    // Returns the penetration before the correction, relative to the contact distance.
    double correct_position() {
        const auto contact = find_contact();
        if (!contact.has_value() || contact->distance >= distance_) return 0.0;

        const double penetration = distance_ - contact->distance;
        const Vec2 impulse = penetration / contact->weight * contact->normal;

        point_.add_position(point_.inverse_mass() * impulse);
        rod_p1_.subtract_position((1.0 - contact->t) * rod_p1_.inverse_mass() * impulse);
        rod_p2_.subtract_position(contact->t * rod_p2_.inverse_mass() * impulse);
        return penetration / distance_;
    }

    // Removes the speed at which the point approaches the rod. Returns the removed speed.
    double correct_velocity() {
        const auto contact = find_contact();
        if (!contact.has_value() || contact->distance > touching_distance_) return 0.0;

        const Vec2 rod_velocity = (1.0 - contact->t) * rod_p1_.velocity() + contact->t * rod_p2_.velocity();
        const double approach_speed = -(point_.velocity() - rod_velocity).dot(contact->normal);
        if (approach_speed <= 0.0) return 0.0;

        const Vec2 impulse = approach_speed / contact->weight * contact->normal;

        point_.add_velocity(point_.inverse_mass() * impulse);
        rod_p1_.subtract_velocity((1.0 - contact->t) * rod_p1_.inverse_mass() * impulse);
        rod_p2_.subtract_velocity(contact->t * rod_p2_.inverse_mass() * impulse);
        return approach_speed;
    }

private:
    // The weight splits a correction by inverse mass and, for the rod's ends, by how close the contact is to each.
    std::optional<Contact> find_contact() const {
        const Vec2 segment = rod_p2_.position() - rod_p1_.position();
        if (segment.dot(segment) < EPSILON_SQ) return std::nullopt;

        const double t = geometry::closest_point_parameter(point_.position(), rod_p1_.position(), rod_p2_.position());
        const double weight = point_.inverse_mass() + (1.0 - t) * (1.0 - t) * rod_p1_.inverse_mass() + t * t * rod_p2_.inverse_mass();
        if (weight <= EPSILON_SQ) return std::nullopt;

        const Vec2 offset = point_.position() - (rod_p1_.position() + t * segment);
        const double distance = offset.length();
        const double segment_length = segment.length();
        const Vec2 normal = distance >= EPSILON
            ? offset / distance
            : Vec2{-segment.y / segment_length, segment.x / segment_length};

        return Contact{t, distance, normal, weight};
    }
};
