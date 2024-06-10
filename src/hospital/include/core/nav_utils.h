#include <ros/ros.h>
#include "tf/transform_listener.h"
#include "core/common_structs.h"
#include "geometry_msgs/Quaternion.h"

struct NavData;
extern std::map<std::string, NavData> nav_data_map;

inline bool check_dim_proximity(double pos_dim, double goal_dim);
[[nodiscard]] bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos, Position3D& goal);
[[nodiscard]] bool check_goal_reached(Position3D& current_pos, Position3D& goal);

std::string position_string(std::string goal_name, geometry_msgs::Point& point);
std::string orientation_string(std::string goal_name);

double round_coord(double value);

Position3D convert_coords(Position3D& position);
