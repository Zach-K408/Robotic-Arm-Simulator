/******************************************************************************
* File: GUI.cpp
* Purpose: Setup and run main application window for user input.
* Description: Initializes GLFW with error callback. Selects version of 
* OpenGL/GLSL. Creates the main application window. Initializes ImGui and the 
* GLFW/OpenGL backends. Instantiates Window (UserInput.h) class. Enters loop
* for event handling and rendering. Cleans up ImGui and GLFW resources.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "UserInput.h"
#include "Model.h"
#include <stdio.h>
#include <GLFW/glfw3.h>

/***************************** FUNCTION DEFINITIONS **************************/

/*=============================================================================
* Function: Prints an error message to console when GLFW encounters an internal
* error.
* Arguments: Error code (int), 
             Error description (const char*)
* Returns: None.
*/
static void glfw_error_callback(int error, const char* description) {
  fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

/*=============================================================================
* Function: Initializes GLFW with error callback. Selects version of 
* OpenGL/GLSL. Creates the main application window. Initializes ImGui and the 
* GLFW/OpenGL backends. Instantiates the Window (UserInput.h) class. Enters 
* loop for event handling and rendering. Calls RunSim() when "Start Simulation"
* button is pressed. Cleans up ImGui and GLFW resources.
* Arguments: model (Model).
* Returns: 0 on success and 1 on failure (int).
*/
int RunApp(Model &model) {   
    
  // Print error message and exit if GLFW initialization fails.
  glfwSetErrorCallback(glfw_error_callback);
  if (!glfwInit()) {
    return 1;
  };
 
// Select the appropraite OpenGL/GLSL version.
#if defined(IMGUI_IMPL_OPENGL_ES2)

  // GL ES 2.0 + GLSL 100 (WebGL 1.0).
  const char* glsl_version = "#version 100";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
  glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#elif defined(IMGUI_IMPL_OPENGL_ES3)

  // GL ES 3.0 + GLSL 300 es (WebGL 2.0).
  const char* glsl_version = "#version 300 es";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
  glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#elif defined(__APPLE__)

  // GL 3.2 + GLSL 150.
  const char* glsl_version = "#version 150";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); 
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            
#else

  // GL 3.0 + GLSL 130.
  const char* glsl_version = "#version 130";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);         
#endif
    
  // Create the main application window and its OpenGL rendering context.
  float main_scale = 
  ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
  GLFWwindow* window = glfwCreateWindow((int)(1280 * main_scale),
                                          (int)(800 * main_scale),
                                          "Robotic Arm Control Window",
                                          nullptr, nullptr);
  if (window == nullptr) {
    return 1; 
  }
  glfwMakeContextCurrent(window);
    
  // Enable vsync.
  glfwSwapInterval(1);
    
  // Verify versions.
  IMGUI_CHECKVERSION();

  // Initialize Dear ImGui state.
  ImGui::CreateContext();

  // Initialize Dear ImGui I/O structure.
  ImGuiIO& io = ImGui::GetIO(); (void)io;

  // Enable keyboard controls.
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

  // Set ImGui background style to dark.
  ImGui::StyleColorsDark();

  // Setup platform/renderer backends.
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init(glsl_version);
  ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

  // Instantiate the window class with the model.
  UserInput::Window W(model);

  while (!glfwWindowShouldClose(window)) {
        
    // Process window and input events.
    glfwPollEvents();

    // If window is minimized, reduce the frame rate.
    if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0) {
      ImGui_ImplGlfw_Sleep(10);
      continue;
    }

    // Start the Dear ImGui frame.
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // Format ImGui window.
    ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoTitleBar |
      ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoMove |
      ImGuiWindowFlags_NoCollapse |
      ImGuiWindowFlags_NoBringToFrontOnFocus |
      ImGuiWindowFlags_NoNavFocus;

    // Set ImGui window to full screen.
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

    // Create ImGui window with format flags.
    ImGui::Begin("FullScreenWindow", nullptr, flags);

    // Render custom input window. 
    W.Run();

    // Close ImGui window.
    ImGui::End();

    // Create draw list.
    ImGui::Render();

    // Get frame buffer size.
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);

    // Define viewport.
    glViewport(0, 0, display_w, display_h);

    // Set background colour.
    glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w,
                 clear_color.z * clear_color.w, clear_color.w);

    // Clear frame buffer.
    glClear(GL_COLOR_BUFFER_BIT);

    // Render draw list with OpenGL.
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    
    // Show rendered frame.
    glfwSwapBuffers(window);
  }

  // Cleanup ImGUI resources 
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  // Cleanup GLFW resources
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}
