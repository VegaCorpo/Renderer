#include "RenderEngine.hpp"
#include "RenderActions.hpp"
#include "RenderTypes.hpp"
#include <variant>

render::RenderEngine::RenderEngine() :
    _running(false), _drawUI(true), _renderer(std::make_shared<GLRenderer>()), _scene(nullptr)
{}

bool render::RenderEngine::init(common::SpecificDataRender data)
{
    if (!this->_renderer->initialize(RendererConfig())) {
        return false;
    }

    this->_scene = std::make_unique<Scene>();
    this->_scene->init(this->_renderer, data);

    this->_running = true;

    return true;
}

void render::RenderEngine::setVertexBuffer(common::RenderDataBuffer& buffer)
{}

void render::RenderEngine::handleActions(std::queue<common::InputAction>& actions)
{
    std::queue<common::InputAction> remaining;

    while (!actions.empty()) {
        const common::InputAction action = actions.front();
        actions.pop();

        bool consumed = false;

        if (this->_scene && std::ranges::find(render::sceneActions, action.action) != render::sceneActions.end()) {
            this->_scene->handleAction(action);
            consumed = true;
        }

        if (!consumed) {
            remaining.push(action);
        }
    }

    actions = std::move(remaining);
}

void render::RenderEngine::syncIn(const common::WorldState& world)
{
    if (this->_scene) {
        this->_scene->syncIn(world);
    }
}

void render::RenderEngine::updateBodies(const common::SpecificDataRender& data)
{
    if (this->_scene) {
        this->_scene->updateBodies(data);
    }
}

void render::RenderEngine::handleCommand(const common::RenderCommand& command)
{
    if (!this->_scene) {
        return;
    }
    std::visit([this](const auto& value) { this->_apply(value); }, command);
}

void render::RenderEngine::_apply(const common::FollowBody& command)
{
    this->_scene->follow(command.id);
}

void render::RenderEngine::_refreshPublished()
{
    this->_published.followedBody = this->_scene->followedBody();
}

void render::RenderEngine::update()
{
    if (!this->_running || !this->_scene)
        return;

    if (this->_renderer->windowShouldClose()) {
        this->_running = false;
        return;
    }

    this->_scene->update();
    this->_refreshPublished();
}

void render::RenderEngine::render(std::function<void()> uiRender)
{
    if (!this->_running || !this->_renderer || !this->_scene) {
        return;
    }

    this->_renderer->beginFrame();
    this->_renderer->clear(Color::Black());

    this->_scene->render();

    if (this->_drawUI && uiRender) {
        uiRender();
    }

    this->_renderer->endFrame();
}
