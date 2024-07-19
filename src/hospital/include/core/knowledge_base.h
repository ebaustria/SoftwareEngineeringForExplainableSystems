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

static const std::unordered_set<int> patients({ 18, 19, 20, 21, 22, 23, 24 });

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
    Entity(int i, const char* n, Orientation o): id{i}, name{n}, orientation{o} {}
    virtual ~Entity() { }
    Orientation orientation;
    int id;
    std::string name;
};

struct EntityWithModel : public Entity {
    EntityWithModel(int i, const char* n, Orientation o, double x_off, double y_off): Entity{i, n, o}, x_offset{x_off}, y_offset{y_off} { }
    double x_offset;
    double y_offset;
};

struct Person : public EntityWithModel {
    Person(int uid, const char* n, Orientation o, double x_off, double y_off, Role r): EntityWithModel{uid, n, o, x_off, y_off}, role{r} { }
    Role role;
};

struct Object : public EntityWithModel {
    Object(int i, const char* n, Orientation o, double x_off, double y_off): EntityWithModel{i, n, o, x_off, y_off} { }
};

struct Patient : public Person {
    Patient(int i, const char* n, Orientation o, double x_off, double y_off, PatientRequest request): Person{i, n, o, x_off, y_off, Role::patient}, patient_request{request} { }
    PatientRequest patient_request;
};

struct Room : public Entity {
    Room(int i, const char* n, Orientation o, Position3D pos, bool dirty): Entity{i, n, o}, position{pos}, is_dirty{dirty} { }
    Position3D position;
    bool is_dirty;
};

typedef std::map<FailureReason, std::string> FailureExplanations;
typedef std::shared_ptr<Entity> EntitySharedPtr;
typedef std::shared_ptr<Room> RoomSharedPtr;
typedef std::shared_ptr<EntityWithModel> EntityWithModelSharedPtr;
typedef std::shared_ptr<Person> PersonSharedPtr;
typedef std::shared_ptr<Patient> PatientSharedPtr;
typedef std::map<int, EntitySharedPtr> HospitalState;
typedef boost::shared_ptr<const gazebo_msgs::ModelStates> ModelsSharedPtr;

class KnowledgeBase {
public:
    static void init_scenario_a(PoseSharedPtr pose, ModelsSharedPtr models);
    static void init_scenario_b();
    static PersonSharedPtr find_person(int id);
    static PatientSharedPtr find_patient(int id);
    static EntitySharedPtr find_entity(int id);
    static EntityWithModelSharedPtr find_entity_with_model(int entity_id);
    static RoomSharedPtr find_room(int room_id);
    static Orientation find_orientation(int id);
    static RobotState* robot_state();
    static PoseSharedPtr robot_pose();
    static ModelsSharedPtr models();
    static void update_state(RobotState& robot_state, int room_id, bool is_dirty);
    static void update_state(RobotState& robot_state, int patient_id, PatientRequest& request);
    static void set_current_subtask(ConditionNode* node);
    static void set_current_subtask(ActionNodeBase* node);
    static void set_failure_reason(FailureReason reason);
private:
    static void init_base();
    template <typename T> static std::shared_ptr<T> shared_entity_ptr(T* type_ptr);
    inline static FailureExplanations _failure_explanations;
    inline static HospitalState _hospital_state;
    inline static RobotState _robot_state;
    inline static ModelsSharedPtr _model_states;
    inline static Person op_scrubs_2 = {10, "OpScrubs_2", { 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0, Role::medical_professional};
};

#endif //KNOWLEDGE_BASE_H
