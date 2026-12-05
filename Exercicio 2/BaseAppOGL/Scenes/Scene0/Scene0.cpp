#include "Scene0.h"
#include "Desenho.h"
#include "Pilhas.h"

namespace {
static Pilhas pilhas;static float acumulado=0;
void iniciarCena(){pilhas.limpar();acumulado=0;}
void atualizarCena(float dt){acumulado+=dt;while(acumulado>=1.0f){acumulado-=1.0f;pilhas.passo();}}
void desenharCena(){luz();
    cor(.36f,.36f,.36f);cubo(0,-.15f,0,6.7f,.3f,1.8f);cubo(-3.25f,5,0,.2f,10.3f,1.8f);cubo(3.25f,5,0,.2f,10.3f,1.8f);
    for(int i=0;i<5;i++){for(int j=0;j<int(pilhas.colunas[i].size());j++){
        auto c=pilhas.colunas[i][j];float y=j+.5f;
        // O ultimo cubo desce ate o topo da pilha antes do proximo segundo.
        if(i==pilhas.ultima&&j==int(pilhas.colunas[i].size())-1){float t=std::min(1.f,acumulado/.75f);y+=(10.5f-y)*(1-t)*(1-t);}
        cor(c.r,c.g,c.b);cubo((i-2)*1.2f,y,0,1,1,1);
    }}glDisable(GL_LIGHTING);
}
void teclaCena(int k){if(k=='R'){pilhas.limpar();acumulado=0;}}
}

Scene0::Scene0() : camera(glm::vec3(3.00000f, 7.00000f, 14.00000f), glm::vec3(0,1,0), -102.09476f, -7.55909f)
{
    iniciarCena();
}

void Scene0::DrawScene(float deltaTime)
{
    if (!pausado) atualizarCena(deltaTime);
    glUseProgram(0);
    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glClearColor(0.10f, 0.10f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    float aspecto = viewport[3] > 0 ? float(viewport[2])/viewport[3] : ASPECT_RATIO;
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), aspecto, Z_NEAR, Z_FAR);
    glm::mat4 view = camera.GetViewMatrix();
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projection));
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(view));
    desenharCena();
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
}

void Scene0::ProcessSceneInput(GLFWwindow*, float deltaTime)
{
    InputManager& input = InputManager::GetInstance();
    camera.MovementSpeed = input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT) ? SPEED_MULTIPLIER : SPEED;
    if (input.IsKeyPressed(GLFW_KEY_W)) camera.ProcessKeyboard(FORWARD, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_S)) camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_A)) camera.ProcessKeyboard(LEFT, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_D)) camera.ProcessKeyboard(RIGHT, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_E)) camera.ProcessKeyboard(UP, deltaTime);
    if (input.IsKeyPressed(GLFW_KEY_Q)) camera.ProcessKeyboard(DOWN, deltaTime);
    glm::vec2 mouse = input.GetMouseDelta();
    camera.ProcessMouseMovement(mouse.x, mouse.y);
    camera.ProcessMouseScroll(input.GetScrollOffset());
    if (input.IsKeyJustPressed(GLFW_KEY_SPACE)) pausado = !pausado;
    if (input.IsKeyJustPressed(GLFW_KEY_R)) teclaCena('R');
}
