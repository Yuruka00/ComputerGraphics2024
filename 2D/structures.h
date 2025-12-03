#pragma once
#include <vector>

using uchar = unsigned char;

class Point2d
{
public:
   float x, y;

   Point2d();
   Point2d(float x_, float y_);

   float norm();
   Point2d normilize();

   Point2d operator -();
   void operator +=(Point2d operand);
   Point2d operator +(Point2d operand);
   Point2d operator -(Point2d operand);
   Point2d operator /(float value);
   Point2d operator *(float value);
};

class Color
{
public:
   uchar r, g, b;

   Color();
   Color(uchar r_, uchar g_, uchar b_);

   void operator +=(Color color);
   Color operator *(char value);
};


class Triangle
{
private:
   Point2d p1, p2, p3;
   short rotation;

public:

   Triangle();
   Triangle(Point2d p1_, Point2d p2_, Point2d p3_);

   void move(Point2d translation);
   void rotate(short angle);
   short getRotation();
   bool inTriangle(Point2d point);
   Point2d getCenterOfMass();

   Point2d& operator [](int index);
};


class TriangleGroup
{

   std::vector<Triangle> group;
   Point2d centerOfMass;
public:
   Color color;
   Point2d translation;

   void add(Triangle tr);
   void del(unsigned short index);
   unsigned short size();
   Point2d getCenterOfMass();

   Triangle& operator[](int index);
};