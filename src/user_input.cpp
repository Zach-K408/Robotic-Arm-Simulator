#include <iostream>
#include "user_input.h"
#include "../imgui/imgui.h"

void UserInput::RenderInputForm() {
  ImGui::Begin("Input Form");

  ImGui::Text("Enter Position of End-Effector (X,Y): ");
  ImGui::InputDouble("X", &a, 0.1, 1.0, "%.2f");
  ImGui::InputDouble("Y", &b, 0.1, 1.0, "%.2f");

  if (ImGui::Button("Submit")) {
    submitted = true;
  }

  if (submitted) {
    ImGui::Text("Set End-Effector Position:");
    ImGui::Text("A = %.2f", a);
    ImGui::Text("B = %.2f", b);
  }

  ImGui::End();
}    
