//
// Created by teodora on 1/17/26.
//
#include <string_view>
#include <engine/core/Controller.hpp>
#include <engine/platform/PlatformEventObserver.hpp>
#include <glm/glm.hpp>
#include <vector>
#include <random>

#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP

namespace app {

class MainPlatformEventObserver final : public engine::platform::PlatformEventObserver {
public:
    void on_key(engine::platform::Key key) override;

    void on_mouse_move(engine::platform::MousePosition position) override;

};

class MainController final : public engine::core::Controller {
    void initialize() override;

public:
    std::string_view name() const override { return "app::MainController"; }

    glm::vec3 spotLightColor[3]{
            {0.8f, 0.8f, 0.40f},
            {0.8f, 0.8f, 0.40f},
            {0.8f, 0.8f, 0.40f}
    };

private:
    bool loop() override;

    void draw_spongebob();

    void draw_spongebobHouse();

    void draw_patrickHouse();

    void draw_sqidwardHouse();

    void draw_patrick();

    void draw_gary();

    void draw_jellyfish();

    void draw_bb();

    void draw_skybox();

    void update() override;

    void update_camera();

    void begin_draw() override;

    void draw() override;

    void end_draw() override;

    void draw_sqidward();

    bool isSequenceActive = false;
    float sequenceTimer = 0.0f;
    bool areSpotlightsOn = true;

    std::vector<glm::vec3> extraJellyfishPositions;

    glm::vec3 getRandomPosition();
};
}// app

#endif //MATF_RG_PROJECT_MAINCONTROLLER_HPP