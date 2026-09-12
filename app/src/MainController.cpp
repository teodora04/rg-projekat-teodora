#include <GuiController.hpp>
#include <GuiController.hpp>
#include <MainController.hpp>
#include <imgui_impl_opengl3_loader.h>
#include <engine/core/Engine.hpp>
#include <engine/graphics/GraphicsController.hpp>
#include <memory>
#include <spdlog/spdlog.h>

namespace app {

void MainPlatformEventObserver::on_key(engine::platform::Key key) { spdlog::info("Keyboard event: key={}, state={}", key.name(), key.state_str()); }

void MainPlatformEventObserver::on_mouse_move(engine::platform::MousePosition position) {
    GUIController *gui_controller = engine::core::Controller::get<GUIController>();

    if (gui_controller && !gui_controller->is_enabled()) { spdlog::info("MousePosition: {} {}", position.x, position.y); }
}

void MainController::initialize() {
    //spdlog::info("MainController initialized!");
    engine::graphics::OpenGL::enable_depth_testing();

    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    auto camera = graphics->camera();


    camera->Position -= glm::vec3(1.0f, -11.0f, -3.5f);
}

bool MainController::loop() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    if (platform->key(engine::platform::KeyId::KEY_ESCAPE).state() == engine::platform::Key::State::JustPressed) { return false; }
    return true;
}

void MainController::update() {
    update_camera();

    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    float dt = platform->dt();

    //Pokretanje na SPACE
    if (platform->key(engine::platform::KeyId::KEY_SPACE).state() == engine::platform::Key::State::JustPressed && !m_is_sequence_active) {
        m_is_sequence_active = true;
        m_sequence_timer = 0.0f;
    }

    if (m_is_sequence_active) {
        m_sequence_timer += dt;

        if (m_sequence_timer >= 1.0f && m_sequence_timer - dt < 1.0f) { m_are_spotlights_on = !m_are_spotlights_on; }

        if (m_sequence_timer >= 3.0f) {
            m_extra_jellyfish_positions.push_back(get_random_position());
            m_is_sequence_active = false;
        }
    }
}

void MainController::begin_draw() { engine::graphics::OpenGL::clear_buffers(); }

void MainController::draw() {

    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_vec3("viewPos", graphics->camera()->Position);
    shader->set_vec3("lightColor", glm::vec3(1.0f, 0.90f, 0.70f));
    shader->set_vec3("lightDir", glm::vec3(-0.2f, -1.0f, -0.3f));

    glm::vec3 spotPositions[3] = {
            glm::vec3(2.0f, 20.0f, -6.0f),
            glm::vec3(-1.0f, 20.0f, -6.0f),
            glm::vec3(-4.0f, 20.0f, -6.0f)
    };

    for (int i = 0; i < 3; i++) {
        std::string posName = "spotLightPos[" + std::to_string(i) + "]";
        std::string colName = "spotLightColor[" + std::to_string(i) + "]";
        std::string dirName = "spotLightDir[" + std::to_string(i) + "]";

        shader->set_vec3(posName, spotPositions[i]);
        glm::vec3 finalColor = m_are_spotlights_on ? spot_light_color[i] : glm::vec3(0.0f);
        shader->set_vec3(colName, finalColor);
        shader->set_vec3(dirName, glm::vec3(0.0f, -1.0f, 0.0f));
    }

    shader->set_float("spotLightCutOff", glm::cos(glm::radians(1.0f)));
    shader->set_float("spotLightOuterCutOff", glm::cos(glm::radians(8.0f)));

    draw_spongebob();
    draw_spongebob_house();
    draw_patrick_house();
    draw_squidward_house();
    draw_patrick();
    draw_gary();
    draw_jellyfish();
    draw_skybox();
    draw_bb();
    draw_sqidward();
}

void MainController::end_draw() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    platform->swap_buffers();
}

void MainController::draw_spongebob() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *spongebob = resources->model("spongebob");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.5f, 8.7f, -5.0f));
    model = glm::scale(model, glm::vec3(0.3f));
    shader->set_mat4("model", model);
    spongebob->draw(shader);
}

void MainController::draw_spongebob_house() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *spongebobHouse = resources->model("spongebobHouse");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(2.0f, 8.7f, -6.0f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    spongebobHouse->draw(shader);
}

void MainController::draw_patrick_house() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *patrickHouse = resources->model("patrickHouse");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-4.0f, 8.7f, -6.0f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    patrickHouse->draw(shader);
}

void MainController::draw_squidward_house() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *squidwardHouse = resources->model("squidwardHouse");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-1.0f, 8.7f, -6.0f));
    model = glm::scale(model, glm::vec3(0.1f));
    shader->set_mat4("model", model);
    squidwardHouse->draw(shader);
}

void MainController::draw_patrick() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *patrick = resources->model("patrick");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-3.0f, 8.7f, -5.0f));
    model = glm::scale(model, glm::vec3(0.4f));
    shader->set_mat4("model", model);
    patrick->draw(shader);
}

void MainController::draw_gary() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *gary = resources->model("gary");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(1.0f, 8.7f, -5.0f));
    model = glm::scale(model, glm::vec3(0.2f));
    shader->set_mat4("model", model);
    gary->draw(shader);
}

void MainController::draw_sqidward() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *squidward = resources->model("squidward");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-1.5f, 8.7f, -5.0f));
    model = glm::scale(model, glm::vec3(0.2f));
    shader->set_mat4("model", model);
    squidward->draw(shader);
}

void MainController::draw_jellyfish() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *jellyfish = resources->model("jellyfish");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-2.0f, 8.8f, -3.0f));
    model = glm::scale(model, glm::vec3(0.05f));
    shader->set_mat4("model", model);
    jellyfish->draw(shader);

    for (const auto &pos: m_extra_jellyfish_positions) {
        glm::mat4 extraModel = glm::mat4(1.0f);
        extraModel = glm::translate(extraModel, pos);
        extraModel = glm::scale(extraModel, glm::vec3(0.05f));
        shader->set_mat4("model", extraModel);
        jellyfish->draw(shader);
    }
}

void MainController::draw_bb() {
    auto resources = engine::core::Controller::get<engine::resources::ResourcesController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    engine::resources::Model *bb = resources->model("bb");
    engine::resources::Shader *shader = resources->shader("basic");

    shader->use();
    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 5.0f, -3.0f));
    model = glm::scale(model, glm::vec3(1.5f));
    shader->set_mat4("model", model);
    bb->draw(shader);
}

void MainController::draw_skybox() {
    auto shader = engine::core::Controller::get<engine::resources::ResourcesController>()->shader("skybox");
    auto skybox_bb = engine::core::Controller::get<engine::resources::ResourcesController>()->skybox("skybox");
    engine::core::Controller::get<engine::graphics::GraphicsController>()->draw_skybox(shader, skybox_bb);
}

void MainController::update_camera() {
    GUIController *gui_controller = engine::core::Controller::get<GUIController>();
    if (gui_controller && gui_controller->is_enabled()) { return; }

    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    auto graphics = engine::core::Controller::get<engine::graphics::GraphicsController>();
    auto camera = graphics->camera();

    float dt = platform->dt();

    if (platform->key(engine::platform::KeyId::KEY_W).state() ==
        engine::platform::Key::State::Pressed)
        camera->move_camera(engine::graphics::Camera::Movement::FORWARD, dt);

    if (platform->key(engine::platform::KeyId::KEY_S).state() ==
        engine::platform::Key::State::Pressed)
        camera->move_camera(engine::graphics::Camera::Movement::BACKWARD, dt);

    if (platform->key(engine::platform::KeyId::KEY_A).state() ==
        engine::platform::Key::State::Pressed)
        camera->move_camera(engine::graphics::Camera::Movement::LEFT, dt);

    if (platform->key(engine::platform::KeyId::KEY_D).state() ==
        engine::platform::Key::State::Pressed)
        camera->move_camera(engine::graphics::Camera::Movement::RIGHT, dt);

    auto mouse = platform->mouse();

    // Rotacija – levi klik + pomeranje
    if (platform->key(engine::platform::KeyId::MOUSE_BUTTON_LEFT).state() ==
        engine::platform::Key::State::Pressed) { camera->rotate_camera(mouse.dx, mouse.dy); }
}

glm::vec3 MainController::get_random_position() {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_real_distribution<float> disX(-4.0f, 2.0f);
    std::uniform_real_distribution<float> disY(8.8f, 12.0f);
    std::uniform_real_distribution<float> disZ(-7.0f, -3.0f);

    return glm::vec3(disX(gen), disY(gen), disZ(gen));
}
}// engine::test::app