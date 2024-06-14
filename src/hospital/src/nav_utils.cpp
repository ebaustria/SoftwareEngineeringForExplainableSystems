#include "nav_utils.h"

inline bool check_dim_proximity(double pos_dim, double goal_dim) {
    return std::abs(pos_dim - goal_dim) < 0.15;
}

[[nodiscard]] bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos, Position3D& goal) {
    bool x_reached = check_dim_proximity(current_pos.pose.position.x, goal.x);
    bool y_reached = check_dim_proximity(current_pos.pose.position.y, goal.y);
    bool z_reached = check_dim_proximity(current_pos.pose.position.z, goal.z);

    return x_reached && y_reached && z_reached;
}

[[nodiscard]] bool check_goal_reached(Position3D& current_pos, Position3D& goal) {
    bool x_reached = check_dim_proximity(current_pos.x, goal.x);
    bool y_reached = check_dim_proximity(current_pos.y, goal.y);
    bool z_reached = check_dim_proximity(current_pos.z, goal.z);

    return x_reached && y_reached && z_reached;
}

std::string NavUtil::position_string(std::string goal_name, geometry_msgs::Point& point) {
    NavData* goal_data = _nav_data_map.find(goal_name)->second;
    ModelNavData* model_goal = dynamic_cast<ModelNavData*>(goal_data);

    assert(model_goal != 0);

    Position3D position{ round_coord(point.x), round_coord(point.y), round_coord(point.z) };
    Position3D converted_pos = convert_coords(position);

    converted_pos.x += model_goal->x_offset;
    converted_pos.y += model_goal->y_offset;

    return std::to_string(converted_pos.x) + ";" + std::to_string(converted_pos.y) + ";" + std::to_string(converted_pos.z);
}

std::string NavUtil::position_string(std::string goal_name) {
    NavData* goal_data = _nav_data_map.find(goal_name)->second;
    RoomNavData* room_goal = dynamic_cast<RoomNavData*>(goal_data);

    assert(room_goal != 0);

    return std::to_string(room_goal->position.x) + ";" + std::to_string(room_goal->position.y) + ";" + std::to_string(room_goal->position.z);
}

std::string NavUtil::orientation_string(std::string goal_name) {
    Orientation orientation = _nav_data_map.find(goal_name)->second->orientation;
    return std::to_string(orientation.x) + ";" + std::to_string(orientation.y) + ";" + std::to_string(orientation.z) + ";" + std::to_string(orientation.w);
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
