#pragma once
enum SCENE {
    SCENE_NONE,
    SCENE_TITLE,
    SCENE_GAME,
    SCENE_RESULT,
};

static SCENE currentScene = SCENE_TITLE;

SCENE GetScene() {
    return currentScene;
}
void SetScene(SCENE s) {
    currentScene = s;
}
