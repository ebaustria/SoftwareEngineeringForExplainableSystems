#ifndef KNOWLEDGE_BASE_H
#define KNOWLEDGE_BASE_H

#include <behaviortree_cpp/bt_factory.h>
#include "gazebo_msgs/ModelStates.h"
#include "geometry_msgs/PoseStamped.h"

#include <map>
#include <iostream>
#include <unordered_set>
#include <string>

using namespace BT;

enum PatientRequest { nurse, snack, medication, none };
enum FailureReason {
    missing_server = 0,
    aborted_by_server = 1,
    rejected_by_server = 2,
    no_snacks = 3,
    no_medication = 4,
    no_cleaning_supplies = 5,
    nonexistent_patient = 6
};
enum Role { visitor, patient, medical_professional };

typedef std::shared_ptr<geometry_msgs::PoseStamped> PoseSharedPtr;

static const std::unordered_set<uint8_t> patients({ 18, 19, 20, 21, 22, 23, 24 });

struct Subtask {
    uint16_t uid;
    std::string name;
    std::string path;
    NodeType type;
};

struct RobotState {
    int snacks, meds, cleaning_supplies;
    std::string failure_reason;
    PoseSharedPtr current_pose;
    Subtask current_subtask;
};

struct Position3D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

struct Entity {
    Entity(uint8_t i, const char* n, Orientation o): id{i}, name{n}, orientation{o} {}
    virtual ~Entity() { }
    Orientation orientation;
    uint8_t id;
    std::string name;
};

struct EntityWithModel : public Entity {
    EntityWithModel(uint8_t i, const char* n, Orientation o, double x_off, double y_off): Entity{i, n, o}, x_offset{x_off}, y_offset{y_off} { }
    double x_offset;
    double y_offset;
};

struct Person : public EntityWithModel {
    Person(uint8_t uid, const char* n, Orientation o, double x_off, double y_off): EntityWithModel{uid, n, o, x_off, y_off} { }
};

struct Object : public EntityWithModel {
    Object(uint8_t i, const char* n, Orientation o, double x_off, double y_off): EntityWithModel{i, n, o, x_off, y_off} { }
};

struct Patient : public Person {
    Patient(uint8_t i, const char* n, Orientation o, double x_off, double y_off, PatientRequest request): Person{i, n, o, x_off, y_off}, patient_request{request} { }
    PatientRequest patient_request;
};

struct Visitor : public Person {
    Visitor(uint8_t i, const char* n, Orientation o, double x_off, double y_off): Person{i, n, o, x_off, y_off} { }
};

struct Doctor : public Person {
    Doctor(uint8_t i, const char* n, Orientation o, double x_off, double y_off): Person{i, n, o, x_off, y_off} { }
};

struct Room : public Entity {
    Room(uint8_t i, const char* n, Orientation o, Position3D pos, bool dirty): Entity{i, n, o}, position{pos}, is_dirty{dirty} { }
    Position3D position;
    bool is_dirty;
};

typedef std::map<FailureReason, std::string> FailureExplanations;
typedef std::map<uint8_t, Entity*> HospitalState;
typedef boost::shared_ptr<const gazebo_msgs::ModelStates> ModelsSharedPtr;

class KnowledgeBase {
public:
    ~KnowledgeBase() {
        for (HospitalState::iterator it = _hospital_state.begin(); it != _hospital_state.end(); ++it) {
            delete it->second;
        }
    }

    static void init_scenario_a(PoseSharedPtr pose, ModelsSharedPtr models);
    static void init_scenario_b();
    static Person* find_person(uint8_t id);
    static Patient* find_patient(uint8_t id);
    static Entity* find_entity(uint8_t id);
    static EntityWithModel* find_entity_with_model(uint8_t entity_id);
    static Room* find_room(uint8_t room_id);
    static Orientation find_orientation(uint8_t id);
    static RobotState* robot_state();
    static PoseSharedPtr robot_pose();
    static ModelsSharedPtr models();
    static void update_state(RobotState& robot_state, uint8_t room_id, bool is_dirty);
    static void update_state(RobotState& robot_state, uint8_t patient_id, PatientRequest& request);
    static void set_current_subtask(ConditionNode* node);
    static void set_current_subtask(ActionNodeBase* node);
    static void set_failure_reason(FailureReason reason);
private:
    static void init_base();
    inline static FailureExplanations _failure_explanations;
    inline static HospitalState _hospital_state;
    inline static RobotState _robot_state;
    inline static ModelsSharedPtr _model_states;
};

#endif //KNOWLEDGE_BASE_H
