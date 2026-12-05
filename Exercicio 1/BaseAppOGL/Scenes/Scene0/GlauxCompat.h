#pragma once
#include "Desenho.h"
// Defina USAR_GLAUX_ORIGINAL para utilizar a biblioteca legada do professor.
#ifdef USAR_GLAUX_ORIGINAL
#include <GL/glaux.h>
#pragma comment(lib,"glaux.lib")
#else
// Subconjunto local da API GLAUX, implementado com OpenGL/GLU.
// Mantem a assinatura das primitivas utilizadas na cena.
inline void auxSolidSphere(GLdouble r){auto* q=gluNewQuadric();gluSphere(q,r,24,16);gluDeleteQuadric(q);}
inline void auxSolidCube(GLdouble lado){cubo(0,0,0,float(lado),float(lado),float(lado));}
inline void auxSolidCylinder(GLdouble r,GLdouble h){auto* q=gluNewQuadric();gluCylinder(q,r,r,h,24,1);gluQuadricOrientation(q,GLU_INSIDE);gluDisk(q,0,r,24,1);gluQuadricOrientation(q,GLU_OUTSIDE);glPushMatrix();glTranslated(0,0,h);gluDisk(q,0,r,24,1);glPopMatrix();gluDeleteQuadric(q);}
inline void auxSolidCone(GLdouble r,GLdouble h){auto* q=gluNewQuadric();gluCylinder(q,r,0,h,32,1);gluQuadricOrientation(q,GLU_INSIDE);gluDisk(q,0,r,32,1);gluDeleteQuadric(q);}
#endif
