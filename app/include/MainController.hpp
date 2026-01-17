//
// Created by teodora on 1/17/26.
//
#include <string_view>
#include <engine/core/Controller.hpp>

#ifndef MATF_RG_PROJECT_MAINCONTROLLER_HPP
#define MATF_RG_PROJECT_MAINCONTROLLER_HPP

namespace engine::test::app {
class MainController final : public engine::core::Controller {
public:
    std::string_view name() const override { return "test::app::MainController"; }

private:
    void initialize() override;

    bool loop() override;
};
}// app

#endif //MATF_RG_PROJECT_MAINCONTROLLER_HPP