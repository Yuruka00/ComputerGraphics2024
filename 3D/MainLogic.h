#pragma once
#include "glut.h"
#include "Vector.h"
#include "fstream"
#include <vector>
#include "TriangleObject.h"



class MainLogic
{
public:
	Vector2 windowSize;
	std::string windowName;
	bool orthoMode;


	MainLogic();

	std::vector<TriangleObject> getObjects();
	void addObject(TriangleObject object);

	void loadData(std::string filename);
	void drawObjects();
	void processKeyboard(unsigned char key, int x, int y, float deltaTime);
private:
	std::vector<TriangleObject> objects;
	bool showNormales;
	bool smoothNormales;
	bool showCarcass;
	bool showTexture;
};

MainLogic::MainLogic()
{
	windowSize = Vector2(1024, 680);
	windowName = "emaNwodniw";

	showNormales = false;
	smoothNormales = false;
	showCarcass = false;
	showTexture = false;
}

std::vector<TriangleObject> MainLogic::getObjects()
{
	return objects;
}

void MainLogic::addObject(TriangleObject object)
{
	objects.push_back(object);
}

void MainLogic::drawObjects()
{
	int objCount = objects.size();
	for (int i = 0; i < objCount; i++)
	{
		objects[i].draw(showNormales, smoothNormales, showCarcass, showTexture);
	}
}

void MainLogic::processKeyboard(unsigned char key, int x, int y, float deltaTime)
{
	if (key == 'z')
		showNormales = !showNormales;
	if (key == 'x')
		smoothNormales = !smoothNormales;
	if (key == 'c')
		showCarcass = !showCarcass;
	if (key == 'v')
	{
		showTexture = !showTexture;
		if(showTexture)
			glEnable(GL_TEXTURE_2D);
		else
			glDisable(GL_TEXTURE_2D);
	}
	if (key == 'b')
		orthoMode = !orthoMode;
}