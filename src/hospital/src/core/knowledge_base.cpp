#include "core/knowledge_base.h"
#include "ros/ros.h"


void KnowledgeBase::init_base() {
    _knowledge_base["OpScrubs_1"] = new Person({ 0.0, 0.0, 0.0, 1.0 }, -1.0, -1.0);
        _knowledge_base["OpScrubs_2"] = new Person({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0);
        _knowledge_base["OpScrubs_3"] = new Person({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        _knowledge_base["OpScrubs_5"] = new Person({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.5);
        _knowledge_base["MaleVisitorOnPhone_1"] = new Person({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        _knowledge_base["MaleVisitorSit_1"] = new Person({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0);
        _knowledge_base["MaleVisitorSit_2"] = new Person({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        _knowledge_base["FemaleVisitor_1"] = new Person({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        _knowledge_base["FemaleVisitorSit_2"] = new Person({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        _knowledge_base["VendingMachine_1"] = new Object({ 0.0, 0.0, 1.0, 1.0 }, 0.0, -1.0);
        _knowledge_base["VendingMachine_2"] = new Object({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
        _knowledge_base["Toilet_1"] = new Object({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
        _knowledge_base["Toilet_2"] = new Object({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
        _knowledge_base["Toilet_3"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
        _knowledge_base["Toilet_4"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        _knowledge_base["Toilet_5"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
        _knowledge_base["Toilet_6"] = new Object({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        _knowledge_base["MopCart3_1"] = new Object({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
}

void KnowledgeBase::init_scenario_a() {
    ROS_WARN("INITIALIZING SCENARIO A");
    KnowledgeBase::init_base();
    _knowledge_base["MalePatientBed_1"] = new Patient({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0, PatientRequest::medication);
    _knowledge_base["ElderMalePatient_1"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::none);
    _knowledge_base["ElderLadyPatient_2"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::none);
    _knowledge_base["ElderMalePatient_2"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::nurse);
    _knowledge_base["ElderLadyPatient_1"] = new Patient({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0, PatientRequest::snack);
    _knowledge_base["PatientFSit_1"] = new Patient({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0, PatientRequest::nurse);
    _knowledge_base["PatientWheelChair_1"] = new Patient({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0, PatientRequest::none);
    _knowledge_base["Room_A"] = new Room({ 0.0, 0.0, -0.7, 0.7 }, { -19.1375, -7.1229, 0.0 }, true);
    _knowledge_base["Room_B"] = new Room({ 0.0, 0.0 -0.7, 0.7 }, { -33.084, -7.04748, 0.0 }, false);
    _knowledge_base["Room_C"] = new Room({ 0.0, 0.0, 1.0, 0.0 }, { -36.8394, -4.34988, 0.0 }, true);
    _knowledge_base["Room_D"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -34.6746, 8.20617, 0.0 }, false);
    _knowledge_base["Room_E"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -32.785, 8.10384, 0.0 }, false);
    _knowledge_base["Room_F"] = new Room({ 0.0, 0.0, 0.7, 0.7 }, { -18.9124, 8.0539, 0.0 }, false);
}

void KnowledgeBase::init_scenario_b() {
    ROS_WARN("INITIALIZING SCENARIO B");
    KnowledgeBase::init_base();
}