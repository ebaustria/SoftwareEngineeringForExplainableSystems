#ifndef EXPLAINER_BT_CHECK_UNSEARCHED_TABLES_H
#define EXPLAINER_BT_CHECK_UNSEARCHED_TABLES_H

using namespace BT;


class UnsearchedTableChecker {
public:
    UnsearchedTableChecker(): unsearched_tables(true) {}

    NodeStatus check() {
        if (unsearched_tables) {
            unsearched_tables = false;
            return NodeStatus::SUCCESS;
        }
        return NodeStatus::FAILURE;
    }

private:
    bool unsearched_tables; // shared information
};

#endif //EXPLAINER_BT_CHECK_UNSEARCHED_TABLES_H
