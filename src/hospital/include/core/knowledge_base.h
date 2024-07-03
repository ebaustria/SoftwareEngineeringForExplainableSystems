#ifndef KNOWLEDGE_BASE_H
#define KNOWLEDGE_BASE_H

#include <behaviortree_cpp/bt_factory.h>
#include "gazebo_msgs/ModelStates.h"
#include "geometry_msgs/PoseStamped.h"

#include <map>
#include <iostream>
#include <string_view>
#include <unordered_set>
#include <string>

using BT::NodeType;
using BT::SyncActionNode;
using BT::ActionNodeBase;
using BT::ConditionNode;

enum PatientRequest { nurse, snack, medication, none };

typedef std::shared_ptr<geometry_msgs::PoseStamped> PoseSharedPtr;
typedef boost::shared_ptr<const gazebo_msgs::ModelStates> ModelsSharedPtr;

static const std::unordered_set<std::string> patients({ "MalePatientBed_1", "ElderMalePatient_1", "ElderLadyPatient_2",
"ElderMalePatient_2", "ElderLadyPatient_1", "PatientFSit_1", "PatientWheelChair_1" });

struct RobotState {
    int snacks, meds, cleaning_supplies;
    PoseSharedPtr current_pose;
};

struct Position3D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

namespace BT {
    template <> inline RobotState convertFromString(StringView str) {
        auto parts = splitString(str, ';');
        if (parts.size() != 3) {
            throw RuntimeError("invalid input");
        } else {
            RobotState output;

            for (auto part : parts) {
                auto key_val = splitString(part, '=');
                if (key_val[0] == "snacks") {
                    output.snacks = convertFromString<int>(key_val[1]);
                }
                if (key_val[0] == "meds") {
                    output.meds = convertFromString<int>(key_val[1]);
                }
                if (key_val[0] == "cleaning_supplies") {
                    output.cleaning_supplies = convertFromString<int>(key_val[1]);
                }
            }

            return output;
        }
    }

    template <> inline PatientRequest convertFromString(StringView str) {
        if (str == "0") {
            return PatientRequest::nurse;
        }
        if (str == "1") {
            return PatientRequest::snack;
        }
        if (str == "2") {
            return PatientRequest::medication;
        }
        if (str == "3") {
            return PatientRequest::none;
        }
        throw RuntimeError("invalid input");
    }

    template <> inline Position3D convertFromString(StringView str) {
        // We expect real numbers separated by semicolons
        auto parts = splitString(str, ';');
        if (parts.size() != 3) {
            throw RuntimeError("invalid input");
        } else {
            Position3D output;
            output.x     = convertFromString<double>(parts[0]);
            output.y     = convertFromString<double>(parts[1]);
            output.z     = convertFromString<double>(parts[2]);
            return output;
        }
    }

    template <> inline Orientation convertFromString(StringView str) {
        // We expect real numbers separated by semicolons
        auto parts = splitString(str, ';');
        if (parts.size() != 4) {
            throw RuntimeError("invalid input");
        } else {
            Orientation output;
            output.x     = convertFromString<double>(parts[0]);
            output.y     = convertFromString<double>(parts[1]);
            output.z     = convertFromString<double>(parts[2]);
            output.w     = convertFromString<double>(parts[3]);
            return output;
        }
    }
}

struct Entity {
    Entity(Orientation o): orientation{o} {}
    virtual ~Entity() { }
    Orientation orientation;
};

struct EntityWithModel : public Entity {
    EntityWithModel(Orientation o, double x_off, double y_off): Entity{o}, x_offset{x_off}, y_offset{y_off} { }
    double x_offset;
    double y_offset;
};

struct Person : public EntityWithModel {
    Person(Orientation o, double x_off, double y_off): EntityWithModel{o, x_off, y_off} { }
};

struct Object : public EntityWithModel {
    Object(Orientation o, double x_off, double y_off): EntityWithModel{o, x_off, y_off} { }
};

struct Patient : public Person {
    Patient(Orientation o, double x_off, double y_off, PatientRequest request): Person{o, x_off, y_off}, patient_request{request} { }
    PatientRequest patient_request;
};

struct Room : public Entity {
    Room(Orientation o, Position3D pos, bool dirty): Entity{o}, position{pos}, is_dirty{dirty} { }
    Position3D position;
    bool is_dirty;
};

struct Subtask {
    uint16_t uid;
    std::string name;
    std::string path;
    NodeType type;
};

class KnowledgeBase {
public:
    ~KnowledgeBase() {
        for (std::map<std::string, Entity*>::iterator it = _hospital_state.begin(); it != _hospital_state.end(); ++it) {
            delete it->second;
        }
    }

    static void init_scenario_a(PoseSharedPtr pose, ModelsSharedPtr models);
    static void init_scenario_b();
    static Patient* find_patient(std::string& patient_name);
    static EntityWithModel* find_entity_with_model(std::string& entity_name);
    static Room* find_room(std::string& room_name);
    static Orientation find_orientation(std::string& name);
    static RobotState* robot_state();
    static PoseSharedPtr robot_pose();
    static ModelsSharedPtr models();
    static void update_state(RobotState& robot_state, std::string& room_name, bool is_dirty);
    static void update_state(RobotState& robot_state, std::string& patient_name, PatientRequest& request);
    static void set_current_subtask(ConditionNode* node);
    static void set_current_subtask(ActionNodeBase* node);
private:
    static void init_base();
    inline static std::map<std::string, Entity*> _hospital_state;
    inline static RobotState _robot_state;
    inline static ModelsSharedPtr _model_states;
    inline static Subtask _current_subtask;
};

#endif //KNOWLEDGE_BASE_H
