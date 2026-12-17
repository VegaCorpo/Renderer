#pragma once

#include <memory>
#include <queue>
#include "GLFW/glfw3.h"
#include "GLRenderer.hpp"
#include "interfaces/IRenderEngine.hpp"
#include "Scene.hpp"

namespace render {
    class RenderEngine : public common::IRenderEngine {
        public:
            RenderEngine();
            ~RenderEngine() = default;

            bool init(common::SpecificDataRender data) override;

            [[nodiscard]] bool isRunning() const override { return this->_running; }

            unsigned int loadTextureFromPixels(unsigned char* pixels, int width, int height) override { return 0; }

            void* getWindowHandle() override { return glfwGetCurrentContext(); }

            void setVertexBuffer(common::RenderDataBuffer& buffer) override;

            void handleActions(std::queue<common::InputAction>& actions) override;

            void syncIn(const common::WorldState& world) override;
            void handleCommand(const common::RenderCommand& command) override;
            [[nodiscard]] const common::PublishedDataRender& publishDataRender() const override
            {
                return this->_published;
            }
            void updateBodies(const common::SpecificDataRender& data) override;
            void update() override;

            void render(std::function<void()> uiRender) override;

        private:
            void _apply(const common::FollowBody& command);
            void _refreshPublished();

            bool _running;
            bool _drawUI;

            std::shared_ptr<GLRenderer> _renderer;

            std::unique_ptr<Scene> _scene;

            common::PublishedDataRender _published;
    };
} // namespace render
