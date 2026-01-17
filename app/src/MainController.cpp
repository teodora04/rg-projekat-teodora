#include <MainController.hpp>
#include <engine/core/Engine.hpp>
#include <engine/graphics/GraphicsController.hpp>
#include <memory>
#include <spdlog/spdlog.h>

namespace engine::test::app {
void MainController::initialize() { spdlog::info("MainController initialized!"); }

bool MainController::loop() {

    const auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    if (platform->key(engine::platform::KeyId::KEY_ESCAPE).state() == engine::platform::Key::State::JustPressed) { return false; }
    return true;
}
}// engine::test::app