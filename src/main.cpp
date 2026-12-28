#include "gui.hpp"
#include "tests.hpp"
#include <string>

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        run_tests();
        test_optimizer();
        MechanicalModel initial_model;
        test_mbb(initial_model);
        return 0;
    }

    run_gui();
    return 0;
}