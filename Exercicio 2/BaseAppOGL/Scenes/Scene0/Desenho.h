#pragma once
#include <GL/glew.h>
#include <GL/glu.h>
#include <cmath>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <string>
#include <cstdint>
#include <algorithm>

struct Vec3 { float x,y,z; };
struct UV { float u,v; };
inline void cor(float r,float g,float b){glColor3f(r,g,b);}
inline void cubo(float x,float y,float z,float sx,float sy,float sz){
    glPushMatrix();glTranslatef(x,y,z);glScalef(sx,sy,sz);
    const Vec3 v[]={{-.5f,-.5f,-.5f},{.5f,-.5f,-.5f},{.5f,.5f,-.5f},{-.5f,.5f,-.5f},{-.5f,-.5f,.5f},{.5f,-.5f,.5f},{.5f,.5f,.5f},{-.5f,.5f,.5f}};
    const int faces[][4]={{4,5,6,7},{1,0,3,2},{0,4,7,3},{5,1,2,6},{3,7,6,2},{0,1,5,4}};
    const Vec3 n[]={{0,0,1},{0,0,-1},{-1,0,0},{1,0,0},{0,1,0},{0,-1,0}};
    const UV uv[]={{0,0},{1,0},{1,1},{0,1}};
    glBegin(GL_QUADS);
    for(int f=0;f<6;f++){glNormal3f(n[f].x,n[f].y,n[f].z);for(int j=0;j<4;j++){glTexCoord2f(uv[j].u,uv[j].v);Vec3 p=v[faces[f][j]];glVertex3f(p.x,p.y,p.z);}}
    glEnd();glPopMatrix();
}
inline void luz(){
    glEnable(GL_LIGHTING);glEnable(GL_LIGHT0);glEnable(GL_COLOR_MATERIAL);glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);glEnable(GL_NORMALIZE);
    const GLfloat pos[]={-8,15,12,1}, amb[]={.37f,.37f,.37f,1}, dif[]={.78f,.78f,.78f,1};
    glLightfv(GL_LIGHT0,GL_POSITION,pos);glLightfv(GL_LIGHT0,GL_AMBIENT,amb);glLightfv(GL_LIGHT0,GL_DIFFUSE,dif);
}
inline void usarTextura(GLuint t){glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,t);cor(1,1,1);}
inline void quad(const Vec3 (&p)[4],const UV (&uv)[4]){glBegin(GL_QUADS);for(int i=0;i<4;i++){glTexCoord2f(uv[i].u,uv[i].v);glVertex3f(p[i].x,p[i].y,p[i].z);}glEnd();}
inline void piso(GLuint t,float raio,float repeticoes){usarTextura(t);quad({{-raio,0,-raio},{-raio,0,raio},{raio,0,raio},{raio,0,-raio}},{{0,0},{0,repeticoes},{repeticoes,repeticoes},{repeticoes,0}});glDisable(GL_TEXTURE_2D);}

