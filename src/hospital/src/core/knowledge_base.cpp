#include "core/knowledge_base.h"
#include "ros/ros.h"


void KnowledgeBase::init_base() {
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

    _failure_explanations[FailureReason::missing_server] = "There is no action server to handle movement.";
    _failure_explanations[FailureReason::aborted_by_server] = "The action server aborted the movement action.";
    _failure_explanations[FailureReason::rejected_by_server] = "The action server rejected the movement request.";
    _failure_explanations[FailureReason::no_cleaning_supplies] = "Tiago did not have enough cleaning supplies to complete the cleaning task.";
    _failure_explanations[FailureReason::no_medication] = "Tiago is out of medication.";
    _failure_explanations[FailureReason::no_snacks] = "Tiago is out of snacks.";
}

void KnowledgeBase::init_scenario_a(PoseSharedPtr pose, ModelsSharedPtr models) {
    ROS_WARN("INITIALIZING SCENARIO A");
    KnowledgeBase::init_base();
    Patient male_patient_bed_1(18, "MalePatientBed_1", { 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0, PatientRequest::medication);
    _hospital_state[18] = std::make_shared<Patient>(male_patient_bed_1);
    _hospital_state[19] = shared_entity_ptr<Patient>(new Patient(19, "ElderMalePatient_1", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::none));
    _hospital_state[20] = shared_entity_ptr<Patient>(new Patient(20, "ElderLadyPatient_2", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::none));
    _hospital_state[21] = shared_entity_ptr<Patient>(new Patient(21, "ElderMalePatient_2", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::nurse));
    _hospital_state[22] = shared_entity_ptr<Patient>(new Patient(22, "ElderLadyPatient_1", { 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::snack));
    _hospital_state[23] = shared_entity_ptr<Patient>(new Patient(23, "PatientFSit_1", { 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, PatientRequest::nurse));
    _hospital_state[24] = shared_entity_ptr<Patient>(new Patient(24, "PatientWheelChair_1", { 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0, PatientRequest::none));
    _hospital_state[25] = shared_entity_ptr<Room>(new Room(25, "Room_A", { 0.0, 0.0, -0.7, 0.7 }, { -19.1375, -7.1229, 0.0 }, true));
    _hospital_state[26] = shared_entity_ptr<Room>(new Room(26, "Room_B", { 0.0, 0.0, -0.7, 0.7 }, { -33.084, -7.04748, 0.0 }, true));
    _hospital_state[27] = shared_entity_ptr<Room>(new Room(27, "Room_C", { 0.0, 0.0, 1.0, 0.0 }, { -36.8394, -4.34988, 0.0 }, true));
    _hospital_state[28] = shared_entity_ptr<Room>(new Room(28, "Room_D", { 0.0, 0.0, 0.7, 0.7 }, { -34.6746, 8.20617, 0.0 }, true));
    _hospital_state[29] = shared_entity_ptr<Room>(new Room(29, "Room_E", { 0.0, 0.0, 0.7, 0.7 }, { -32.785, 8.10384, 0.0 }, true));
    _hospital_state[30] = shared_entity_ptr<Room>(new Room(30, "Room_F", { 0.0, 0.0, 0.7, 0.7 }, { -18.9124, 8.0539, 0.0 }, true));

    _robot_state.snacks = 1;
    _robot_state.meds = 1;
    _robot_state.cleaning_supplies = 1;
    _robot_state.current_pose = pose;

    _model_states = models;
}

void KnowledgeBase::init_scenario_b() {
    ROS_WARN("INITIALIZING SCENARIO B");
    KnowledgeBase::init_base();
}

template <typename T> std::shared_ptr<T> KnowledgeBase::shared_entity_ptr(T* type_ptr) {
    return std::shared_ptr<T>(type_ptr);
}

PersonSharedPtr KnowledgeBase::find_person(int id) {
    EntitySharedPtr entity = find_entity(id);

    PersonSharedPtr person = std::dynamic_pointer_cast<Person>(entity);
    assert(person != 0);

    return person;
}

PatientSharedPtr KnowledgeBase::find_patient(int id) {
    EntitySharedPtr entity = find_entity(id);
    PatientSharedPtr patient = std::dynamic_pointer_cast<Patient>(entity);

    assert(patient != 0);

    return patient;
}

EntitySharedPtr KnowledgeBase::find_entity(int id) {
    EntitySharedPtr entity = _hospital_state.find(id)->second;

    assert(entity != 0);

    return entity;
}

EntityWithModelSharedPtr KnowledgeBase::find_entity_with_model(int entity_id) {
    EntitySharedPtr entity = find_entity(entity_id);
    EntityWithModelSharedPtr entity_with_model = std::dynamic_pointer_cast<EntityWithModel>(entity);

    assert(entity_with_model != 0);

    return entity_with_model;
}

RoomSharedPtr KnowledgeBase::find_room(int room_id) {
    EntitySharedPtr entity = find_entity(room_id);
    RoomSharedPtr room = std::dynamic_pointer_cast<Room>(entity);

    assert(room != 0);

    return room;
}

Orientation KnowledgeBase::find_orientation(int id) {
    return _hospital_state.find(id)->second->orientation;
}

RobotState* KnowledgeBase::robot_state() {
    return &_robot_state;
}

PoseSharedPtr KnowledgeBase::robot_pose() {
    return _robot_state.current_pose;
}

ModelsSharedPtr KnowledgeBase::models() {
    return _model_states;
}

void KnowledgeBase::update_state(RobotState& robot_state, int room_id, bool is_dirty) {
    _robot_state.cleaning_supplies = robot_state.cleaning_supplies;
    _robot_state.meds = robot_state.meds;
    _robot_state.snacks = robot_state.snacks;

    RoomSharedPtr room = KnowledgeBase::find_room(room_id);

    room->is_dirty = is_dirty;

    ROS_WARN("Updated state:");
    ROS_WARN("cleaning supplies: %d", _robot_state.cleaning_supplies);
    ROS_WARN("is_dirty: %d", room->is_dirty);
}

void KnowledgeBase::update_state(RobotState& robot_state, int patient_id, PatientRequest& request) {
    _robot_state.cleaning_supplies = robot_state.cleaning_supplies;
    _robot_state.meds = robot_state.meds;
    _robot_state.snacks = robot_state.snacks;

    PatientSharedPtr patient = KnowledgeBase::find_patient(patient_id);

    patient->patient_request = request;

    ROS_WARN("Updated state:");
    ROS_WARN("meds: %d", _robot_state.meds);
    ROS_WARN("snacks: %d", _robot_state.snacks);
    ROS_WARN("patient_request: %d", patient->patient_request);
}

void KnowledgeBase::set_current_subtask(ConditionNode* node) {
    Subtask subtask{ uid: node->UID(), name: node->name(), path: node->fullPath(), type: node->type() };
    _robot_state.current_subtask = subtask;
}

void KnowledgeBase::set_current_subtask(ActionNodeBase* node) {
    Subtask subtask{ uid: node->UID(), name: node->name(), path: node->fullPath(), type: node->type() };
    _robot_state.current_subtask = subtask;
}

void KnowledgeBase::set_failure_reason(FailureReason reason) {
    std::string failure_explanation = _failure_explanations.find(reason)->second;
    _robot_state.failure_reason = failure_explanation;
}
