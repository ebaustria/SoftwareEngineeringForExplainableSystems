#include <ros/ros.h>
#include "tf/transform_listener.h"
#include "common_structs.h"

inline bool check_dim_proximity(double pos_dim, double goal_dim);
[[nodiscard]] bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos, Position3D& goal);

std::string position_string(geometry_msgs::Point& point);

double round_coord(double value);

Position3D convert_coords(Position3D& position);
