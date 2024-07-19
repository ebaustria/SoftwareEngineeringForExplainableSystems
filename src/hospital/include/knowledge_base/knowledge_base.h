#ifndef KNOWLEDGE_BASE_H
#define KNOWLEDGE_BASE_H

#include "knowledge_base/kb_types.h"
#include "knowledge_base/hospital_state.h"
#include "knowledge_base/robot_state.h"
#include "task/abstract_task.h"

class KnowledgeBase {
public:
    static void init(Scenario scenario, PoseSharedPtr pose, ModelsSharedPtr models);
    static PersonSharedPtr find_person(int id);
    static PatientSharedPtr find_patient(int id);
    static EntitySharedPtr find_entity(int id);
    static EntityWithModelSharedPtr find_entity_with_model(int entity_id);
    static RoomSharedPtr find_room(int room_id);
    static Orientation find_orientation(int id);
    static RobotState* robot_state();
    static PoseSharedPtr robot_pose();
    static ModelsSharedPtr models();
    static void update_state(RobotState& robot_state, int room_id, bool is_dirty);
    static void update_state(RobotState& robot_state, int patient_id, PatientRequest& request);
    static void set_current_task(AbstractTask* task);
    static void set_current_subtask(ConditionNode* node);
    static void set_current_subtask(ActionNodeBase* node);
    static void set_last_failure(FailureReason reason);
private:
    // inline static HospitalState _hospital_state;
    inline static RobotState _robot_state;
    inline static ModelsSharedPtr _model_states;
};

#endif//KNOWLEDGE_BASE_H