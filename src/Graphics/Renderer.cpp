#include "Renderer.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

namespace Mech524   {
namespace Graphics  {

Renderer::Renderer() : MWindow(nullptr), LastTime(0.0), NbFrames(0){}

Renderer::~Renderer(){
    Close();
}

// Vertex Shader, to convert 3D points to 2D screen coordinates
const char* VertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "uniform mat4 u_PVM;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = u_PVM * vec4(aPos, 1.0);\n"
    "}\0";

// Fragment Shader, to set a color for the pixels
const char* FragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(0.62f, 0.15f, 0.15f, 1.0f);\n" //Color red
    "}\n\0";

bool Renderer::Init(){
    //Initialize GLFW
    if (!glfwInit()){
        std::cerr << "Failed to initialize GLFW" <<std::endl;
        return false;
    }

    //Configure for OpenGL 4.6 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    MWindow = glfwCreateWindow(WindowWidth, WindowHeight, "Robotic Arm Simulator", nullptr, nullptr);
    if (MWindow == nullptr){
        std::cerr << "Failed to create GLFW Window" << std::endl;
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(MWindow);

    //Load OpenGL Drivers with GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    //Stup Viewport
    glViewport(0, 0, WindowWidth, WindowHeight);

    CompileShaders();
    SetupMesh();

    glfwSwapInterval(1);

    std::cout << "Graphics Initialized. OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    return true;
}

void Renderer::Render(const ArmConfig& CurrentPose){
    //Clear screen and reset to a color
    glClearColor(0.25f, 0.25f, 0.25f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    //activate the shader
    glUseProgram(ShaderProgram);

    // Set camera fixed
    glm::mat4 View = glm::lookAt(
        glm::vec3(2.0f, 2.0f, 2.0f), // Camera Position (High and to the right)
        glm::vec3(0.0f, 0.0f, 0.0f), // Look at Origin (0,0,0)
        glm::vec3(0.0f, 1.0f, 0.0f)  // Up Vector
    );

    glm::mat4 Projection = glm::perspective(glm::radians(45.0f), (float)WindowWidth / (float)WindowHeight, 0.1f, 100.0f);

    // Draw link 1 that is rotating
    glm::mat4 Model = glm::mat4(1.0f); // Identity Matrix
    
    // Rotation Logic
    // Note: JointAngles[0] is in Radians
    // Rotate around the Z-axis (0,0,1) by the angle from your trajectory
    Model = glm::rotate(Model, (float)CurrentPose.JointAngles[0], glm::vec3(0.0f, 0.0f, 1.0f));
    // Rotate around the Y-axis (0,1,0) by the angle from your trajectory
    Model = glm::rotate(Model, (float)CurrentPose.JointAngles[1], glm::vec3(0.0f, 1.0f, 0.0f));
    // Rotate around the X-axis (1,0,0) by the angle from your trajectory
    Model = glm::rotate(Model, (float)CurrentPose.JointAngles[2], glm::vec3(1.0f, 0.0f, 0.0f));

    // Combine matrices: Projection * View * Model
    glm::mat4 PVM = Projection * View * Model;

    // Send Matrix to Shader
    unsigned int PVMLoc = glGetUniformLocation(ShaderProgram, "u_PVM");
    glUniformMatrix4fv(PVMLoc, 1, GL_FALSE, glm::value_ptr(PVM));

    //Bind the mesh
    glBindVertexArray(VAO);

    //Draw the trangles
    glDrawArrays(GL_TRIANGLES, 0, 6);

    // FPS counter loop
    double CurrentTime = glfwGetTime();
    NbFrames++;

    // If 1 second (1.0) has passed since the last update
    if (CurrentTime - LastTime >= 1.0) {
        // Create the new title string
        std::string Title = "Robotic Arm Simulator - [" + std::to_string(NbFrames) + " FPS]";
        
        // Set the window title
        glfwSetWindowTitle(MWindow, Title.c_str());

        // Reset for the next second
        NbFrames = 0;
        LastTime = CurrentTime; // Or LastTime += 1.0;
    }

    //Show the new frame
    glfwSwapBuffers(MWindow);
    glfwSwapInterval(1);

    //Check for inputs from mouse and keyboard
    glfwPollEvents();
}

bool Renderer::IsOpen(){
    return !glfwWindowShouldClose(MWindow);
}

void Renderer::Close(){
    glfwTerminate();
}

// Function to print Shader errors
void Renderer::CheckCompileErrors(unsigned int Shader, std::string type) {
    int Success;
    char infoLog[1024];
    
    if (type != "PROGRAM") {
        // Check for Shader Compilation Errors
        glGetShaderiv(Shader, GL_COMPILE_STATUS, &Success);
        if (!Success) {
            glGetShaderInfoLog(Shader, 1024, NULL, infoLog);
            std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" 
                      << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    } else {
        // Check for program linking errors
        glGetProgramiv(Shader, GL_LINK_STATUS, &Success);
        if (!Success) {
            glGetProgramInfoLog(Shader, 1024, NULL, infoLog);
            std::cerr << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" 
                      << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
}

void Renderer::CompileShaders(){
    //Compile vertex shader
    unsigned int VertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(VertexShader, 1, &VertexShaderSource, NULL);
    glCompileShader(VertexShader);
    CheckCompileErrors(VertexShader, "VERTEX");

    unsigned int FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FragmentShader, 1, &FragmentShaderSource, NULL);
    glCompileShader(FragmentShader);
    CheckCompileErrors(FragmentShader, "FRAGMENT");

    // 3. Link them into a Program
    ShaderProgram = glCreateProgram();
    glAttachShader(ShaderProgram, VertexShader);
    glAttachShader(ShaderProgram, FragmentShader);
    glLinkProgram(ShaderProgram);
    CheckCompileErrors(ShaderProgram, "PROGRAM");

    // 4. Cleanup (Delete the intermediates)
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);
}

void Renderer::SetupMesh(){
    float Vertices[] = {
        // First triangle
        -0.2f, -0.4f, 0.0f,  // Bottom-Left
         0.2f, -0.4f, 0.0f,  // Bottom-Right
         0.2f,  0.4f, 0.0f,  // Top-Right
        
        // Second triangle
         0.2f,  0.4f, 0.0f,  // Top-Right
        -0.2f,  0.4f, 0.0f,  // Top-Left
        -0.2f, -0.4f, 0.0f   // Bottom-Left
    };

    // Generate Buffers
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // Bind VAO for our mesh settings
    glBindVertexArray(VAO);

    // Bind VBO (The actual data)
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertices), Vertices, GL_STATIC_DRAW);

    // Define attributes for OpenGL (X, Y, Z)
    // "Index 0 has 3 floats, stride is 3*float, offset is 0"
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
}
} // namespace Graphics
} // namespace Mech524