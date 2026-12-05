#include "Scene0.h"
#include "Desenho.h"
#include "GlauxCompat.h"
#include <random>

namespace {
static float tempo=0;
struct Floco{float x,y,z,tamanho;};static std::vector<Floco> flocos;
void esfera(float x,float y,float z,float r){glPushMatrix();glTranslatef(x,y,z);auxSolidSphere(r);glPopMatrix();}
void cilindro(float x,float y,float z,float r,float h){glPushMatrix();glTranslatef(x,y,z);glRotatef(-90,1,0,0);auxSolidCylinder(r,h);glPopMatrix();}
void cone(float x,float y,float z,float r,float h){glPushMatrix();glTranslatef(x,y,z);glRotatef(-90,1,0,0);auxSolidCone(r,h);glPopMatrix();}
// Cada arvore recebe posicao (x,y,z) e escala (sx,sy,sz).
void arvore(float x,float y,float z,float sx,float sy,float sz){
    glPushMatrix();glTranslatef(x,y,z);glScalef(sx,sy,sz);
    cor(.65f,.27f,.07f);cilindro(0,0,0,.20f,2.0f);
    cor(.02f,.52f,.06f);cone(0,.85f,0,1.25f,2.3f);
    cor(.04f,.70f,.08f);cone(0,1.65f,0,1.02f,2.35f);
    cor(.08f,.80f,.10f);cone(0,2.5f,0,.75f,1.85f);
    glPopMatrix();
}
void bonecoNeve(float x,float y,float z){
    glPushMatrix();glTranslatef(x,y,z);glRotatef(22.5f*std::sin(tempo*2.0f),0,0,1); // amplitude total: 45 graus
    cor(.96f,.98f,1);esfera(0,.67f,0,.67f);esfera(0,1.60f,0,.48f);esfera(0,2.27f,0,.35f);
    cor(.04f,.04f,.04f);esfera(-.115f,2.35f,.31f,.065f);esfera(.115f,2.35f,.31f,.065f);
    cor(1,.45f,.02f);glPushMatrix();glTranslatef(0,2.23f,.30f);auxSolidCone(.09,.26);glPopMatrix();
    cor(.85f,.02f,.04f);esfera(0,1.75f,.45f,.073f);esfera(0,1.48f,.47f,.073f);esfera(0,.87f,.65f,.073f);
    cor(.08f,.08f,.76f);cilindro(0,2.55f,0,.43f,.08f);cilindro(0,2.63f,0,.26f,.34f);
    glPopMatrix();
}
void iniciarCena(){tempo=0;flocos.clear();std::mt19937 rng(7);std::uniform_real_distribution<float> xy(-9,9),y(0,8),s(.015f,.045f);for(int i=0;i<100;i++)flocos.push_back({xy(rng),y(rng),xy(rng),s(rng)});}
void atualizarCena(float dt){tempo+=dt;for(auto& f:flocos){f.y-=.8f*dt;if(f.y<0)f.y+=8;}}
void desenharCena(){luz();
    cor(.95f,.96f,1);glPushMatrix();glTranslatef(0,-.10f,0);glScalef(19,.2f,19);auxSolidCube(1);glPopMatrix();
    arvore(-3,0,1.2f,1.15f,1.25f,1.15f);arvore(-4,0,-3,1,1.1f,1);arvore(-.8f,0,-4,1.2f,1.3f,1.2f);arvore(3.7f,0,-3.7f,1.15f,1.45f,1.15f);arvore(5.6f,0,1.0f,.85f,1,.85f);
    bonecoNeve(1.1f,0,1.6f);glDisable(GL_LIGHTING);cor(1,1,1);for(auto f:flocos)esfera(f.x,f.y,f.z,f.tamanho);
}
void teclaCena(int k){if(k=='R')tempo=0;}
}

Scene0::Scene0() : camera(glm::vec3(1.40000f, 5.50000f, 12.00000f), glm::vec3(0,1,0), -96.65443f, -17.02753f)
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
    glClearColor(0.035f, 0.05f, 0.09f, 1.0f);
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
