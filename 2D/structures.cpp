#include <iostream>
#include "structures.h"
/* ----------Point2d---------- */
Point2d::Point2d() : x(0), y(0)
{

}
Point2d::Point2d(float x_, float y_) : x(x_), y(y_)
{

}

float Point2d::norm()
{
   return sqrt(x * x + y * y);
}

Point2d Point2d::normilize()
{
   float norm_ = this->norm();
   Point2d result;
   if(norm_ != 0)
      result = Point2d(x / norm_, y / norm_);
   return result;
}

Point2d Point2d::operator -()
{
   return Point2d(-this->x, -this->y);
}

Point2d Point2d::operator +(Point2d operand)
{
   Point2d result(this->x + operand.x, this->y + operand.y);
   return result;
}

Point2d Point2d::operator -(Point2d operand)
{
   Point2d result(this->x - operand.x, this->y - operand.y);
   return result;
}

Point2d Point2d::operator /(float value)
{
   Point2d result(this->x / value, this->y / value);
   return result;
}

Point2d Point2d::operator *(float value)
{
   Point2d result(this->x * value, this->y * value);
   return result;
}

void Point2d::operator +=(Point2d operand)
{
   this->x += operand.x;
   this->y += operand.y;
}

/* ----------Color---------- */
Color::Color() : r(0), g(0), b(0)
{

}
Color::Color(uchar r_, uchar g_, uchar b_) : r(r_), g(g_), b(b_)
{

}

void Color::operator+=(Color color)
{
   this->r += color.r;
   this->g += color.g;
   this->b += color.b;
}

Color Color::operator*(char value)
{
   Color result(this->r * value, this->g * value, this->b * value);
   return result;
}

/* ----------Triangle---------- */
Triangle::Triangle() 
{
   rotation = 0;
}
Triangle::Triangle(Point2d p1_, Point2d p2_, Point2d p3_) : p1(p1_), p2(p2_), p3(p3_)
{

}
Point2d& Triangle::operator[] (int index)
{
   if (index == 0)
      return p1;
   if (index == 1)
      return p2;
   if (index == 2)
      return p3;
   std::cerr << "Attempt to access non-existing data\n";
   exit(-1);
}

void Triangle::move(Point2d translation)
{
   p1 += translation;
   p2 += translation;
   p3 += translation;
}

short Triangle::getRotation()
{
   return rotation;
}

void Triangle::rotate(short angle)
{
   rotation += angle;
   rotation %= 360;
}

Point2d Triangle::getCenterOfMass()
{
   return (p1 + p2 + p3) / 3;
}

bool Triangle::inTriangle(Point2d point)
{
   float a = (p1.x - point.x) * (p2.y - p1.y) - (p2.x - p1.x) * (p1.y - point.y);
   float b = (p2.x - point.x) * (p3.y - p2.y) - (p3.x - p2.x) * (p2.y - point.y);
   float c = (p3.x - point.x) * (p1.y - p3.y) - (p1.x - p3.x) * (p3.y - point.y);
   return (a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0);
}
/* ----------TriangleGroup---------- */

void TriangleGroup::add(Triangle tr)
{
   tr.move(-translation);
   group.push_back(tr);
   if (group.size() == 1)
      centerOfMass = tr.getCenterOfMass();
   else
      centerOfMass = (centerOfMass + tr.getCenterOfMass()) / 2;
}

void TriangleGroup::del(unsigned short index)
{
   if (index < group.size())
   {
      Triangle toDel = group[index];
      centerOfMass = centerOfMass * 2 - toDel.getCenterOfMass();
      group.erase(group.begin() + index);
   }
}

unsigned short TriangleGroup::size()
{
   return group.size();
}

Point2d TriangleGroup::getCenterOfMass()
{
   return centerOfMass;
}


Triangle& TriangleGroup::operator[] (int index)
{
   return group[index];
}