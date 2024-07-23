#ifndef KB_TYPES_H
#define KB_TYPES_H

#include "geometry_msgs/PoseStamped.h"
#include "gazebo_msgs/ModelStates.h"
#include <string>
#include <memory>
#include <map>

enum Scenario : int { a, b, c };

enum Priority : int {
    EMERGENCY = 4,
    HIGH = 3,
    MEDIUM = 2,
    LOW = 1,
    IDLE = 0
};

enum PatientRequest { nurse, snack, medication, none };

enum FailureReason {
    missing_server = 0,
    aborted_by_server = 1,
    rejected_by_server = 2,
    no_snacks = 3,
    no_medication = 4,
    no_cleaning_supplies = 5,
    nonexistent_patient = 6,
    too_contaminated = 7
};

enum Role : int16_t { invalid = -1, visitor, patient, medical_professional };

enum ContaminationLevel : uint16_t { clean, dirty, filthy };

struct Position3D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

struct Entity {
    Entity(uint16_t i, const char* n, Orientation o): id{i}, name{n}, orientation{o} {}
    virtual ~Entity() { }
    Orientation orientation;
    uint16_t id;
    std::string name;
};

struct EntityWithModel : public Entity {
    EntityWithModel(uint16_t i, const char* n, Orientation o, double x_off, double y_off): Entity{i, n, o}, x_offset{x_off}, y_offset{y_off} { }
    double x_offset;
    double y_offset;
};

struct Person : public EntityWithModel {
    Person(uint16_t uid, const char* n, Orientation o, double x_off, double y_off, Role r): EntityWithModel{uid, n, o, x_off, y_off}, role{r} { }
    Role role;
};

struct Object : public EntityWithModel {
    Object(uint16_t i, const char* n, Orientation o, double x_off, double y_off): EntityWithModel{i, n, o, x_off, y_off} { }
};

struct Patient : public Person {
    Patient(uint16_t i, const char* n, Orientation o, double x_off, double y_off, PatientRequest request): Person{i, n, o, x_off, y_off, Role::patient}, patient_request{request} { }
    PatientRequest patient_request;
};

struct Room : public Entity {
    Room(uint16_t i, const char* n, Orientation o, Position3D pos, ContaminationLevel contam_level): Entity{i, n, o}, position{pos}, contamination_level{contam_level} { }
    Position3D position;
    ContaminationLevel contamination_level;
};

typedef std::shared_ptr<Entity> EntitySharedPtr;
typedef std::shared_ptr<Room> RoomSharedPtr;
typedef std::shared_ptr<EntityWithModel> EntityWithModelSharedPtr;
typedef std::shared_ptr<Person> PersonSharedPtr;
typedef std::shared_ptr<Patient> PatientSharedPtr;
typedef std::map<FailureReason, std::string> FailureExplanations;
typedef std::shared_ptr<geometry_msgs::PoseStamped> PoseSharedPtr;
typedef boost::shared_ptr<const gazebo_msgs::ModelStates> ModelsSharedPtr;

#endif//KB_TYPES_H