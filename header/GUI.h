#ifndef GUI_H
#define GUI_H

/*********************************** INCLUDES ********************************/
#include "Model.h"

/******************************* FUNCTION DEFINITIONS ***************************/

// Initializes GLFW with error callback. Selects version of 
// OpenGL/GLSL. Creates the main application window. Initializes ImGui and the 
// GLFW/OpenGL backends. Instantiates the Model (Model.h) and Window 
// (UserInput.h) class. Enters loop for event handling and rendering. Cleans up
// ImGui and GLFW resources.
int RunGUI(Model &model);

#endif
