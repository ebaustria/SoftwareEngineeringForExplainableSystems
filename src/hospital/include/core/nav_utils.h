#ifndef NAV_UTILS_H
#define NAV_UTILS_H

#include <tuple>
#include <ros/ros.h>
#include "tf/transform_listener.h"
#include "core/knowledge_base.h"
#include "geometry_msgs/Quaternion.h"

class NavUtil {
public:
    static std::string state_string(RobotState* state);
    static int find_location_index(ModelsSharedPtr model_states, std::string location);
    static std::tuple<int, int> find_location_indices(ModelsSharedPtr model_states, std::string start_loc, std::string goal_loc);
    static std::string derive_position(ModelsSharedPtr model_states, std::string goal_name, int goal_index);
    static std::string model_position_string(std::string goal_name, geometry_msgs::Point& point);
    static std::string room_position_string(std::string goal_name);
    static std::string orientation_string(std::string goal_name);
};

inline bool check_dim_proximity(double pos_dim, double goal_dim);
[[nodiscard]] bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos, Position3D& goal);
[[nodiscard]] bool check_goal_reached(Position3D& current_pos, Position3D& goal);

double round_coord(double value);

Position3D convert_coords(Position3D& position);

#endif //NAV_UTILS_H