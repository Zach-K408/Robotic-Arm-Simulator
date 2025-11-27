// Renderer.h
// Handles drawing of the robotic arm using OpenGL

#pragma once
#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include "../Utils.h"

namespace Mech524   {
namespace Graphics  {

struct Mesh{
    std::vector<float> Vertices;
    unsigned int VAO, VBO;
    int VertexCount;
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

private:
    GLFWwindow* MWindow;
    const int WindowWidth = 1200;
    const int WindowHeight = 720;

    unsigned int ShaderProgram;     // ID of the compiled shader
    unsigned int VAO;               // Vertex array object (mesh wrapper)
    unsigned int VBO;               // Vertex buffer objecter (raw data)

    // Variables for fps
    double LastTime;
    int NbFrames;

    void SetupMesh();
    void CompileShaders();
    // Function to print Shader errors
    void CheckCompileErrors(unsigned int Shader, std::string type);

};
} // namespace Graphics
} // namespace Mech524