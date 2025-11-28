// Renderer.h
// Handles drawing of the robotic arm using OpenGL

#pragma once
#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <fstream> 
#include <sstream> 
#include "../header/Utils.h"

namespace Mech524   {
namespace Graphics  {

struct RobotPart{
    unsigned int VAO;
    int VertexCount;
    float Length;
    bool IsActive;
};

class Renderer{
public:
    Renderer();
    ~Renderer();

    // Initializes GLFW, creates window, loads shaders, loads OpenGL with GLAD
    bool Init();

    // loop: clears screen and pools events
    // Will return false if the user closes the window
    void Render(const ArmConfig& CurrentPose);

    //Check if user closed the window
    bool IsOpen();

    //Clean up memory when closing
    void Close();

    // Configuration for the arm
    void SetupLink(int ID, std::string FileName, float Length);

private:
    GLFWwindow* MWindow;
    const int WindowWidth = 1200;
    const int WindowHeight = 720;

    unsigned int ShaderProgram;     // ID of the compiled shader

    std::vector<RobotPart> Parts;

    // Variables for fps
    double LastTime;
    int NbFrames;

    void CompileShaders();
    // Function to print Shader errors
    void CheckCompileErrors(unsigned int Shader, std::string type);

    // Function to load STL files in ASCII
    std::vector<float> LoadSTL(const std::string& FileName);

    unsigned int DebugVAO, DebugVBO; 
    
    void SetupDebugAxes();
    void DrawDebugAxes(const glm::mat4& ModelMatrix); 
    

};
} // namespace Graphics
} // namespace Mech524