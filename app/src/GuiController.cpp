//
// Created by teodora on 1/18/26.
//

#include "../include/GuiController.hpp"

#include <imgui.h>
#include <engine/graphics/GraphicsController.hpp>
#include <engine/platform/PlatformController.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <MainController.hpp>

namespace app {
void GUIController::initialize() { set_enable(false); }

void GUIController::poll_events() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    if (platform->key(engine::platform::KeyId::KEY_F2).state() == engine::platform::Key::State::JustPressed) { set_enable(!is_enabled()); }
}

void GUIController::draw() {
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    auto main_controller = engine::core::Controller::get<MainController>();
    auto camera = graphics->camera();
    graphics->begin_gui();

    ImGui::Begin("Camera info");
    ImGui::Text("Camera position: (%f, %f, %f)", camera->Position.x, camera->Position.y, camera->Position.z);
    ImGui::End();

    if (main_controller) {
        ImGui::SetNextWindowSize(ImVec2(300.0f, 200.0f), ImGuiCond_FirstUseEver);
        ImGui::Begin("Spotlight colors");

        for (int i = 0; i < 3; i++) {
            std::string label = "Spotlight " + std::to_string(i + 1);
            ImGui::ColorEdit3(label.c_str(), glm::value_ptr(main_controller->spotLightColor[i]));
        }

        ImGui::End();
    }

    graphics->end_gui();
}
}// app