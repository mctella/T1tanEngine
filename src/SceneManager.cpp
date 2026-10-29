#include "SceneManager.h"

SceneManager::SceneManager()
{
    //ctor
}

SceneManager::~SceneManager()
{
    //dtor
}

void SceneManager::changeScene(std::unique_ptr<Game> newScene){
    pendingAction = ActionType::Change;
    pendingScene = std::move(newScene);
}

void SceneManager::pushScene(std::unique_ptr<Game> newScene){
    pendingAction = ActionType::Push;
    pendingScene = std::move(newScene);
}

void SceneManager::popScene(){
    pendingAction = ActionType::Pop;
}

void SceneManager::processPendingChanges(GameContext& context, Renderer& renderer){
    if(pendingAction == ActionType::None) return;

    if(pendingAction == ActionType::Change){
        sceneStack.clear();
        sceneStack.push_back(std::move(pendingScene));
        sceneStack.back()->init(context, renderer);
        context.input.clearInput();
    }else if(pendingAction == ActionType::Push){
        sceneStack.push_back(std::move(pendingScene));
        sceneStack.back()->init(context, renderer);
        context.input.clearInput();
    }else if(pendingAction == ActionType::Pop){
        if(!sceneStack.empty()){
            sceneStack.pop_back();
            context.input.clearInput();
        }
    }

    pendingAction = ActionType::None;
    pendingScene = nullptr;
}

void SceneManager::update(float deltaTime, GameContext& context){
    if(!sceneStack.empty()){
        sceneStack.back()->update(deltaTime, context);
    }
}

void SceneManager::render(Renderer& renderer){
    for(auto& scene : sceneStack){
        scene->render(renderer);
    }
}


