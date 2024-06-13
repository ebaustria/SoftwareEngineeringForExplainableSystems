#include "nav_utils.h"

struct NavData {
    double x_offset;
    double y_offset;
    Orientation orientation;
};

// TODO Add more people/objects to this
std::map<std::string, NavData> nav_data_map{
    { "OpScrubs_1", { -1.0, -1.0, { 0.0, 0.0, 0.0, 1.0 } } },
    { "OpScrubs_2", { -1.0, 0.0, { 0.0, 0.0, 0.0, 1.0 } } },
    { "OpScrubs_3", { 1.0, 0.0, { 0.0, 0.0, 1.0, 0.0 } } },
    { "OpScrubs_5", { 1.0, 0.5, { 0.0, 0.0, 1.0, 0.0 } } },
    { "MaleVisitorOnPhone_1", { 1.0, 0.0, { 0.0, 0.0, 1.0, 0.0 } } },
    { "MaleVisitorSit_1", { 0.0, 2.0, { 0.0, 0.0, -0.7, 0.7 } } },
    { "MaleVisitorSit_2", { 0.0, -2.0, { 0.0, 0.0, 0.7, 0.7 } } },
    { "FemaleVisitor_1", { 1.0, 0.0, { 0.0, 0.0, 1.0, 0.0 } } },
    { "FemaleVisitorSit_2", { -2.0, 0.0, { 0.0, 0.0, 0.0, 1.0 } } },
    { "MalePatientBed_1", { 0.0, 2.0, { 0.0, 0.0, -0.7, 0.7 } } },
    { "ElderMalePatient_1", { 0.0, -2.0, { 0.0, 0.0, 0.7, 0.7 } } },
    { "ElderLadyPatient_2", { 0.0, -2.0, { 0.0, 0.0, 0.7, 0.7 } } },
    { "ElderMalePatient_2", { 0.0, -2.0, { 0.0, 0.0, 0.7, 0.7 } } },
    { "ElderLadyPatient_1", { 0.0, -2.0, { 0.0, 0.0, 0.7, 0.7 } } },
    { "PatientFSit_1", { 1.0, 0.0, { 0.0, 0.0, 1.0, 0.0 } } },
    { "PatientWheelChair_1", { -1.0, 0.0, { 0.0, 0.0, 0.0, 1.0 } } },
    { "VendingMachine_1", { 0.0, -1.0, { 0.0, 0.0, 1.0, 1.0 } } },
    { "VendingMachine_2", { 0.0, 1.0, { 0.0, 0.0, -0.7, 0.7 } } },
    { "Toilet_1", { 0.0, -1.0, { 0.0, 0.0, 0.7, 0.7 } } },
    { "Toilet_2", { 0.0, 1.0, { 0.0, 0.0, -0.7, 0.7 } } },
    { "Toilet_3", { -2.0, 0.2, { 0.0, 0.0, 0.0, 1.0 } } },
    { "Toilet_4", { -2.0, 0.0, { 0.0, 0.0, 0.0, 1.0 } } },
    { "Toilet_5", { -2.0, 0.2, { 0.0, 0.0, 0.0, 1.0 } } },
    { "Toilet_6", { -2.0, 0.0, { 0.0, 0.0, 0.0, 1.0 } } },
    { "MopCart3_1", { 0.0, -1.0, { 0.0, 0.0, 0.7, 0.7 } } }
};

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

std::string position_string(std::string goal_name, geometry_msgs::Point& point) {
    NavData goal_data = nav_data_map.find(goal_name)->second;
    Position3D position{ round_coord(point.x), round_coord(point.y), round_coord(point.z) };
    Position3D converted_pos = convert_coords(position);

    converted_pos.x += goal_data.x_offset;
    converted_pos.y += goal_data.y_offset;

    return std::to_string(converted_pos.x) + ";" + std::to_string(converted_pos.y) + ";" + std::to_string(converted_pos.z);
}

std::string orientation_string(std::string goal_name) {
    Orientation orientation = nav_data_map.find(goal_name)->second.orientation;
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
