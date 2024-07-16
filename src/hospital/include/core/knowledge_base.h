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

static const std::unordered_set<std::string> patients({ "MalePatientBed_1", "ElderMalePatient_1", "ElderLadyPatient_2",
"ElderMalePatient_2", "ElderLadyPatient_1", "PatientFSit_1", "PatientWheelChair_1" });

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
    Person(Orientation o, double x_off, double y_off, uint8_t uid): EntityWithModel{o, x_off, y_off}, id{uid} { }
    uint8_t id;
};

struct Object : public EntityWithModel {
    Object(Orientation o, double x_off, double y_off): EntityWithModel{o, x_off, y_off} { }
};

struct Patient : public Person {
    Patient(Orientation o, double x_off, double y_off, uint8_t uid, PatientRequest request): Person{o, x_off, y_off, uid}, patient_request{request} { }
    PatientRequest patient_request;
};

struct Visitor : public Person {
    Visitor(Orientation o, double x_off, double y_off, uint8_t uid): Person{o, x_off, y_off, uid} { }
};

struct Doctor : public Person {
    Doctor(Orientation o, double x_off, double y_off, uint8_t uid): Person{o, x_off, y_off, uid} { }
};

struct Room : public Entity {
    Room(Orientation o, Position3D pos, bool dirty): Entity{o}, position{pos}, is_dirty{dirty} { }
    Position3D position;
    bool is_dirty;
};

typedef std::map<FailureReason, std::string> FailureExplanations;
typedef std::map<std::string, Entity*> HospitalState;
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
    static Person* find_person(std::string& person_name);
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
    static void set_failure_reason(FailureReason reason);
private:
    static void init_base();
    inline static FailureExplanations _failure_explanations;
    inline static HospitalState _hospital_state;
    inline static RobotState _robot_state;
    inline static ModelsSharedPtr _model_states;
};

#endif //KNOWLEDGE_BASE_H
