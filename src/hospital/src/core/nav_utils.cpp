#include "core/nav_utils.h"

inline bool check_dim_proximity(double pos_dim, double goal_dim) {
    return std::abs(pos_dim - goal_dim) < 0.2;
}

std::string NavUtil::state_string(RobotState* state) {
    return "snacks=" + std::to_string(state->snacks()) + ";" + "meds=" + std::to_string(state->meds()) + ";" + "cleaning_supplies=" + std::to_string(state->cleaning_supplies());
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

int NavUtil::find_location_index(uint16_t location_id) {
    int loc_ind = -1;
    int current_index = 0;

    EntitySharedPtr entity = KnowledgeBase::find_entity(location_id);

    // Index is found if the location is a model in the Gazebo world
    ModelsSharedPtr models = KnowledgeBase::models();
    for (auto name : models->name) {
        if (name == entity->name) {
            loc_ind = current_index;
        }
        ++current_index;
    }

    return loc_ind;
}

std::tuple<int, int> NavUtil::find_location_indices(uint16_t start_id, uint16_t goal_id) {
    int start_ind = -1;
    int goal_ind = -1;
    int current_index = 0;

    EntitySharedPtr start_entity = KnowledgeBase::find_entity(start_id);
    EntitySharedPtr goal_entity = KnowledgeBase::find_entity(goal_id);

    // Index is found if the location is a model in the Gazebo world
    ModelsSharedPtr models = KnowledgeBase::models();
    for (auto name : models->name) {
        if (name == start_entity->name) {
            start_ind = current_index;
        }
        if (name == goal_entity->name) {
            goal_ind = current_index;
        }
        ++current_index;
    }

    return { start_ind, goal_ind };
}

std::string NavUtil::derive_position(uint16_t goal_id, int goal_index) {
    if (goal_index != -1) {
        ModelsSharedPtr models = KnowledgeBase::models();
        geometry_msgs::Pose start_pose = models->pose[goal_index];
        return NavUtil::model_position_string(goal_id, start_pose.position);
    }
    return NavUtil::room_position_string(goal_id);
}

std::string NavUtil::model_position_string(uint16_t goal_id, geometry_msgs::Point& point) {
    EntityWithModelSharedPtr model = KnowledgeBase::find_entity_with_model(goal_id);

    Position3D position{ round_coord(point.x), round_coord(point.y), round_coord(point.z) };
    Position3D converted_pos = convert_coords(position);

    converted_pos.x += model->x_offset;
    converted_pos.y += model->y_offset;

    return std::to_string(converted_pos.x) + ";" + std::to_string(converted_pos.y) + ";" + std::to_string(converted_pos.z);
}

std::string NavUtil::room_position_string(uint16_t goal_id) {
    RoomSharedPtr room = KnowledgeBase::find_room(goal_id);

    return std::to_string(room->position.x) + ";" + std::to_string(room->position.y) + ";" + std::to_string(room->position.z);
}

std::string NavUtil::orientation_string(uint16_t goal_id) {
    Orientation orientation = KnowledgeBase::find_orientation(goal_id);
    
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
