#ifndef INITIALIZER_H
#define INITIALIZER_H

#include "knowledge_base/kb_types.h"
#include "knowledge_base/knowledge_base.h"

class Initializer {
public:
    static void init(Scenario scenario, PoseSharedPtr pose, ModelsSharedPtr models);
};

#endif//INITIALIZER_H