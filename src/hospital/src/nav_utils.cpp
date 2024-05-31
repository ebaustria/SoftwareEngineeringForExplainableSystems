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
