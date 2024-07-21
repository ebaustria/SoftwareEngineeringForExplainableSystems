#ifndef HOSPITAL_STATE_H
#define HOSPITAL_STATE_H

#include <behaviortree_cpp/bt_factory.h>
#include "knowledge_base/kb_types.h"

#include <map>
#include <iostream>
#include <unordered_set>
#include <string>

using namespace BT;

static const std::unordered_set<uint16_t> patients({ 18, 19, 20, 21, 22, 23, 24 });
typedef std::map<uint16_t, EntitySharedPtr> HospitalStateMap;

class HospitalState {
public:
    static void init_scenario_a();
    static void init_scenario_b();
    static PersonSharedPtr find_person(uint16_t id);
    static PatientSharedPtr find_patient(uint16_t id);
    static EntitySharedPtr find_entity(uint16_t id);
    static EntityWithModelSharedPtr find_entity_with_model(uint16_t entity_id);
    static RoomSharedPtr find_room(uint16_t room_id);
    static Orientation find_orientation(uint16_t id);
private:
    static void init_base();
    template <typename T> static std::shared_ptr<T> shared_entity_ptr(T* type_ptr);
    inline static HospitalStateMap _hospital_state;
};

#endif //HOSPITAL_STATE_H
