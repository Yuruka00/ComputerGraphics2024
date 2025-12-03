#pragma once
#include "structures.h"
#include <vector>

enum DrawMode
{
   None = 0,
   GroupEditing = 10,
   TriangleAdding = 20,
   PointDragging = 30,
   TriangleEditing = 40,
   TriangleDragging = 50,
};

class DrawControl
{
private:
   // Текущий режим работы
   DrawMode curMode;

   // Вектор, хранящий группы треугольников
   std::vector<TriangleGroup> groups;

   // Объект, хранящий данные добавляемого в данный момент треугольник
   Triangle addingTriangle;


   // Номер текущей группы и треугольника
   unsigned short currentGroupNum;
   unsigned short currentTriangleNum;


   // Количество уже добавленных точек добавляемого треугольника
   unsigned char addingPointsCount;
   // Номер перетаскиваемой точки при добавлении треугольника
   unsigned char draggingPointNum;




   // Максимальное расстояние в пикселях, на котором происходит захватывание точки для её перетаскивания
   float distanceToGrab = 10;


public:
   Color activeGroupColor;
   Color activeTriangleColor;
   Color dotColor;
   Color backgroundColor;
   unsigned char dotWidth;
   unsigned char lineWidth;
   unsigned short lineType;


   char colorStep;
   short moveVelocity;
   short maxVelocity;

   Point2d lastTriangleDraggingPos;


   void init();
   DrawControl();

   // Получение и установка текущего режима работы
   DrawMode getMode();
   const char* setMode(DrawMode newMode);


   // ------------ РАБОТА С НАБОРАМИ ------------- //
   std::vector<TriangleGroup> getGroups();
   unsigned short getGroupsCount();

   TriangleGroup getCurrentGroup();
   unsigned short getCurrentGroupNum();
   unsigned short getCurrentGroupSize();
   Point2d getCurrentGroupTranslation();

   unsigned short createGroup();
   char deleteCurrentGroup();

   void nextGroup();
   void prevGroup();

   void setColorToCurrentGroup(Color color);
   void addColorToCurrentGroup(Color color);
   void moveCurrentGroup(Point2d translation);

   // Используется для остановки движения как набора, так и треугольника с точкой
   void stopMoving();


   // ------------ РАБОТА С ТРЕУГОЛЬНИКАМИ ------------- //
   Triangle getCurrentTriangle();
   unsigned short getCurrentTriangleNum();

   Triangle getAddingTriangle();
   void confirmTriangle();

   void nextTriangle();
   void prevTriangle();

   void moveCurrentTriangle(Point2d translation);
   void translateCurrentTriangle(Point2d translation);
   void rotateCurrentTriangle(short angle);

   char deleteCurrentTriangle();


   // ------------ РАБОТА С ТОЧКАМИ ------------- //
   void addPoint(Point2d p);
   unsigned char getAddingPointsCount();

   char getClosePointNum(Point2d p);

   void setDraggingPointNum(unsigned char num);
   void setDraggingPointPos(Point2d pos);

   void moveCurrentPoint(Point2d translation);
};