#include "map"
#include "core/common_types.h"
/*
enum PatientRequest { nurse, snack, medication, none };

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
        for (std::map<std::string, Entity*>::iterator it = _nav_data_map.begin(); it != _nav_data_map.end(); ++it) {
            delete it->second;
        }
    }
private:
    static std::map<std::string, Entity*> initialize() {
        std::map<std::string, Entity*> nav_map;
        nav_map["OpScrubs_1"] = new Person({ 0.0, 0.0, 0.0, 1.0 }, -1.0, -1.0);
        nav_map["OpScrubs_2"] = new Person({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0);
        nav_map["OpScrubs_3"] = new Person({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        nav_map["OpScrubs_5"] = new Person({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.5);
        nav_map["MaleVisitorOnPhone_1"] = new Person({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        nav_map["MaleVisitorSit_1"] = new Person({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0);
        nav_map["MaleVisitorSit_2"] = new Person({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        nav_map["FemaleVisitor_1"] = new Person({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        nav_map["FemaleVisitorSit_2"] = new Person({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        //nav_map["MalePatientBed_1"] = new Patient({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0);
        //nav_map["ElderMalePatient_1"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        //nav_map["ElderLadyPatient_2"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        //nav_map["ElderMalePatient_2"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        //nav_map["ElderLadyPatient_1"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        //nav_map["PatientFSit_1"] = new Patient({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        //nav_map["PatientWheelChair_1"] = new Patient({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0);
        nav_map["VendingMachine_1"] = new Object({ 0.0, 0.0, 1.0, 1.0 }, 0.0, -1.0);
        nav_map["VendingMachine_2"] = new Object({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
        nav_map["Toilet_1"] = new Object({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
        nav_map["Toilet_2"] = new Object({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
        nav_map["Toilet_3"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
        nav_map["Toilet_4"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        nav_map["Toilet_5"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
        nav_map["Toilet_6"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        nav_map["MopCart3_1"] = new Object({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
        // nav_map["Room_A"] = new Room({ 0.0, 0.0, -0.7, 0.7 }, { -19.1375, -7.1229, 0.0 });
        // nav_map["Room_B"] = new Room({ 0.0, 0.0 -0.7, 0.7 }, { -33.084, -7.04748, 0.0 });
        // nav_map["Room_C"] = new Room({ 0.0, 0.0, 1.0, 0.0 }, { -36.8394, -4.34988, 0.0 });
        // nav_map["Room_D"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -34.6746, 8.20617, 0.0 });
        // nav_map["Room_E"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -32.785, 8.10384, 0.0 });
        // nav_map["Room_F"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -18.9124, 8.0539, 0.0 });

        return nav_map;
    }
    inline static std::map<std::string, Entity*> _nav_data_map = initialize();
};
*/