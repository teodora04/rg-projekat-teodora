//
// Created by teodora on 1/17/26.
//
#include <string_view>
#include <engine/core/Controller.hpp>
#include <engine/platform/PlatformEventObserver.hpp>

#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP

namespace app {

class MainPlatformEventObserver final : public engine::platform::PlatformEventObserver {
public:
    void on_key(engine::platform::Key key) override;

    void on_mouse_move(engine::platform::MousePosition position) override;

    void on_scroll(float xoffset, float yoffset);

};

class MainController final : public engine::core::Controller {
    void initialize() override;

public:
    std::string_view name() const override { return "app::MainController"; }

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

    void end_draw() override;;

};
}// app

#endif //MATF_RG_PROJECT_MAINCONTROLLER_HPP