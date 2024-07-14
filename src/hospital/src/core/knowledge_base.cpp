#include "core/knowledge_base.h"
#include "ros/ros.h"


void KnowledgeBase::init_base() {
    _hospital_state["OpScrubs_1"] = new Doctor({ 0.0, 0.0, 0.0, 1.0 }, -1.0, -1.0, 0);
    _hospital_state["OpScrubs_2"] = new Doctor({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0, 1);
    _hospital_state["OpScrubs_3"] = new Doctor({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, 2);
    _hospital_state["OpScrubs_5"] = new Doctor({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.5, 3);
    _hospital_state["MaleVisitorOnPhone_1"] = new Visitor({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, 4);
    _hospital_state["MaleVisitorSit_1"] = new Visitor({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0, 5);
    _hospital_state["MaleVisitorSit_2"] = new Visitor({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, 6);
    _hospital_state["FemaleVisitor_1"] = new Visitor({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, 7);
    _hospital_state["FemaleVisitorSit_2"] = new Visitor({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0, 8);
    _hospital_state["VendingMachine_1"] = new Object({ 0.0, 0.0, 1.0, 1.0 }, 0.0, -1.0);
    _hospital_state["VendingMachine_2"] = new Object({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
    _hospital_state["Toilet_1"] = new Object({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
    _hospital_state["Toilet_2"] = new Object({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
    _hospital_state["Toilet_3"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
    _hospital_state["Toilet_4"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
    _hospital_state["Toilet_5"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
    _hospital_state["Toilet_6"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
    _hospital_state["MopCart3_1"] = new Object({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);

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
    _hospital_state["MalePatientBed_1"] = new Patient({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0, 9, PatientRequest::medication);
    _hospital_state["ElderMalePatient_1"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, 10, PatientRequest::none);
    _hospital_state["ElderLadyPatient_2"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, 11, PatientRequest::none);
    _hospital_state["ElderMalePatient_2"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, 12, PatientRequest::nurse);
    _hospital_state["ElderLadyPatient_1"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, 13, PatientRequest::snack);
    _hospital_state["PatientFSit_1"] = new Patient({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, 14, PatientRequest::nurse);
    _hospital_state["PatientWheelChair_1"] = new Patient({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0, 15, PatientRequest::none);
    _hospital_state["Room_A"] = new Room({ 0.0, 0.0, -0.7, 0.7 }, { -19.1375, -7.1229, 0.0 }, true);
    _hospital_state["Room_B"] = new Room({ 0.0, 0.0, -0.7, 0.7 }, { -33.084, -7.04748, 0.0 }, true);
    _hospital_state["Room_C"] = new Room({ 0.0, 0.0, 1.0, 0.0 }, { -36.8394, -4.34988, 0.0 }, true);
    _hospital_state["Room_D"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -34.6746, 8.20617, 0.0 }, true);
    _hospital_state["Room_E"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -32.785, 8.10384, 0.0 }, true);
    _hospital_state["Room_F"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -18.9124, 8.0539, 0.0 }, true);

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

Person* KnowledgeBase::find_person(std::string& person_name) {
    Entity* entity = _hospital_state.find(person_name)->second;
    Person* person = dynamic_cast<Person*>(entity);

    assert(person != 0);

    return person;
}

Patient* KnowledgeBase::find_patient(std::string& patient_name) {
    Entity* entity = _hospital_state.find(patient_name)->second;
    Patient* patient = dynamic_cast<Patient*>(entity);

    assert(patient != 0);

    return patient;
}

EntityWithModel* KnowledgeBase::find_entity_with_model(std::string& entity_name) {
    Entity* entity = _hospital_state.find(entity_name)->second;
    EntityWithModel* entity_with_model = dynamic_cast<EntityWithModel*>(entity);

    assert(entity_with_model != 0);

    return entity_with_model;
}

Room* KnowledgeBase::find_room(std::string& room_name) {
    Entity* entity = _hospital_state.find(room_name)->second;
    Room* room = dynamic_cast<Room*>(entity);

    assert(room != 0);

    return room;
}

Orientation KnowledgeBase::find_orientation(std::string& name) {
    return _hospital_state.find(name)->second->orientation;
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

void KnowledgeBase::update_state(RobotState& robot_state, std::string& room_name, bool is_dirty) {
    _robot_state.cleaning_supplies = robot_state.cleaning_supplies;
    _robot_state.meds = robot_state.meds;
    _robot_state.snacks = robot_state.snacks;

    Room* room = KnowledgeBase::find_room(room_name);

    room->is_dirty = is_dirty;

    ROS_WARN("Updated state:");
    ROS_WARN("cleaning supplies: %d", _robot_state.cleaning_supplies);
    ROS_WARN("is_dirty: %d", room->is_dirty);
}

void KnowledgeBase::update_state(RobotState& robot_state, std::string& patient_name, PatientRequest& request) {
    _robot_state.cleaning_supplies = robot_state.cleaning_supplies;
    _robot_state.meds = robot_state.meds;
    _robot_state.snacks = robot_state.snacks;

    Patient* patient = KnowledgeBase::find_patient(patient_name);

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
