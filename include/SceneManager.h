#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include "Game.h"
#include "Renderer.h"
#include "GameContext.h"
#include <memory>
#include <vector>

class Game;

class SceneManager
{
    private:
        std::vector<std::unique_ptr<Game>> sceneStack;

        enum class ActionType { None, Change, Push, Pop };
        ActionType pendingAction = ActionType::None;
        std::unique_ptr<Game> pendingScene = nullptr;

    public:
        void changeScene(std::unique_ptr<Game> newScene);
        void pushScene(std::unique_ptr<Game> newScene);
        void popScene();

        void processPendingChanges(GameContext& context, Renderer& renderer);

        void update(float deltaTime, GameContext& context);
        void render(Renderer& renderer);

        bool empty() const { return sceneStack.empty(); }

        SceneManager();
        virtual ~SceneManager();

    protected:


};

#endif // SCENEMANAGER_H
