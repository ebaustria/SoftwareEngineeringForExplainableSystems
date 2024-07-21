#ifndef NAV_UTILS_H
#define NAV_UTILS_H

#include <tuple>
#include <ros/ros.h>
#include "tf/transform_listener.h"
#include "knowledge_base/knowledge_base.h"
#include "geometry_msgs/Quaternion.h"

class NavUtil {
public:
    static std::string state_string(RobotState* state);
    static int find_location_index(uint16_t location_id);
    static std::tuple<int, int> find_location_indices(uint16_t start_id, uint16_t goal_id);
    static std::string derive_position(uint16_t goal_id, int goal_index);
    static std::string model_position_string(uint16_t goal_id, geometry_msgs::Point& point);
    static std::string room_position_string(uint16_t goal_id);
    static std::string orientation_string(uint16_t goal_id);
};

inline bool check_dim_proximity(double pos_dim, double goal_dim);
[[nodiscard]] bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos, Position3D& goal);
[[nodiscard]] bool check_goal_reached(Position3D& current_pos, Position3D& goal);

double round_coord(double value);

Position3D convert_coords(Position3D& position);

#endif //NAV_UTILS_H