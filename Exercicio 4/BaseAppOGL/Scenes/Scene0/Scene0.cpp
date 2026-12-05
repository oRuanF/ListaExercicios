#include "Scene0.h"
#include "Desenho.h"
#include "Loader.h"

namespace {
static std::vector<Vertice> casa;static GLuint texCasa,grama;
void iniciarCena(CTextures& texturas){
    casa = carregarCasa("Scenes/Scene0/Casa.txt");
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    texturas.LoadTextureMipMap(0, "Scenes/Textures/CasaTex.jpg");
    texturas.LoadTextureMipMap(1, "Scenes/Textures/grama.bmp");
    texCasa = texturas.GetGLTextureID(0);
    grama = texturas.GetGLTextureID(1);
}
void desenharCasa(){usarTextura(texCasa);glBegin(GL_TRIANGLES);for(const auto& v:casa){glTexCoord2f(v.u,v.v);glVertex3f(v.x,v.y,v.z);}glEnd();glDisable(GL_TEXTURE_2D);}
void desenharCena(){glDisable(GL_LIGHTING);piso(grama,70,38);desenharCasa();}
void atualizarCena(float){}void teclaCena(int){}
}

Scene0::Scene0() : camera(glm::vec3(-14.08415f, 12.50000f, 26.48843f), glm::vec3(0,1,0), -62.00000f, -13.85635f)
{
    iniciarCena(texturas);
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
    glClearColor(0.48f, 0.69f, 0.85f, 1.0f);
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
