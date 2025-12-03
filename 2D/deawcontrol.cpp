#include "drawcontrol.h"
#include <time.h>

// Инициализация //
void DrawControl::init()
{
   currentGroupNum = 0;
   currentTriangleNum = 0;
   curMode = DrawMode::None;
   addingPointsCount = 0;
   draggingPointNum = 0;

   backgroundColor = Color(180, 180, 180);
   activeGroupColor = Color(30, 160, 20);
   activeTriangleColor = Color(140, 60, 180);
   dotColor = Color(255, 0, 255);

   dotWidth = 6;
   lineWidth = 3;
   lineType = 0xFFFF;


   colorStep = 5;
   moveVelocity = 0;
   maxVelocity = 20;
}

DrawControl::DrawControl() 
{ 
   init();
}


// Получение/Установка режима работы //
// Получение/Установка режима работы //
DrawMode DrawControl::getMode()
{
   return curMode;
}

const char* DrawControl::setMode(DrawMode newMode)
{
   // При попытке редактировать наборы, если они ещё не были созданы, смена режима не произойдёт
   if (newMode == DrawMode::GroupEditing)
      if (groups.size() == 0)
         return "";


   // Если заканчивается редактирование треугольника, то обнуляется количество редактируемых точек
   if (curMode == DrawMode::TriangleAdding && (newMode == DrawMode::None || newMode == DrawMode::GroupEditing))
      addingPointsCount = 0;


   curMode = newMode;
   switch (curMode)
   {
   case None:
      return "";
      break;
   case GroupEditing:
      return " -- Редактирование наборов";
      break;
   case TriangleAdding:
      return " -- Добавление треугольников";
      break;
   case PointDragging:
      return " -- Добавление треугольников";
      break;
   case TriangleEditing:
      return " -- Редактирование треугольников";
      break;
   case TriangleDragging:
      return " -- Редактирование треугольников";
      break;
   default:
      return "";
      break;
   }
}

// ------------ РАБОТА С ТОЧКАМИ ------------- //
void DrawControl::addPoint(Point2d p)
{
   if (addingPointsCount < 3)
   {
      addingTriangle[addingPointsCount] = p;
      addingPointsCount++;
   }
}

unsigned char DrawControl::getAddingPointsCount()
{
   return addingPointsCount;
}

char DrawControl::getClosePointNum(Point2d p)
{
   for (int i = 0; i < addingPointsCount; i++)
   {
      int difX = (addingTriangle[i].x - p.x);
      int difY = (addingTriangle[i].y - p.y);
      float dist = sqrt(pow(difX, 2) + pow(difY, 2));
      if (dist < distanceToGrab)
         return i;
   }
   return -1;
}

void DrawControl::setDraggingPointNum(unsigned char num)
{
   if(num < 3)
      draggingPointNum = num;
}

void DrawControl::setDraggingPointPos(Point2d pos)
{
   addingTriangle[draggingPointNum] = pos;
}


void DrawControl::moveCurrentPoint(Point2d translation)
{
   if (addingPointsCount > 0 && addingPointsCount < 4)
   {
      if (moveVelocity < maxVelocity)
         moveVelocity += 1;
      addingTriangle[addingPointsCount - 1] += translation.normilize() * moveVelocity;
   }
}


// ------------ РАБОТА С ТРЕУГОЛЬНИКАМИ ------------- //
Triangle DrawControl::getAddingTriangle()
{
   return addingTriangle;
}

void DrawControl::confirmTriangle()
{
   if (addingPointsCount == 3)
   {
      if (currentGroupNum >= groups.size())
      {
         TriangleGroup newGroup;
         groups.push_back(newGroup);
         currentGroupNum = groups.size() - 1;
      }
      groups[currentGroupNum].add(addingTriangle);
   }
   addingPointsCount = 0;
}


Triangle DrawControl::getCurrentTriangle()
{
   Triangle result;
   TriangleGroup curGroup = groups[currentGroupNum];
   if (currentTriangleNum < curGroup.size())
   {
      result = curGroup[currentTriangleNum];
   }
   return result;
}

unsigned short DrawControl::getCurrentTriangleNum()
{
   return currentTriangleNum;
}

void DrawControl::nextTriangle()
{
   TriangleGroup curGroup = groups[currentGroupNum];
   if (currentTriangleNum + 1 < curGroup.size())
      currentTriangleNum++;
   else
      currentTriangleNum = 0;
}

void DrawControl::prevTriangle()
{
   TriangleGroup curGroup = groups[currentGroupNum];
   if (currentTriangleNum > 0)
      currentTriangleNum--;
   else
      currentTriangleNum = curGroup.size() - 1;
}

void DrawControl::translateCurrentTriangle(Point2d translation)
{
   TriangleGroup& curGroup = groups[currentGroupNum];
   if (currentTriangleNum < curGroup.size())
   {
      Triangle& curTriangle = curGroup[currentTriangleNum];
      curTriangle.move(translation);
   }
}


void DrawControl::moveCurrentTriangle(Point2d translation)
{
   TriangleGroup &curGroup = groups[currentGroupNum];
   if (currentTriangleNum < curGroup.size())
   {
      if (moveVelocity < maxVelocity)
         moveVelocity += 1;
      Triangle& curTriangle = curGroup[currentTriangleNum];
      curTriangle.move(translation.normilize() * moveVelocity);
   }
}

void DrawControl::rotateCurrentTriangle(short angle)
{
   TriangleGroup& curGroup = groups[currentGroupNum];
   if (currentTriangleNum < curGroup.size())
   {
      Triangle& curTriangle = curGroup[currentTriangleNum];
      curTriangle.rotate(angle);
   }
}

char DrawControl::deleteCurrentTriangle()
{
   unsigned short size_ = groups[currentGroupNum].size();
   if (currentTriangleNum < size_)
   {
      groups[currentGroupNum].del(currentTriangleNum);
      if (currentTriangleNum == (size_ - 1) && currentTriangleNum != 0)
         currentTriangleNum--;

      // Если удаляется последний треугольник
      if ((size_ - 1) == 0)
         return 1;
      return 0;
   }
   return 2;
}


// ------------ РАБОТА С НАБОРАМИ ------------- //
std::vector<TriangleGroup> DrawControl::getGroups()
{
   return groups;
}
TriangleGroup DrawControl::getCurrentGroup()
{
   return groups[currentGroupNum];
}

unsigned short DrawControl::getCurrentGroupNum()
{
   return currentGroupNum;
}

unsigned short DrawControl::getCurrentGroupSize()
{
   unsigned short result = 0;
   if(currentGroupNum < groups.size())
      result = groups[currentGroupNum].size();
   return result;
}

Point2d DrawControl::getCurrentGroupTranslation()
{
   Point2d result;
   unsigned short size_ = groups.size();
   if (currentGroupNum < size_)
      result = groups[currentGroupNum].translation;
   
   return result;
}


unsigned short DrawControl::getGroupsCount()
{
   return groups.size();
}





unsigned short DrawControl::createGroup()
{
   TriangleGroup newGroup;
   groups.push_back(newGroup);
   currentGroupNum = groups.size() - 1;
   return currentGroupNum;
}

char DrawControl::deleteCurrentGroup()
{
   unsigned short size_ = groups.size();
   if (currentGroupNum < size_)
   {
      groups.erase(groups.begin() + currentGroupNum);
      if (currentGroupNum == (size_ - 1) && currentGroupNum != 0)
         currentGroupNum--;

      if ((size_ - 1) == 0)
         return 1;
      return 0;
   }
   return 2;
}

void DrawControl::nextGroup()
{
   if (currentGroupNum + 1 < groups.size())
      currentGroupNum++;
   else
      currentGroupNum = 0;
}

void DrawControl::prevGroup()
{
   if (currentGroupNum > 0)
      currentGroupNum--;
   else
      currentGroupNum = groups.size() - 1;
}

void DrawControl::setColorToCurrentGroup(Color color)
{
   TriangleGroup& currentGroup = groups[currentGroupNum];
   currentGroup.color = color;
}

void DrawControl::addColorToCurrentGroup(Color color)
{
   TriangleGroup &currentGroup = groups[currentGroupNum];
   currentGroup.color += color * colorStep;
}

void DrawControl::moveCurrentGroup(Point2d translation)
{
   if(moveVelocity < maxVelocity)
      moveVelocity += 1;
   TriangleGroup& currentGroup = groups[currentGroupNum];
   currentGroup.translation += translation.normilize() * moveVelocity;
}

void DrawControl::stopMoving()
{
   moveVelocity = 0;
}