#include "knowledge_base/hospital_state.h"
#include "ros/ros.h"


void HospitalState::init_base() {
    _hospital_state[0] = shared_entity_ptr<Object>(new Object(0, "VendingMachine_1", { 0.0, 0.0, 1.0, 1.0 }, 0.0, -1.0));
    _hospital_state[1] = shared_entity_ptr<Object>(new Object(1, "VendingMachine_2", { 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0));
    _hospital_state[2] = shared_entity_ptr<Object>(new Object(2, "Toilet_1", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0));
    _hospital_state[3] = shared_entity_ptr<Object>(new Object(3, "Toilet_2", { 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0));
    _hospital_state[4] = shared_entity_ptr<Object>(new Object(4, "Toilet_3", { 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2));
    _hospital_state[5] = shared_entity_ptr<Object>(new Object(5, "Toilet_4", { 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0));
    _hospital_state[6] = shared_entity_ptr<Object>(new Object(6, "Toilet_5", { 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2));
    _hospital_state[7] = shared_entity_ptr<Object>(new Object(7, "Toilet_6", { 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0));
    _hospital_state[8] = shared_entity_ptr<Object>(new Object(8, "MopCart3_1", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0));
    _hospital_state[9] = shared_entity_ptr<Person>(new Person(9, "OpScrubs_1", { 0.0, 0.0, 0.0, 1.0 }, -1.0, -1.0, Role::medical_professional));
    _hospital_state[10] = shared_entity_ptr<Person>(new Person(10, "OpScrubs_2", { 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0, Role::medical_professional));
    _hospital_state[11] = shared_entity_ptr<Person>(new Person(11, "OpScrubs_3", { 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, Role::medical_professional));
    _hospital_state[12] = shared_entity_ptr<Person>(new Person(12, "OpScrubs_5", { 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.5, Role::medical_professional));
    _hospital_state[13] = shared_entity_ptr<Person>(new Person(13, "MaleVisitorOnPhone_1", { 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, Role::visitor));
    _hospital_state[14] = shared_entity_ptr<Person>(new Person(14, "MaleVisitorSit_1", { 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0, Role::visitor));
    _hospital_state[15] = shared_entity_ptr<Person>(new Person(15, "MaleVisitorSit_2", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, Role::visitor));
    _hospital_state[16] = shared_entity_ptr<Person>(new Person(16, "FemaleVisitor_1", { 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, Role::visitor));
    _hospital_state[17] = shared_entity_ptr<Person>(new Person(17, "FemaleVisitorSit_2", { 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0, Role::visitor));
}

void HospitalState::init_scenario_a() {
    ROS_WARN("[HOSPITAL_MAIN] INITIALIZING SCENARIO A");
    HospitalState::init_base();
    _hospital_state[18] = shared_entity_ptr<Patient>(new Patient(18, "MalePatientBed_1", { 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0, PatientRequest::medication));
    _hospital_state[19] = shared_entity_ptr<Patient>(new Patient(19, "ElderMalePatient_1", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::none));
    _hospital_state[20] = shared_entity_ptr<Patient>(new Patient(20, "ElderLadyPatient_2", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::none));
    _hospital_state[21] = shared_entity_ptr<Patient>(new Patient(21, "ElderMalePatient_2", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::medication));
    _hospital_state[22] = shared_entity_ptr<Patient>(new Patient(22, "ElderLadyPatient_1", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::snack));
    _hospital_state[23] = shared_entity_ptr<Patient>(new Patient(23, "PatientFSit_1", { 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, PatientRequest::nurse));
    _hospital_state[24] = shared_entity_ptr<Patient>(new Patient(24, "PatientWheelChair_1", { 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0, PatientRequest::none));
    _hospital_state[25] = shared_entity_ptr<Room>(new Room(25, "Room_A", { 0.0, 0.0, -0.7, 0.7 }, { -19.1375, -7.1229, 0.0 }, ContaminationLevel::dirty));
    _hospital_state[26] = shared_entity_ptr<Room>(new Room(26, "Room_B", { 0.0, 0.0, -0.7, 0.7 }, { -33.084, -7.04748, 0.0 }, ContaminationLevel::dirty));
    _hospital_state[27] = shared_entity_ptr<Room>(new Room(27, "Room_C", { 0.0, 0.0, 1.0, 0.0 }, { -36.8394, -4.34988, 0.0 }, ContaminationLevel::dirty));
    _hospital_state[28] = shared_entity_ptr<Room>(new Room(28, "Room_D", { 0.0, 0.0, 0.7, 0.7 }, { -34.6746, 8.20617, 0.0 }, ContaminationLevel::filthy));
    _hospital_state[29] = shared_entity_ptr<Room>(new Room(29, "Room_E", { 0.0, 0.0, 0.7, 0.7 }, { -32.785, 8.10384, 0.0 }, ContaminationLevel::filthy));
    _hospital_state[30] = shared_entity_ptr<Room>(new Room(30, "Room_F", { 0.0, 0.0, 0.7, 0.7 }, { -18.9124, 8.0539, 0.0 }, ContaminationLevel::dirty));
}

void HospitalState::init_scenario_b() {
    ROS_WARN("[HOSPITAL_MAIN] INITIALIZING SCENARIO B");
    HospitalState::init_base();
    _hospital_state[18] = shared_entity_ptr<Patient>(new Patient(18, "MalePatientBed_1", { 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0, PatientRequest::snack));
    _hospital_state[19] = shared_entity_ptr<Patient>(new Patient(19, "ElderMalePatient_1", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::nurse));
    _hospital_state[20] = shared_entity_ptr<Patient>(new Patient(20, "ElderLadyPatient_2", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::nurse));
    _hospital_state[21] = shared_entity_ptr<Patient>(new Patient(21, "ElderMalePatient_2", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::snack));
    _hospital_state[22] = shared_entity_ptr<Patient>(new Patient(22, "ElderLadyPatient_1", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::medication));
    _hospital_state[23] = shared_entity_ptr<Patient>(new Patient(23, "PatientFSit_1", { 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, PatientRequest::nurse));
    _hospital_state[24] = shared_entity_ptr<Patient>(new Patient(24, "PatientWheelChair_1", { 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0, PatientRequest::snack));
    _hospital_state[25] = shared_entity_ptr<Room>(new Room(25, "Room_A", { 0.0, 0.0, -0.7, 0.7 }, { -19.1375, -7.1229, 0.0 }, ContaminationLevel::clean));
    _hospital_state[26] = shared_entity_ptr<Room>(new Room(26, "Room_B", { 0.0, 0.0, -0.7, 0.7 }, { -33.084, -7.04748, 0.0 }, ContaminationLevel::dirty));
    _hospital_state[27] = shared_entity_ptr<Room>(new Room(27, "Room_C", { 0.0, 0.0, 1.0, 0.0 }, { -36.8394, -4.34988, 0.0 }, ContaminationLevel::clean));
    _hospital_state[28] = shared_entity_ptr<Room>(new Room(28, "Room_D", { 0.0, 0.0, 0.7, 0.7 }, { -34.6746, 8.20617, 0.0 }, ContaminationLevel::clean));
    _hospital_state[29] = shared_entity_ptr<Room>(new Room(29, "Room_E", { 0.0, 0.0, 0.7, 0.7 }, { -32.785, 8.10384, 0.0 }, ContaminationLevel::filthy));
    _hospital_state[30] = shared_entity_ptr<Room>(new Room(30, "Room_F", { 0.0, 0.0, 0.7, 0.7 }, { -18.9124, 8.0539, 0.0 }, ContaminationLevel::clean));
}

template <typename T> std::shared_ptr<T> HospitalState::shared_entity_ptr(T* type_ptr) {
    return std::shared_ptr<T>(type_ptr);
}

PersonSharedPtr HospitalState::find_person(uint16_t id) {
    EntitySharedPtr entity = find_entity(id);

    PersonSharedPtr person = std::dynamic_pointer_cast<Person>(entity);
    assert(person != 0);

    return person;
}

PatientSharedPtr HospitalState::find_patient(uint16_t id) {
    EntitySharedPtr entity = find_entity(id);
    PatientSharedPtr patient = std::dynamic_pointer_cast<Patient>(entity);

    assert(patient != 0);

    return patient;
}

EntitySharedPtr HospitalState::find_entity(uint16_t id) {
    EntitySharedPtr entity = _hospital_state.find(id)->second;

    assert(entity != 0);

    return entity;
}

EntityWithModelSharedPtr HospitalState::find_entity_with_model(uint16_t entity_id) {
    EntitySharedPtr entity = find_entity(entity_id);
    EntityWithModelSharedPtr entity_with_model = std::dynamic_pointer_cast<EntityWithModel>(entity);

    assert(entity_with_model != 0);

    return entity_with_model;
}

RoomSharedPtr HospitalState::find_room(uint16_t room_id) {
    EntitySharedPtr entity = find_entity(room_id);
    RoomSharedPtr room = std::dynamic_pointer_cast<Room>(entity);

    assert(room != 0);

    return room;
}

Orientation HospitalState::find_orientation(uint16_t id) {
    return _hospital_state.find(id)->second->orientation;
}
