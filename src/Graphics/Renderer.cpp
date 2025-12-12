/******************************************************************************
* File: Renderer.cpp
* Purpose: Implementation of the OpenGL Rendering Engine.
* Description: Contains logic for shader compilation, model loading (STL),
* scene setup (Camera/Projection), and drawing primitives.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "Renderer.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

/******************************* IMPLEMENTATION ******************************/
namespace Mech524   {
    namespace Graphics  {

        Renderer::Renderer() : MWindow(nullptr), LastTime(0.0), NbFrames(0), ShowAxes(true){
            Parts.resize(6);
            for(auto& p : Parts)p.IsActive = false;
        }

        Renderer::~Renderer(){ 
            Close(); 
        }

        // Vertex Shader, to projects 3D points to 2D screen coordinates via PVM matrix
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
            "uniform vec4 u_Color;\n"
            "void main()\n"
            "{\n"
            "   FragColor = u_Color;\n" 
            "}\n\0";

        /*===========================================================================
        * Method: Init.
        * Description: Bootstraps the OpenGL context using GLFW and GLAD.
        * Returns: Boolean success status. 
        */
        bool Renderer::Init(){
            // Initialize GLFW
            if (!glfwInit()){
                std::cerr << "Failed to initialize GLFW" <<std::endl;
                return false;
            }

            // Configure for OpenGL 3.3 Core Profile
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

            // Load OpenGL Drivers with GLAD
            if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
                std::cerr << "Failed to initialize GLAD" << std::endl;
                return false;
            }

            // Setup Viewport
            glViewport(0, 0, WindowWidth, WindowHeight);
            CompileShaders();
            SetupDebugAxes();

            glfwSwapInterval(1);
            std::cout << "Graphics Initialized. OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
            return true;
        }

        /*===========================================================================
        * Method: SetupLink.
        * Description: Reads an STL file and buffers the vertex data to the GPU.
        * Arguments: ID, Filename, Length.
        */
        void Renderer::SetupLink(int ID, std::string FileName, float Length){
            if (ID < 0 || ID >= 6) {
                std::cerr << "ERROR: Invalid link ID: " << ID << std::endl;
                return;
            }

            // Load Vertices
            std::vector<float> Vertices = LoadSTL(FileName);

            // Setup OpenGL buffers (VAO/VBO)
            unsigned int VAO, VBO;
            glGenVertexArrays(1, &VAO);
            glGenBuffers(1, &VBO);
            glBindVertexArray(VAO);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, Vertices.size() * sizeof(float), Vertices.data(), GL_STATIC_DRAW);

            // Define Vertex Attributes
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, 0); 
            glBindVertexArray(0);

            // Store in the vector
            Parts[ID].VAO = VAO;
            Parts[ID].VertexCount = Vertices.size() / 3;
            Parts[ID].Length = Length;
            Parts[ID].IsActive = true;

            std::cout << "Configured link " << ID << ": " << FileName << " (Length: " << Length << "m)" << std::endl;
        }

        /*===========================================================================
        * Method: LoadSTL.
        * Description: Extracts vertex coordinates manually from ASCII STL files.
        * Returns: Flat vector of floats. 
        */
        std::vector<float> Renderer::LoadSTL(const std::string& FileName) {
            std::vector<float> Vertices;

            // Constuct Full Path
            std::string ModelDir = "../assets/models/";
            std::string FullPath = ModelDir + FileName;
            // Open the file using the Full Path
            std::ifstream File(FullPath);

            if(!File.is_open()){
                std::cerr << "ERROR: Failed to open STD file: " << FullPath << std::endl;
                return Vertices;
            }

            std::string Line;
            while (std::getline(File,Line)){
                std::stringstream SS(Line);
                std::string Prefix;
                SS >> Prefix;

                // ASCII STL vertices
                if (Prefix == "vertex") {
                    float x, y, z;
                    SS >> x >> y >> z;
                    Vertices.push_back(x);
                    Vertices.push_back(y);
                    Vertices.push_back(z);
                }
            }
            std::cout << "Loaded STL: " << FullPath << " (" << Vertices.size() / 3 << " vertices)" << std::endl;
            return Vertices;
        }

        /*===========================================================================
        * Method: Render.
        * Description: Main draw loop to display transformation
        * matrices based on joint angles and draws meshes.
        * Arguments: CurrentPose.
        */ 
        void Renderer::Render(const ArmConfig& CurrentPose){

            //Clear screen and reset to a color
            glClearColor(.09f, 0.09f, 0.09f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            glUseProgram(ShaderProgram);

            // Setup Camera
            glm::mat4 View = glm::lookAt(
                glm::vec3(5.0f, 2.0f, 5.0f), // Camera position 
                glm::vec3(0.0f, 1.0f, 0.0f), // Camera direction
                glm::vec3(0.0f, 1.0f, 0.0f)  // Vector for which way is up
            );
            glm::mat4 Projection = glm::perspective(glm::radians(45.0f), (float)WindowWidth / (float)WindowHeight, 0.1f, 100.0f);

            unsigned int PVMLoc = glGetUniformLocation(ShaderProgram, "u_PVM");
            unsigned int ColorLoc = glGetUniformLocation(ShaderProgram, "u_Color");
        
            // Drawing the BASE that is STATIC (ID 0)
            glm::mat4 ModelBase = glm::mat4(1.0f); // Identity Matrix

            if (Parts[0].IsActive) {
                glUniform4f(ColorLoc, 0.7f, 0.7f, 0.7f, 1.0f);
                glm::mat4 PVM = Projection * View * ModelBase;
                glUniformMatrix4fv(PVMLoc, 1, GL_FALSE, glm::value_ptr(PVM));
                glBindVertexArray(Parts[0].VAO);
                glDrawArrays(GL_TRIANGLES, 0, Parts[0].VertexCount);
            }

            // Draw Axes 
            if (ShowAxes) {
                // Draw the axes at the origin of this part to see where it is pivoting
                glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 0, 2);      // X Axis
                glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 2, 2);      // Y Axis
                glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 4, 2);      // Z Axis
            }

            // Drawing the Link 1 that is STATIC (ID 1) 
            glm::mat4 ModelLink1 = ModelBase;

            // We translate along Y assuming the mesh is vertical
            ModelLink1 = glm::translate(ModelLink1, glm::vec3(0.0f, Parts[0].Length, 0.0f));
            // Joint 0 Rotation (Y-Axis)
            ModelLink1 = glm::rotate(ModelLink1, (float)CurrentPose.JointAngles[0], glm::vec3(0.0f, 1.0f, 0.0f));
            // Joint 0 Rotation (Z-Axis)
            ModelLink1 = glm::rotate(ModelLink1, (float)CurrentPose.JointAngles[1], glm::vec3(0.0f, 0.0f, 1.0f));

            if (Parts[1].IsActive) {
                glm::mat4 PVM = Projection * View * ModelLink1;
                glUniformMatrix4fv(PVMLoc, 1, GL_FALSE, glm::value_ptr(PVM));
                glBindVertexArray(Parts[1].VAO);
                glDrawArrays(GL_TRIANGLES, 0, Parts[1].VertexCount);

                // Draw Axes 
                if (ShowAxes) {
                    // Draw Axes at Link 1 Pivot
                    glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 0, 2);
                    glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 2, 2);
                    glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 4, 2);
                } 
            }
            
            // Drawing the Link 2 that is STATIC (ID 2) 
            glm::mat4 ModelLink2 = ModelLink1;
            // We translate along Y assuming the mesh is vertical
            ModelLink2 = glm::translate(ModelLink2, glm::vec3(0.0f, Parts[1].Length, 0.0f));
            // Joint 1 Rotation (Z-Axis)
            ModelLink2 = glm::rotate(ModelLink2, (float)CurrentPose.JointAngles[2], glm::vec3(0.0f, 0.0f, 1.0f));

            if (Parts[2].IsActive) {
                glm::mat4 PVM = Projection * View * ModelLink2;
                glUniformMatrix4fv(PVMLoc, 1, GL_FALSE, glm::value_ptr(PVM));
                glBindVertexArray(Parts[2].VAO);
                glDrawArrays(GL_TRIANGLES, 0, Parts[2].VertexCount);

                // Draw Axes 
                if (ShowAxes) {
                    // Draw Axes at Link 2 Pivot
                    glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 0, 2);
                    glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 2, 2);
                    glBindVertexArray(DebugVAO); glDrawArrays(GL_LINES, 4, 2); 
                }
            }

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

            // Show the new frame
            glfwSwapBuffers(MWindow);
            // glfwSwapInterval(1);     // (1) = enables VSync, (0) = disables VSync

            // Check for inputs from mouse and keyboard
            glfwPollEvents();
        }

        /*===========================================================================
        * Method: IsOpen
        * Description: Checks if the window should keep running.
        */
        bool Renderer::IsOpen(){
            // If MWindow is null, we are already closed!
            if (MWindow == nullptr) {
                return false;
            }
            return !glfwWindowShouldClose(MWindow);
        }

        /*===========================================================================
        * Method:       Close
        * Description:  Terminates GLFW and cleans up.
        */
        void Renderer::Close(){
            // Only terminate if we haven't already
            if (MWindow != nullptr) {
                glfwDestroyWindow(MWindow); // Clean up the window specifically
                MWindow = nullptr;          // Flag that we are closed
            }
        }

        // Helper function to print Shader errors
        void Renderer::CheckCompileErrors(unsigned int Shader, std::string type) {
            int Success;
            char infoLog[1024];
            
            if (type != "PROGRAM") {
                glGetShaderiv(Shader, GL_COMPILE_STATUS, &Success);
                if (!Success) {
                    glGetShaderInfoLog(Shader, 1024, NULL, infoLog);
                    std::cerr << "ERROR::SHADER::" << type << "\n" << infoLog << "\n" << std::endl;
                }
            } else {
                glGetProgramiv(Shader, GL_LINK_STATUS, &Success);
                if (!Success) {
                    glGetProgramInfoLog(Shader, 1024, NULL, infoLog);
                    std::cerr << "ERROR::PROGRAM::" << type << "\n" << infoLog << "\n" << std::endl;
                }
            }
        }

        /*===========================================================================
        * Method: Draws RGB debug axes at the origin of a specific model matrix.
        * Arguments: Model Matrix, View Matrix, Projection Matrix.
        * Returns: None. 
        */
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

            ShaderProgram = glCreateProgram();
            glAttachShader(ShaderProgram, VertexShader);
            glAttachShader(ShaderProgram, FragmentShader);
            glLinkProgram(ShaderProgram);
            CheckCompileErrors(ShaderProgram, "PROGRAM");

            // Cleanup
            glDeleteShader(VertexShader);
            glDeleteShader(FragmentShader);
        }
        
        /*===========================================================================
        * Method: SetupDebugAxes
        * Description: Creates a simple VBO with 3 lines (X, Y, Z) extending 1 unit
        * from the origin. Used for visual debugging of joint pivots.
        */
        void Renderer::SetupDebugAxes() {
            float DebugVertices[] = {
                // X Axis
                -5.0f, 0.0f, 0.0f,  5.0f, 0.0f, 0.0f,
                // Y Axis
                0.0f, -5.0f, 0.0f,  0.0f, 5.0f, 0.0f,
                // Z Axis
                0.0f, 0.0f, -5.0f,  0.0f, 0.0f, 5.0f
            };

            glGenVertexArrays(1, &DebugVAO);
            glGenBuffers(1, &DebugVBO);
            glBindVertexArray(DebugVAO);
            glBindBuffer(GL_ARRAY_BUFFER, DebugVBO);
            glBufferData(GL_ARRAY_BUFFER, sizeof(DebugVertices), DebugVertices, GL_STATIC_DRAW);
            
            // Position Attribute (Location 0)
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, 0); 
            glBindVertexArray(0);
        }

        /*===========================================================================
        * Method: DrawDebugAxes
        * Description: Renders the XYZ axes. Must be called inside the main Render 
        * loop. Handles PVM calculation and coloring for each axis.
        */  
        void Renderer::DrawDebugAxes(const glm::mat4& ModelMatrix, const glm::mat4& View, const glm::mat4& Projection) {

            unsigned int PVMLoc = glGetUniformLocation(ShaderProgram, "u_PVM");
            unsigned int ColorLoc = glGetUniformLocation(ShaderProgram, "u_OverrideColor");
            // Calculate PVM (Projection * View * Model)
            glm::mat4 PVM = Projection * View * ModelMatrix;

            // Send the PVM matrix to the shader
            glUniformMatrix4fv(PVMLoc, 1, GL_FALSE, glm::value_ptr(PVM));

            glBindVertexArray(DebugVAO);

            // 1. Draw X Axis (Red) - Vertices 0-1
            glUniform4f(ColorLoc, 1.0f, 0.0f, 0.0f, 1.0f); 
            glDrawArrays(GL_LINES, 0, 2);

            // 2. Draw Y Axis (Green) - Vertices 2-3
            glUniform4f(ColorLoc, 0.0f, 1.0f, 0.0f, 1.0f);
            glDrawArrays(GL_LINES, 2, 2);

            // 3. Draw Z Axis (Blue) - Vertices 4-5
            glUniform4f(ColorLoc, 0.0f, 0.0f, 1.0f, 1.0f);
            glDrawArrays(GL_LINES, 4, 2);

            // Clean up
            glBindVertexArray(0);
        }   
        /*===========================================================================
        * Method:       SetShowAxes
        * Description:  Toggles the visibility of the debug coordinate frames.
        */
        void Renderer::SetShowAxes(bool show) {
            ShowAxes = show;
        }

    } // namespace Graphics
} // namespace Mech524