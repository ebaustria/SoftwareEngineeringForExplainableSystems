#include "nav_utils.h"

inline bool check_dim_proximity(double pos_dim, double goal_dim) {
    return std::abs(pos_dim - goal_dim) < 0.15;
}

[[nodiscard]] bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos, Position3D& goal) {
    bool x_reached = check_dim_proximity(current_pos.pose.position.x, goal.x);
    bool y_reached = check_dim_proximity(current_pos.pose.position.y, goal.y);
    bool z_reached = check_dim_proximity(current_pos.pose.position.z, goal.z);

    bool reached = (x_reached && y_reached && z_reached);

    return x_reached && y_reached && z_reached;
}

std::string position_string(geometry_msgs::Point& point) {
    Position3D position{ round_coord(point.x), round_coord(point.y), round_coord(point.z) };
    Position3D converted_pos = convert_coords(position);

    return std::to_string(converted_pos.x) + ";" + std::to_string(converted_pos.y) + ";" + std::to_string(converted_pos.z);
}

double round_coord(double value) {
    return std::round(value * 1000.0) / 1000.0;
}

Position3D convert_coords(Position3D& position) {
    position.x -= 0.764686;
    position.y -= 10.260117;

    position.x = -position.x;

    return { position.y, position.x, position.z };
}
