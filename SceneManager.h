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

// シーン更新・実行をまとめた関数
void SceneManager(Title& theTitle, Game& theGame, Result& theResult)
{
    switch (GetScene())
    {
    case SCENE_TITLE:
        theTitle.RunTitle();          // 毎フレーム Title を動かす

        // Title が終了を通知したら Scene を変更する
        if (theTitle.IsFinished())
        {
            SetScene(SCENE_GAME);     // ← ここでゲームへ切り替え
            theTitle.Resetfinished();
        }
        break;

    case SCENE_GAME:
        theGame.RunGame();            // Title は呼ばれなくなる

        // Game が終了を通知したら Scene を変更する
        if (theGame.IsFinished())
        {
            SetScene(SCENE_RESULT);   // ← ここでリザルトへ切り替え
            theGame.Resetfinished();
        }
        break;

    case SCENE_RESULT:
        theResult.RunResult();        // Result を動かす

        // Result が終了を通知したら Scene を変更する
        if (theResult.IsFinished())
        {
            SetScene(SCENE_TITLE);    // ← ここでタイトルへ切り替え
            theResult.Resetfinished();
        }
        break;
    }
}
