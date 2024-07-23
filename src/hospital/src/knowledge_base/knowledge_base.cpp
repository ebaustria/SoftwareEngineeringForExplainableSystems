#include "knowledge_base/knowledge_base.h"

#include "knowledge_base/hospital_state.h"
#include "ros/ros.h"

void KnowledgeBase::init(Scenario scenario, PoseSharedPtr pose, ModelsSharedPtr models) {
    _model_states = models;

    if (scenario == Scenario::a) {
        HospitalState::init_scenario_a();
        _robot_state.init_scenario_a(pose);
        return;
    }
    HospitalState::init_scenario_b();
    _robot_state.init_scenario_b(pose);
}

PersonSharedPtr KnowledgeBase::find_person(uint16_t id) {
    EntitySharedPtr entity = find_entity(id);

    PersonSharedPtr person = std::dynamic_pointer_cast<Person>(entity);
    assert(person != 0);

    return person;
}

PatientSharedPtr KnowledgeBase::find_patient(uint16_t id) {
    EntitySharedPtr entity = find_entity(id);
    PatientSharedPtr patient = std::dynamic_pointer_cast<Patient>(entity);

    assert(patient != 0);

    return patient;
}

EntitySharedPtr KnowledgeBase::find_entity(uint16_t id) {
    return HospitalState::find_entity(id);
}

EntityWithModelSharedPtr KnowledgeBase::find_entity_with_model(uint16_t entity_id) {
    EntitySharedPtr entity = find_entity(entity_id);
    EntityWithModelSharedPtr entity_with_model = std::dynamic_pointer_cast<EntityWithModel>(entity);

    assert(entity_with_model != 0);

    return entity_with_model;
}

RoomSharedPtr KnowledgeBase::find_room(uint16_t room_id) {
    EntitySharedPtr entity = find_entity(room_id);
    RoomSharedPtr room = std::dynamic_pointer_cast<Room>(entity);

    assert(room != 0);

    return room;
}

Orientation KnowledgeBase::find_orientation(uint16_t id) {
    return HospitalState::find_orientation(id);
}

RobotState* KnowledgeBase::robot_state() {
    return &_robot_state;
}

PoseSharedPtr KnowledgeBase::robot_pose() {
    return _robot_state.current_pose();
}

ModelsSharedPtr KnowledgeBase::models() {
    return _model_states;
}

void KnowledgeBase::update_state(RobotState& robot_state, uint16_t room_id, ContaminationLevel& new_contam_level) {
    _robot_state.cleaning_supplies(robot_state.cleaning_supplies());
    _robot_state.meds(robot_state.meds());
    _robot_state.snacks(robot_state.snacks());

    RoomSharedPtr room = KnowledgeBase::find_room(room_id);

    room->contamination_level = new_contam_level;

    ROS_WARN("[HOSPITAL_MAIN] Updated state:");
    ROS_WARN("[HOSPITAL_MAIN] cleaning supplies: %d", _robot_state.cleaning_supplies());
    ROS_WARN("[HOSPITAL_MAIN] contamination_level: %d", room->contamination_level);
}

void KnowledgeBase::update_state(RobotState& robot_state, uint16_t patient_id, PatientRequest& request) {
    _robot_state.cleaning_supplies(robot_state.cleaning_supplies());
    _robot_state.meds(robot_state.meds());
    _robot_state.snacks(robot_state.snacks());

    PatientSharedPtr patient = KnowledgeBase::find_patient(patient_id);

    patient->patient_request = request;

    ROS_WARN("[HOSPITAL_MAIN] Updated state:");
    ROS_WARN("[HOSPITAL_MAIN] meds: %d", _robot_state.meds());
    ROS_WARN("[HOSPITAL_MAIN] snacks: %d", _robot_state.snacks());
    ROS_WARN("[HOSPITAL_MAIN] patient_request: %d", patient->patient_request);
}

void KnowledgeBase::set_current_task(TaskSharedPtr task) {
    _robot_state.set_current_task(task);
}

void KnowledgeBase::set_current_subtask(ConditionNode* node) {
    Subtask subtask{ uid: node->UID(), name: node->name(), path: node->fullPath(), type: node->type() };
    _robot_state.current_subtask(subtask);
}

void KnowledgeBase::set_current_subtask(ActionNodeBase* node) {
    Subtask subtask{ uid: node->UID(), name: node->name(), path: node->fullPath(), type: node->type() };
    _robot_state.current_subtask(subtask);
}

void KnowledgeBase::set_last_failure(FailureReason reason) {
    _robot_state.set_last_failure(reason);
}
