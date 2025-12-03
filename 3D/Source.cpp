#include <iostream>
#include "glut.h"
#include "MainLogic.h"
#include "Camera.h"

#define M_PI 3.1415926535897

using namespace std;

MainLogic mainLogic;
Camera camera;

float lastFrameTime = 0.f;
float deltaTime = 0.f;

void initLighting();

void init()
{
   glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
   glutInitWindowSize((int)mainLogic.windowSize.x, (int)mainLogic.windowSize.y);
   glutCreateWindow(mainLogic.windowName.c_str());
   glEnable(GL_DEPTH_TEST);
   glutSetCursor(GLUT_CURSOR_NONE);

   //glClearColor(0.53f, 0.81f, 0.98f, 1.0f);
   //initLighting();
}

void display()
{
   glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   if(mainLogic.orthoMode)
      glOrtho(-10, 10, -10, 10, -10, 10);
   else
      gluPerspective(90, 4.0f / 3.0f, 0.1, 100);
   Vector3 clook = camera.front;
   Vector3 cpos = camera.position;
   gluLookAt(cpos.x, cpos.y, cpos.z, cpos.x + clook.x, cpos.y + clook.y, cpos.z + clook.z, 0, 1, 0);

   int objectsCount = mainLogic.getObjects().size();

   mainLogic.drawObjects();

   glutSwapBuffers();
   glutPostRedisplay();

   float currentFrameTime = glutGet(GLUT_ELAPSED_TIME) / 1000.f;
   deltaTime = currentFrameTime - lastFrameTime;
   lastFrameTime = currentFrameTime;
}

void keyboard(unsigned char key, int x, int y) 
{
   camera.processKeyboard(key, x, y, deltaTime);
   mainLogic.processKeyboard(key, x, y, deltaTime);

   glutPostRedisplay();
}

void mouseMotion(int x, int y) {
   
   camera.processMouse(x, y, deltaTime);
   glutPostRedisplay();
}

void initLighting() {
   GLfloat lightPos[] = { 100.0f, 1000.0f, 100.0f, 1.0f };
   GLfloat ambientLight[] = { 0.4f, 0.4f, 0.4f, 1.0f };
   GLfloat diffuseLight[] = { 0.8f, 0.8f, 0.8f, 1.0f };
   GLfloat specularLight[] = { 1.0f, 1.0f, 1.0f, 1.0f };
   glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
   glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
   glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
   glLightfv(GL_LIGHT0, GL_SPECULAR, specularLight);

   glEnable(GL_LIGHTING);
   glEnable(GL_LIGHT0);

   GLfloat ambient[] = { 0.6f, 0.2f, 0.7f, 1.0f };
   GLfloat diffuse[] = { 0.6f, 0.2f, 0.7f, 1.0f };
   GLfloat specular[] = { 0.8f, 0.8f, 0.8f, 1.0f };
   GLfloat shininess = 50.0f;

   glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
   glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
   glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
   glMaterialf(GL_FRONT, GL_SHININESS, shininess);
}


int main(int argc, char** argv) {
   glutInit(&argc, argv);

   TriangleObject obj1;
   obj1.loadFromFile("Data/lab_input.txt");
   mainLogic.addObject(obj1);

   init();

   glutDisplayFunc(display);
   glutKeyboardFunc(keyboard);
   glutPassiveMotionFunc(mouseMotion);

   glutWarpPointer(mainLogic.windowSize.x / 2, mainLogic.windowSize.y / 2);
   glutMainLoop();

   return 0;
}