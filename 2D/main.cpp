#include <iostream>
#include <vector>
#include <string>
#include <time.h>
#include "glut.h"
#include "structures.h"
#include "drawcontrol.h"
#include <windows.h>

#define npos std::string::npos

char windowTitleBuff[200];
char windowMainTitle[] = "Треугольное безумие - v0.1";

const USHORT START_WINDOW_WIDTH = 1024;
const USHORT START_WINDOW_HEIGHT = 512;
USHORT windowWidth = START_WINDOW_WIDTH;
USHORT windowHeight = START_WINDOW_HEIGHT;

// DrawControl - класс, содержащий основную структуру и методы взаимодействия с ней
DrawControl drawControl;

// Строки с допустимыми символами для каждой клавиши
std::string nStr = "nNтТ", pStr = "pPзЗ",
wStr = "wWцЦ", aStr = "aAфФ",
sStr = "sSыЫ", dStr = "dDвВ",
rStr = "rRкК", gStr = "gGпП",
bStr = "bBиИ";


// Булевые переменные для определения зажатия клавиш
bool wPressed = false, aPressed = false, sPressed = false, dPressed = false;
short velocity = 0; // Переменная скорости движения примитивов

bool rPressed = false, gPressed = false, bPressed = false;

enum Colors
{
   Red = 0,
   Green = 1,
   Blue = 2,
   Yellow = 3,
   Aqua = 4,
   Purple = 5,
};
std::string colorNames[] = {"Красный", "Зелёный", "Синий", "Жёлтый", "Бирюзовый", "Фиолетовый"};



void setNewWindowTitle(char* title, const char* subtitle)
{
   const short buffsize = 200;
   char buff[buffsize]{ };
   sprintf_s(buff, buffsize, "%s", title);
   strcat_s(buff, buffsize, subtitle);
   glutSetWindowTitle(buff);
}


void InitSettings()
{
   USHORT winWidth = GetSystemMetrics(SM_CXSCREEN);
   USHORT winHeight = GetSystemMetrics(SM_CYSCREEN);
   USHORT winPosX = winWidth / 2 - START_WINDOW_WIDTH / 2;
   USHORT winPosY = winHeight / 2 - START_WINDOW_HEIGHT / 2;

   glutInitDisplayMode(GLUT_RGB);
   glutInitWindowSize(START_WINDOW_WIDTH, START_WINDOW_HEIGHT);
   glutInitWindowPosition(winPosX, winPosY);
   std::cout << 1 << "\n";
   glutCreateWindow(windowMainTitle);
   std::cout << 2 << "\n";
}


void DisplayFunc()
{
   Color bgColor = drawControl.backgroundColor;

   // Копия вектора с наборами треугольников
   std::vector<TriangleGroup> groups;

   // Получение всех наборов
   groups = drawControl.getGroups();
   USHORT groupsCount = groups.size();

   // Объекты для перебора групп
   TriangleGroup curGroup;
   Color curColor;

   // Объекты для перебора примитовов в группе
   USHORT curGroupSize;
   Triangle curTriangle;
   Point2d p1, p2, p3;
   Point2d curGroupTranslate;

   glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
   glClearColor(bgColor.r/255., bgColor.g/255., bgColor.b/255., 1);

   glEnable(GL_LINE_STIPPLE);
   glLineStipple(3, drawControl.lineType);


   // Отрисовка всех наборов
   for (int i = 0; i < groupsCount; i++)
   {
      // Проверка набора на активность в данный момент
      bool groupSelected = false;
      if (drawControl.getMode() != DrawMode::None && i == drawControl.getCurrentGroupNum())
         groupSelected = true;


      curGroup = groups[i];
      curColor = curGroup.color;
      curGroupTranslate = curGroup.translation;
      curGroupSize = curGroup.size();

      for (int j = 0; j < curGroupSize; j++)
      {
         // Проверка треугольника на активность в данный момент
         bool triangleSelected = false;
         if ((drawControl.getMode() == DrawMode::TriangleEditing || drawControl.getMode() == DrawMode::TriangleDragging) && j == drawControl.getCurrentTriangleNum())
            triangleSelected = true;

         curTriangle = groups[i][j];
         Point2d curTriangleCenter = curTriangle.getCenterOfMass();

         glPushMatrix();
         // Поворот каждого треугольника
         Point2d tmp(curGroupTranslate.x + curTriangleCenter.x, curGroupTranslate.y + curTriangleCenter.y);
         glTranslatef(tmp.x, tmp.y, 0.0f);
         glRotatef(curTriangle.getRotation(), 0, 0, 1);
         glTranslatef(-tmp.x, -tmp.y, 0.0f);

         // Смещение набора
         glTranslatef(curGroupTranslate.x, curGroupTranslate.y, 0.0f);

         glColor3ub(curColor.r, curColor.g, curColor.b);
         glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
         glBegin(GL_TRIANGLES);
         {
            for(int k = 0; k < 3; k++)
               glVertex2i(curTriangle[k].x, curTriangle[k].y);
         }
         glEnd();

         // -------- ОТРИСОВКА КОНТУРА ДЛЯ ВЫБРАННЫХ ЭЛЕМЕНТОВ --------- //
         if (groupSelected)
         {
            Color selectColor;
            if (triangleSelected)
               selectColor = drawControl.activeTriangleColor;
            else
               selectColor = drawControl.activeGroupColor;

            glColor3ub(selectColor.r, selectColor.g, selectColor.b);
            glShadeModel(GL_LINE_SMOOTH);
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            glLineWidth(drawControl.lineWidth);
            glBegin(GL_TRIANGLES);
            {
               for (int k = 0; k < 3; k++)
                  glVertex2i(curTriangle[k].x, curTriangle[k].y);
            }
            glEnd();
         }
         glPopMatrix();
      }
   }


   // Отрисовка создаваемого треугольника
   if (drawControl.getMode() == DrawMode::TriangleAdding || drawControl.getMode() == DrawMode::PointDragging)
   {
      curTriangle = drawControl.getAddingTriangle();
      Color dotColor = drawControl.dotColor;

      UCHAR pointsCount = drawControl.getAddingPointsCount();

      glPointSize(drawControl.dotWidth); glEnable(GL_POINT_SMOOTH);
      glBegin(GL_POINTS);
      {
         glColor3ub(dotColor.r, dotColor.g, dotColor.b);
         for (int i = 0; i < pointsCount; i++)
            glVertex2i(curTriangle[i].x, curTriangle[i].y);
      }
      glEnd();
   }
   glFinish();
}


void Reshape(GLint w, GLint h)
{
   windowWidth = w;
   windowHeight = h;
   glViewport(0, 0, w, h);
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   gluOrtho2D(0, w, 0, h);
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();

   // Прямой вызов функции отрисовки, чтобы изображение не рвалось
   DisplayFunc();
}

void KeyboardFunc(UCHAR key, int x, int y)
{
   DrawMode curMode = drawControl.getMode();

   // Обработка зажатия shift
   bool shiftPressed = GetKeyState(16) < 0;

   // Обработка нажатия wasd
   if ((wStr).find(key) != npos)
      wPressed = true;
   else if ((aStr).find(key) != npos)
      aPressed = true;
   else if ((sStr).find(key) != npos)
      sPressed = true;
   else if ((dStr).find(key) != npos)
      dPressed = true;

   // Обработка нажатия rgb
   else if ((rStr).find(key) != npos)
      rPressed = true;
   else if ((gStr).find(key) != npos)
      gPressed = true;
   else if ((bStr).find(key) != npos)
      bPressed = true;

   const char* newTitle = NULL;

   // ------------------ РЕЖИМ ПРОСМОТРА ------------------- //
   if (curMode == DrawMode::None)
   {
      // Создание нового набора и начало создания треугольников
      if (shiftPressed && aStr.find(key) != npos)
      {
         newTitle = drawControl.setMode(DrawMode::TriangleAdding);
         drawControl.createGroup();

         setNewWindowTitle(windowMainTitle, newTitle);
      }
      // Переход к редактированию наборов
      else if (shiftPressed && rStr.find(key) != npos)
      {
         newTitle = drawControl.setMode(DrawMode::GroupEditing);

         setNewWindowTitle(windowMainTitle, newTitle);
      }
   }
   // ------------------ РЕДАКТИРОВАНИЕ НАБОРА ------------------- //
   else if (curMode == DrawMode::GroupEditing)
   {
      // Переход к созданию нового треугольника в текущем наборе
      if (shiftPressed && aStr.find(key) != npos)
      {
         newTitle = drawControl.setMode(DrawMode::TriangleAdding);

         setNewWindowTitle(windowMainTitle, newTitle);
      }
      // Переход к редактированию треугольников
      else if (shiftPressed && rStr.find(key) != npos)
      {
         newTitle = drawControl.setMode(DrawMode::TriangleEditing);

         setNewWindowTitle(windowMainTitle, newTitle);
      }
      // Переход к режиму просмотра
      else if (key == 8)
      {
         newTitle = drawControl.setMode(DrawMode::None);

         setNewWindowTitle(windowMainTitle, newTitle);
      }
      // Выбор следующего набора
      else if (shiftPressed && nStr.find(key) != npos)
      {
         drawControl.nextGroup();
         glutPostRedisplay();
      }
      // Выбор предыдущего набора
      else if (shiftPressed && pStr.find(key) != npos)
      {
         drawControl.prevGroup();
         glutPostRedisplay();
      }
      // Удаление текущего набора
      else if (shiftPressed && dStr.find(key) != npos)
      {
         char res = drawControl.deleteCurrentGroup();
         // Если это был последний набор
         if (res == 1)
         {
            newTitle = drawControl.setMode(DrawMode::None);
            setNewWindowTitle(windowMainTitle, newTitle);
         }
         glutPostRedisplay();
      }
      else if (key == 61)
      {
         // Увеличение компонент цвета
         if (rPressed || gPressed || bPressed)
         {
            Color color(rPressed, gPressed, bPressed);
            drawControl.addColorToCurrentGroup(color);
         }
      }
      else if (key == 45)
      {
         // Уменьшение компонент цвета
         if (rPressed || gPressed || bPressed)
         {
            Color color(-rPressed, -gPressed, -bPressed);
            drawControl.addColorToCurrentGroup(color);
         }
      }
      // Смещение набора
      else if (wPressed || aPressed || sPressed || dPressed)
      {
         Point2d direction(-aPressed + dPressed, -sPressed + wPressed);
         drawControl.moveCurrentGroup(direction);

         glutPostRedisplay();
      }
   }
   // ------------------ ДОБАВЛЕНИЕ ТРЕУГОЛЬНИКА ------------------- //
   else if (curMode == DrawMode::TriangleAdding)
   {
      if (key == 8) // Backspace
      {
         // Если текущая группа не пустая
         if (drawControl.getCurrentGroupSize())
         {
            newTitle = drawControl.setMode(DrawMode::GroupEditing);

            setNewWindowTitle(windowMainTitle, newTitle);
         }
         else
         {
            drawControl.setMode(DrawMode::None);
            drawControl.deleteCurrentGroup();

            setNewWindowTitle(windowMainTitle, "");
         }
      }
      else if (key == 13)
      {
         drawControl.confirmTriangle();
      }
      // Смещение последней точки
      else if (wPressed || aPressed || sPressed || dPressed)
      {
         Point2d direction(-aPressed + dPressed, -sPressed + wPressed);
         drawControl.moveCurrentPoint(direction);

         glutPostRedisplay();
      }
   }
   // ------------------ ПЕРЕТАСКИВАНИЕ ТОЧКИ ------------------- //
   else if (curMode == DrawMode::PointDragging)
   {

   }
   // ------------------ РЕДАКТИРОВАНИЕ ТРЕУГОЛЬНИКОВ ------------------- //
   else if (curMode == DrawMode::TriangleEditing)
   {
      if (key == 8)
      {
         newTitle = drawControl.setMode(DrawMode::GroupEditing);


         setNewWindowTitle(windowMainTitle, newTitle);
      }
      // Выбор следующего треугольника
      else if (shiftPressed && nStr.find(key) != npos)
      {
         drawControl.nextTriangle();
         glutPostRedisplay();
      }
      // Выбор предыдущего треугольника
      else if (shiftPressed && pStr.find(key) != npos)
      {
         drawControl.prevTriangle();
         glutPostRedisplay();
      }
      // Удаление текущего треугольника
      else if (shiftPressed && dStr.find(key) != npos)
      {
         char res = drawControl.deleteCurrentTriangle();
         if (res == 1)
         {
            newTitle = drawControl.setMode(DrawMode::None);
            setNewWindowTitle(windowMainTitle, newTitle);
         }
         glutPostRedisplay();
      }
      // Смещение текущего треугольника
      else if (wPressed || aPressed || sPressed || dPressed)
      {
         Point2d direction(-aPressed + dPressed, -sPressed + wPressed);
         drawControl.moveCurrentTriangle(direction);

         glutPostRedisplay();
      }
      // Поворот текущего треугольника
      else if (rPressed)
      {
         if (key == 61)
            drawControl.rotateCurrentTriangle(-5);
         else if(key == 45)
            drawControl.rotateCurrentTriangle(5);
      }
   }
   glutPostRedisplay();
}

void KeyboardUpFunc(UCHAR key, int x, int y)
{
   // Обработка нажатия wasd
   if ((wStr).find(key) != npos)
      wPressed = false;
   else if ((aStr).find(key) != npos)
      aPressed = false;
   else if ((sStr).find(key) != npos)
      sPressed = false;
   else if ((dStr).find(key) != npos)
      dPressed = false;
   // Обработка нажатия rgb
   else if ((rStr).find(key) != npos)
      rPressed = false;
   else if ((gStr).find(key) != npos)
      gPressed = false;
   else if ((bStr).find(key) != npos)
      bPressed = false;

   if (drawControl.getMode() == DrawMode::None)
   {

   }
   else if (drawControl.getMode() == DrawMode::GroupEditing)
   {
      if (!wPressed && !aPressed && !sPressed && !dPressed)
         drawControl.stopMoving();
   }
   else if (drawControl.getMode() == DrawMode::TriangleAdding)
   {
      if (!wPressed && !aPressed && !sPressed && !dPressed)
         drawControl.stopMoving();
   }
   else if (drawControl.getMode() == DrawMode::TriangleEditing)
   {
      if (!wPressed && !aPressed && !sPressed && !dPressed)
         drawControl.stopMoving();
   }
}


void MouseFunc(int button, int state, int x, int y)
{
   y = windowHeight - y;
   Point2d curPoint(x, y);
   DrawMode curMode = drawControl.getMode();

   if (curMode == DrawMode::GroupEditing)
   {
   }
   else if (curMode == DrawMode::TriangleAdding)
   {
      if (button == GLUT_LEFT_BUTTON)
      {
         if (state == GLUT_DOWN)
         {
            short closePointNum = drawControl.getClosePointNum(Point2d(x, y));
            if (closePointNum != -1)
            {
               drawControl.setMode(DrawMode::PointDragging);
               drawControl.setDraggingPointNum(closePointNum);
            }
            else
            {
               drawControl.addPoint(Point2d(x, y));
            }
            glutPostRedisplay();
         }
      }
   }
   else if (curMode == DrawMode::PointDragging)
   {
      if (button == GLUT_LEFT_BUTTON)
      {
         if (state == GLUT_DOWN)
         {
         }
         else if (state == GLUT_UP)
         {
            drawControl.setMode(DrawMode::TriangleAdding);
         }
      }
   }
   else if (curMode == DrawMode::TriangleEditing)
   {
      if (button == GLUT_LEFT_BUTTON)
      {
         if (state == GLUT_DOWN)
         {
            Triangle curTriangle = drawControl.getCurrentTriangle();
            Point2d curGroupTranslation = drawControl.getCurrentGroupTranslation();
            curTriangle.move(curGroupTranslation);
            if (curTriangle.inTriangle(curPoint))
            {
               drawControl.setMode(DrawMode::TriangleDragging);
               drawControl.lastTriangleDraggingPos = curPoint;
            }
         }
      }
   }
   else if (curMode == DrawMode::TriangleDragging)
   {
      if (button == GLUT_LEFT_BUTTON)
      {
         if (state == GLUT_DOWN)
         {
         }
         else if (state == GLUT_UP)
         {
            drawControl.setMode(DrawMode::TriangleEditing);
            glutPostRedisplay();
         }
      }
   }
}

void Motion(int x, int y)
{
   y = windowHeight - y;
   Point2d curPos(x, y);
   DrawMode curMode = drawControl.getMode();

   bool shiftPressed = GetKeyState(16) < 0;

   if (curMode == DrawMode::None)
   {
   }
   else if (curMode == DrawMode::GroupEditing)
   {
   }
   else if (curMode == DrawMode::TriangleAdding)
   {
   }
   else if (curMode == DrawMode::PointDragging)
   {
      drawControl.setDraggingPointPos(curPos);
      glutPostRedisplay();
   }
   else if (curMode == DrawMode::TriangleDragging)
   {
      Point2d translation = curPos - drawControl.lastTriangleDraggingPos;
      drawControl.lastTriangleDraggingPos = curPos;
      drawControl.translateCurrentTriangle(translation);
      glutPostRedisplay();
   }
}
// ------------------------ МЕНЮ --------------------------- //
void ColorHandler(int option)
{
   short offset = option / 100;
   short colorNum = option % 100;
   Color c;
   switch (colorNum)
   {
   case 0:
      c = Color(255, 0, 0);
      break;
   case 1:
      c = Color(0, 255, 0);
      break;
   case 2:
      c = Color(0, 0, 255);
      break;
   case 3:
      c = Color(200, 200, 0);
      break;
   case 4:
      c = Color(0, 200, 200);
      break;
   case 5:
      c = Color(200, 0, 200);
      break;
   default:
      break;
   }

   if (offset == 0)
      drawControl.activeGroupColor = c;
   else if (offset == 1 && drawControl.getMode() == DrawMode::GroupEditing)
      drawControl.setColorToCurrentGroup(c);
   else if (offset == 2)
      drawControl.activeTriangleColor = c;
   else if (offset == 3)
      drawControl.dotColor = c;
   else if (offset == 4)
      drawControl.backgroundColor = c;
   glutPostRedisplay();
}

void WidthHandler(int option)
{
   short offset = option / 100;
   short width = option % 100;

   if (offset == 0)
      drawControl.dotWidth = width;
   else if (offset == 1)
      drawControl.lineWidth = width;
   glutPostRedisplay();

}


void lineType(int option)
{
   unsigned short lineType = 0xFFFF;

   switch (option)
   {
   case 0:
      lineType = 0xFFFF;
      break;
   case 1:
      lineType = 0xF0F0;
      break;
   case 2:
      lineType = 0xAAAA;
      break;
   case 3:
      lineType = 0xC3C3;
      break;
   default:
      break;
   }

   drawControl.lineType = lineType;
   glutPostRedisplay();
}
// ....

void settingsMenu(int option)
{

}

void groupsMenu(int option)
{
   switch (option)
   {
   case 0:
      if (drawControl.getMode() == DrawMode::GroupEditing)
      {
         char res = drawControl.deleteCurrentGroup();
         // Если это был последний набор
         if (res == 1)
         {
            const char* newTitle = drawControl.setMode(DrawMode::None);
            setNewWindowTitle(windowMainTitle, newTitle);
         }
         glutPostRedisplay();
      }
   default:
      break;
   }
}

void trianglesMenu(int option)
{
   switch (option)
   {
   case 0:
      if (drawControl.getMode() == DrawMode::TriangleEditing)
      {
         char res = drawControl.deleteCurrentTriangle();
         if (res == 1)
         {
            const char *newTitle = drawControl.setMode(DrawMode::None);
            setNewWindowTitle(windowMainTitle, newTitle);
         }
         glutPostRedisplay();
      }
   case 1:
      if (drawControl.getMode() == DrawMode::TriangleEditing)
      {
         drawControl.rotateCurrentTriangle(-90);
         glutPostRedisplay();
      }
   default:
      break;
   }
}

void mainMenu(int option)
{

}

void createMenu()
{
   short offset = 0;
   int activeGroupColorH = glutCreateMenu(ColorHandler);
   for (int i = Red + offset; i <= Purple + offset; i++)
      glutAddMenuEntry(colorNames[i - offset].c_str(), i);
   
   offset = 100;

   int currentGroupColorH = glutCreateMenu(ColorHandler);
   for (int i = Red + offset; i <= Purple + offset; i++)
      glutAddMenuEntry(colorNames[i - offset].c_str(), i);

   offset = 200;

   int activeTriangleColorH = glutCreateMenu(ColorHandler);
   for (int i = Red + offset; i <= Purple + offset; i++)
      glutAddMenuEntry(colorNames[i - offset].c_str(), i);

   offset = 300;

   int dotColorH = glutCreateMenu(ColorHandler);
   for (int i = Red + offset; i <= Purple + offset; i++)
      glutAddMenuEntry(colorNames[i - offset].c_str(), i);

   offset = 400;

   int backgroundColorH = glutCreateMenu(ColorHandler);
   for (int i = Red + offset; i <= Purple + offset; i++)
      glutAddMenuEntry(colorNames[i - offset].c_str(), i);


   offset = 0;

   std::string str;
   int dotWidthH = glutCreateMenu(WidthHandler);
   for (int i = 1 + offset; i <= 6 + offset; i++)
   {
      str = (std::to_string(i - offset) + " px");
      glutAddMenuEntry(str.c_str(), i);
   }
   
   offset = 100;

   int lineWidthH = glutCreateMenu(WidthHandler);
   for (int i = 1 + offset; i <= 6 + offset; i++)
   {
      str = (std::to_string(i - offset) + " px");
      glutAddMenuEntry(str.c_str(), i);
   }

   int lineTypeH = glutCreateMenu(lineType);
   glutAddMenuEntry("Сплошная", 0);
   glutAddMenuEntry("Сплошная с пробелами", 1);
   glutAddMenuEntry("Пунктирная", 2);
   glutAddMenuEntry("Двойная пунктирная", 3);

   int settingsMenuH = glutCreateMenu(settingsMenu);
   glutAddSubMenu("Цвет выделения активного набора", activeGroupColorH);
   glutAddSubMenu("Цвет выделения активного примитива", activeTriangleColorH);
   glutAddSubMenu("Цвет добавляемых точек", dotColorH);
   glutAddSubMenu("Цвет фона", backgroundColorH);
   glutAddSubMenu("Толщина точек", dotWidthH);
   glutAddSubMenu("Толщина линии выделения", lineWidthH);
   glutAddSubMenu("Тип линии выделения", lineTypeH);

   int groupsMenuH = glutCreateMenu(groupsMenu);
   glutAddMenuEntry("Удалить текущий набор", 0);
   glutAddSubMenu("Цвет текущего набора", currentGroupColorH);

   int trianglesMenuH = glutCreateMenu(trianglesMenu);
   glutAddMenuEntry("Удалить текущий треугольник", 0);
   glutAddMenuEntry("Повернуть текущий треугольник на 90 градусов", 1);

   glutCreateMenu(mainMenu);
   glutAddSubMenu("Настройки", settingsMenuH);
   glutAddSubMenu("Наборы", groupsMenuH);
   glutAddSubMenu("Треугольники", trianglesMenuH);
   glutAttachMenu(GLUT_RIGHT_BUTTON);
}


int main(int argc, char *argv[])
{
   drawControl.init();
   
   glutInit(&argc, argv);

   InitSettings();
   glutDisplayFunc(DisplayFunc);
   glutKeyboardFunc(KeyboardFunc);
   glutKeyboardUpFunc(KeyboardUpFunc);
   glutReshapeFunc(Reshape);
   glutMouseFunc(MouseFunc);

   glutMotionFunc(Motion);

   createMenu();
   glutMainLoop();
}