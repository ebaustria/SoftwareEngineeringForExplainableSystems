#ifndef KNOWLEDGE_BASE_H
#define KNOWLEDGE_BASE_H

#include "map"
#include "core/common_types.h"

struct RobotState {
    int snacks, meds, cleaning_supplies;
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

class KnowledgeBase {
public:
    ~KnowledgeBase() {
        for (std::map<std::string, Entity*>::iterator it = _knowledge_base.begin(); it != _knowledge_base.end(); ++it) {
            delete it->second;
        }
    }

    static void init_scenario_a();
    static void init_scenario_b();
private:
    static void init_base();
    inline static std::map<std::string, Entity*> _knowledge_base;
};

#endif //KNOWLEDGE_BASE_H
