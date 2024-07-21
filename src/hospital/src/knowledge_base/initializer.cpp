#include "knowledge_base/initializer.h"

void Initializer::init(InitializerConfig config) {
    KnowledgeBase::init(config.scenario, config.robot_pose, config.models);


    if (config.scenario == Scenario::a) {
        CheckPatientTask check_patient_task(KnowledgeBase::find_person(21), "CheckPatient", 21, config.factory);
        CleaningTask cleaning_task_1(KnowledgeBase::find_person(10), "CleanRoom", 29, config.factory);
        CleaningTask cleaning_task_2(KnowledgeBase::find_person(12), "CleanRoom", 27, config.factory);
        CleaningTask cleaning_task_3(KnowledgeBase::find_person(12), "CleanRoom", 26, config.factory);
        config.priority_scheduler->enqueue(&cleaning_task_1);
        config.priority_scheduler->enqueue(&cleaning_task_3);
        config.priority_scheduler->enqueue(&cleaning_task_2);
        config.priority_scheduler->enqueue(&check_patient_task);
        return;
    }
    if (config.scenario == Scenario::b) {
        EscortTask escort_task_1(KnowledgeBase::find_person(13), "EscortPerson", 13, 6, config.factory);
        CheckPatientTask check_patient_task(KnowledgeBase::find_person(12), "CheckPatient", 21, config.factory);
        CleaningTask cleaning_task_1(KnowledgeBase::find_person(9), "CleanRoom", 25, config.factory);
        IntroductionTask introduction_task(KnowledgeBase::find_person(13), "IntroductionTask", config.factory);
        config.priority_scheduler->enqueue(&escort_task_1);
        config.priority_scheduler->enqueue(&cleaning_task_1);
        config.priority_scheduler->enqueue(&introduction_task);
        config.priority_scheduler->enqueue(&check_patient_task);
    }
}