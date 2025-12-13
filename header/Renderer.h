/******************************************************************************
* File: Renderer.h
* Purpose: OpenGL Rendering Engine.
* Description: Handles window creation, shader compilation, STL loading, 
* and the main rendering loop for the robot arm.
******************************************************************************/

#pragma once

/*********************************** INCLUDES ********************************/
#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <fstream> 
#include <sstream> 
#include "Utils.h"

/******************************* OBJECT DEFINITIONS **************************/

namespace Mech524   {
    namespace Graphics  {
        
        // Struct representing a single link mesh and its properties
        struct RobotPart{
            unsigned int VAO;   // Vertex Array Object ID
            int VertexCount;    // Number of vertices in the mesh
            float Length;       // Physical length of link
            bool IsActive;      // Render state
        };

        class Renderer{
        public:
            Renderer();
            ~Renderer();

            // This prevents the compiler from making accidental copies of the Renderer
            Renderer(const Renderer&) = delete;
            Renderer& operator=(const Renderer&) = delete;

            /*===========================================================================
            * Method: Initializes GLFW, GLAD, and creates the window.
            * Arguments: None.
            * Returns: True if successful, False otherwise. 
            */
            bool Init();

            /*===========================================================================
            * Method: Renders a single frame based on the current robot pose.
            * Arguments: CurrentPose (ArmConfig).
            * Returns: None. 
            */
            void Render(const ArmConfig& CurrentPose);

            /*===========================================================================
            * Method: Checks if the window close flag has been set.
            * Arguments: None.
            * Returns: True if window is open. 
            */
            bool IsOpen();

            /*===========================================================================
            * Method:       Cleans up OpenGL resources and terminates GLFW.
            * Arguments:    None.
            * Returns:      None. 
            */
            void Close();

            /*===========================================================================
            * Method:       Configures a specific link with an STL file and length.
            * Arguments:    ID (Index), FileName (String), Length (Float).
            * Returns:      None. 
            */
            void SetupLink(int ID, std::string FileName, float Length);
            /*===========================================================================
            * Method:       SetShowAxes
            * Description:  Toggles the visibility of the debug coordinate frames.
            * Arguments:    show (bool) - True to enable, False to disable.
            * Returns:      None. 
            */
            void SetShowAxes(bool show);

        private:
            // Sizing of the simulation window
            GLFWwindow* MWindow;
            const int WindowWidth = 1200;
            const int WindowHeight = 720;
            unsigned int ShaderProgram;         // ID of the compiled shader
            std::vector<RobotPart> Parts;

            // Variables for FPS calculation
            double LastTime;
            int NbFrames;

            // Internal helper functions
            void CompileShaders();
            // Used to print Shader errors
            void CheckCompileErrors(unsigned int Shader, std::string type);
            // Function to load STL files in ASCII
            std::vector<float> LoadSTL(const std::string& FileName);

            // Debugging helpers
            unsigned int DebugVAO, DebugVBO; 
            /*===========================================================================
            * Method: Generates the VBO/VAO for the debug axes (called once in Init).
            * Arguments: None.
            * Returns: None. 
            */
            void SetupDebugAxes();
            
            /*===========================================================================
            * Method: Draws RGB debug axes at the origin of a specific model matrix.
            * Arguments: Model Matrix, View Matrix, Projection Matrix.
            * Returns: None. 
            */
            void DrawDebugAxes(const glm::mat4& ModelMatrix, const glm::mat4& View, const glm::mat4& Projection); 

            // To store the state (on/off) of the debugging axis
            bool ShowAxes;
        };
    } // namespace Graphics
} // namespace Mech524