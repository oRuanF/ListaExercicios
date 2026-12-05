#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CTextures.h"

class Scene0 : public CSceneBase
{
public:
    Scene0();
    ~Scene0() override = default;
    void DrawScene(float deltaTime) override;
    void ProcessSceneInput(GLFWwindow* window, float deltaTime) override;
private:
    CCamera camera;
    bool pausado = false;
    CTextures texturas;
};
