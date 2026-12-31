export module model.collision.contact_distance;

import model.scene.point;
import model.scene.rod;

export namespace contact_distance {

    constexpr double point_point() {
        return 2.0 * Point::RADIUS;
    }

    constexpr double point_rod() {
        return 0.5 * Rod::WIDTH + Point::RADIUS;
    }

}
