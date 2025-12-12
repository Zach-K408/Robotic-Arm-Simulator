#include "GUI.h"
#include "Model.h"

int main() {

    // Instantiate model class (only instantiate once)
    Model model;

    // Run user input window
    RunGUI(model);

    return 0;
}