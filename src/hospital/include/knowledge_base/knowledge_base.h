#ifndef KNOWLEDGE_BASE_H
#define KNOWLEDGE_BASE_H

#include "knowledge_base/kb_types.h"
#include "knowledge_base/hospital_state.h"
#include "knowledge_base/robot_state.h"
#include "scheduler/priority_scheduler.h"
#include "task/abstract_task.h"

class KnowledgeBase {
public:
    static void init(Scenario scenario, PoseSharedPtr pose, ModelsSharedPtr models);
    static PersonSharedPtr find_person(uint16_t id);
    static PatientSharedPtr find_patient(uint16_t id);
    static EntitySharedPtr find_entity(uint16_t id);
    static EntityWithModelSharedPtr find_entity_with_model(uint16_t entity_id);
    static RoomSharedPtr find_room(uint16_t room_id);
    static Orientation find_orientation(uint16_t id);
    static RobotState* robot_state();
    static PoseSharedPtr robot_pose();
    static ModelsSharedPtr models();
    static void update_state(RobotState& robot_state, uint16_t room_id, ContaminationLevel& new_contam_level);
    static void update_state(RobotState& robot_state, uint16_t patient_id, PatientRequest& request);
    static void set_current_task(TaskSharedPtr task);
    static void set_current_subtask(ConditionNode* node);
    static void set_current_subtask(ActionNodeBase* node);
    static void set_last_failure(FailureReason reason);
private:
    inline static RobotState _robot_state;
    inline static ModelsSharedPtr _model_states;
};

#endif//KNOWLEDGE_BASE_H