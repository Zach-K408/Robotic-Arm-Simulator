/******************************************************************************
* File: user_input.cpp
* Purpose: Implement ImGui-based widgets for the main window application.
* Description: Creates widgets for end-effector position, simulation time,
* elbow configuration, and stores values in Model.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "../header/user_input.h"
#include "../imgui/imgui.h"
#include <gtest/gtest.h>

/******************************* CLASS DEFINITIONS ***************************/

/*===========================================================================
* Method: Aligns a window item with the right most position of the previous
* line.
* Arguments: Window item (const char*).
* Returns: None.
*/
void UserInput::Object::AlignRight(const char *Text) {

  // get right most position of object in the previous line.
  float Right = ImGui::GetItemRectMax().x;
  ImGui::Dummy(ImVec2(0,5));

  // Get the position of the cursor in X relative to the origin
  float Current = ImGui::GetCursorPosX();

  // Get the distance away from right most target position
  float Offset = Right - ImGui::GetCursorScreenPos().x;

  // Get the width of the text plus extra padding
  float Width = ImGui::CalcTextSize(Text).x + ImGui::GetStyle().FramePadding.x * 2;
  
  // Set cursor position to the target position minus the width of the text plus padding.
  ImGui::SetCursorPosX(Offset + Current - Width);
}

/*===========================================================================
* Method: Adds input boxes for entering an end-effector position.
* Arguments: None.
* Returns: None.
*/
void UserInput::EndEffector::Add() {
  Parameters &P = model.GetParameters();
  ImGui::Text("Enter Position of End-Effector (X,Y,Z): ");
  ImGui::InputDouble("X", &P.Xe, 0.1, 1.0, "%.2f");
  ImGui::InputDouble("Y", &P.Ye, 0.1, 1.0, "%.2f");
  ImGui::InputDouble("Z", &P.Ze, 0.1, 1.0, "%.2f");
  
  AlignRight("Submit");
  if (ImGui::Button("Submit##EndEffector")) {
    submitted = true;
  }
}  

/*===========================================================================
* Method: Prints entered end-effector position to main window and stores in
* model.
* Arguments: None.
* Returns: None.
*/
void UserInput::EndEffector::Feedback() {
  Parameters &P = model.GetParameters();
  if (submitted) {
    ImGui::Text("End-Effector Position Set to:");
    ImGui::Text("X = %.2f", P.Xe);
    ImGui::Text("Y = %.2f", P.Ye);
    ImGui::Text("Z = %.2f", P.Ze);
  }
}

/*===========================================================================
* Method: Adds a slider for entering simulation time.
* Arguments: None.
* Returns: None.
*/
void UserInput::Simulation::Add() {
  Parameters &P = model.GetParameters();
  ImGui::Text("Set Simulation Time (s):");
  ImGui::SliderFloat("t", &P.SimTime, 0.0, 10.0, "%.2f");

  AlignRight("Submit");
  if (ImGui::Button("Submit##Simulation")) {
    submitted = true;
  }
}

/*===========================================================================
* Method: Prints entered simulation time to main window and stores in
* model.
* Arguments: None.
* Returns: None.
*/
void UserInput::Simulation::Feedback() {
  Parameters &P = model.GetParameters();
  if (submitted) {
    ImGui::Text("Set Simulation Time:");
    ImGui::Text("t = %.2f", P.SimTime);
  }
}

/*===========================================================================
* Method: Adds a button for configuring the solution as elbow up or down. 
* Selected position is store in model.
* Arguments: None.
* Returns: None.
*/
void UserInput::Configuration::Add() {
  Parameters &P = model.GetParameters();
  ImGui::Text("Select Elbow Configuration:");
  ImGui::SameLine();
  ImGui::Dummy(ImVec2(5, 5));
  ImGui::SameLine(); 

  if (ElbowUp)
  {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.8f, 0.2f, 1.0f));
      ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.9f, 0.3f, 1.0f));
      P.Position = ElbowConfiguration::Up;
  }
  else
  {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.4f, 0.9f, 1.0f));
      ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.5f, 1.0f, 1.0f));
      P.Position = ElbowConfiguration::Down;
  }

  if (ImGui::Button(ElbowUp ? "Elbow Up" : "Elbow Down"))
      ElbowUp = !ElbowUp;

  ImGui::PopStyleColor(2);
}

/*===========================================================================
* Method: Formats objects within a table and calls class methods add widgets
* to the main window.
* Arguments: Window item (const char*).
* Returns: None.
*/
void UserInput::Window::Run() {
  if (ImGui::BeginTable("MainTable", 1,
      ImGuiTableFlags_SizingStretchProp |
      ImGuiTableFlags_NoBordersInBody))
  {
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      E.Add();

      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      E.Feedback();

      ImGui::Dummy(ImVec2(0,10));
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      S.Add();

      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      S.Feedback();
      
      ImGui::Dummy(ImVec2(0,10));
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      C.Add();

      ImGui::EndTable();
  }
}
