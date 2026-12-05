#include "Scene0.h"
#include "Desenho.h"

namespace {
static GLuint atlas,caixa,grama;
void iniciarCena(CTextures& texturas){
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    texturas.LoadTextureMipMap(0, "Scenes/Textures/CasaAtlas.jpg");
    texturas.LoadTextureMipMap(1, "Scenes/Textures/CRATE.BMP");
    texturas.LoadTextureMipMap(2, "Scenes/Textures/grama.bmp");
    atlas = texturas.GetGLTextureID(0);
    caixa = texturas.GetGLTextureID(1);
    grama = texturas.GetGLTextureID(2);
}
// O atlas de 512x512 possui madeira, porta, janela e telhado.
// Converte coordenadas de imagem (origem superior esquerda) para UV do OpenGL.
void face(const Vec3 (&p)[4],float x0,float y0,float x1,float y1){quad(p,{{x0,1-y1},{x1,1-y1},{x1,1-y0},{x0,1-y0}});}
void casa(){
    usarTextura(atlas);
    // Paredes: a metade inferior esquerda e madeira sem porta nem janela.
    face({{-5,0,2.8f},{5,0,2.8f},{5,3.6f,2.8f},{-5,3.6f,2.8f}},.005f,.51f,.49f,.995f);
    face({{5,0,-2.8f},{-5,0,-2.8f},{-5,3.6f,-2.8f},{5,3.6f,-2.8f}},.005f,.51f,.49f,.995f);
    face({{-5,0,-2.8f},{-5,0,2.8f},{-5,3.6f,2.8f},{-5,3.6f,-2.8f}},.005f,.51f,.49f,.995f);
    face({{5,0,2.8f},{5,0,-2.8f},{5,3.6f,-2.8f},{5,3.6f,2.8f}},.005f,.51f,.49f,.995f);
    // Porta e janelas retiradas das regioes correspondentes do atlas.
    face({{.65f,0,2.81f},{1.9f,0,2.81f},{1.9f,2.45f,2.81f},{.65f,2.45f,2.81f}},.20f,.22f,.342f,.497f);
    face({{-3.0f,1.25f,2.81f},{-1.25f,1.25f,2.81f},{-1.25f,2.85f,2.81f},{-3.0f,2.85f,2.81f}},.666f,.631f,.856f,.828f);
    face({{-5.01f,1.3f,.1f},{-5.01f,1.3f,1.6f},{-5.01f,2.85f,1.6f},{-5.01f,2.85f,.1f}},.666f,.631f,.856f,.828f);
    // Telhado de duas aguas com beiral e oitões.
    face({{-5.5f,3.5f,3.2f},{5.5f,3.5f,3.2f},{5.5f,5.35f,0},{-5.5f,5.35f,0}},.505f,.005f,.995f,.49f);
    face({{5.5f,3.5f,-3.2f},{-5.5f,3.5f,-3.2f},{-5.5f,5.35f,0},{5.5f,5.35f,0}},.505f,.005f,.995f,.49f);
    glBegin(GL_TRIANGLES);
    glTexCoord2f(.01f,.01f);glVertex3f(-5,3.6f,-2.8f);glTexCoord2f(.49f,.01f);glVertex3f(-5,3.6f,2.8f);glTexCoord2f(.25f,.49f);glVertex3f(-5,5.35f,0);
    glTexCoord2f(.01f,.01f);glVertex3f(5,3.6f,2.8f);glTexCoord2f(.49f,.01f);glVertex3f(5,3.6f,-2.8f);glTexCoord2f(.25f,.49f);glVertex3f(5,5.35f,0);
    glEnd();glDisable(GL_TEXTURE_2D);
}
void desenharCena(){glDisable(GL_LIGHTING);piso(grama,45,40);glPushMatrix();glTranslatef(-2,0,0);casa();glPopMatrix();
    usarTextura(caixa);cubo(6.2f,.65f,2.0f,1.3f,1.3f,1.3f);cubo(7.1f,1.05f,.8f,2.1f,2.1f,2.1f);cubo(8.4f,1.8f,-.7f,3.6f,3.6f,3.6f);glDisable(GL_TEXTURE_2D);
}
void atualizarCena(float){}void teclaCena(int){}
}

Scene0::Scene0() : camera(glm::vec3(-5.36831f, 4.40000f, 15.76213f), glm::vec3(0,1,0), -68.00000f, -6.70984f)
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
