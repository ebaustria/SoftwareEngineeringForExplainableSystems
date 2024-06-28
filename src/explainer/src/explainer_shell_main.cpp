
#include <ros/init.h>
#include <shell/explainer_shell.h>

int main(int argc, char **argv) {
    ros::init(argc, argv, "explainer_shell");

    ExplainerShell explainer_shell;

    explainer_shell.run();

    return 0;
}

