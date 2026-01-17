//
// Created by teodora on 1/17/26.
//

#include "../include/MyApp.hpp"

#include <spdlog/spdlog.h>
#include <MainController.hpp>
#include <MyApp.hpp>

namespace app {
void MyApp::app_setup() {
    spdlog::info("App setup completed!");
    auto main_controller = register_controller<engine::test::app::MainController>();
    main_controller->after(engine::core::Controller::get<engine::core::EngineControllersEnd>());
}

}// app

//int main(int argc, char **argv) { return std::make_unique<app::MyApp>()->run(argc, argv); }