#pragma once
#include <windows.h>
#include "Vector.h"
#include "fstream"
#include <vector>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define M_PI 3.1415926535897

class TriangleObject
{
private:
	std::vector<Vector2> section;
	std::vector<Vector3> trajectory;

	std::vector<Vector3> normales;
	std::vector<Vector3> rotateVectors;
	std::vector<float> angles;
	std::vector<float> scales;

	std::vector<std::vector<Vector3>> vertexGlobal;
	std::vector<std::vector<std::vector<Vector3>>> vertexNormales;
	std::vector<std::vector<Vector3>> smoothVertexNormales;

	void initValues();
	void initNormales();
	Vector3 transformToGlobal(Vector2& localVertex, Vector3& position, Vector3& rotationAxis, float rotationAngle, float scale);

public:
	TriangleObject();

	void loadFromFile(std::string filename);
	void loadTexture(const char* filename);
	void draw(bool showNormales, bool smoothNormales, bool showCarcass, bool showTexture);
};

TriangleObject::TriangleObject()
{
}
void TriangleObject::initValues()
{
	int trSize = trajectory.size();
	for (int i = 0; i < trSize; i++)
	{
		if (i < trSize - 1 && i > 0)
			normales.push_back(((trajectory[i + 1] - trajectory[i])+ (trajectory[i] - trajectory[i - 1])).normalized());
		else if (i == trSize - 1)
			normales.push_back((trajectory[i] - trajectory[i - 1]).normalized());
		else if (i == 0)
			normales.push_back((trajectory[i + 1] - trajectory[i]).normalized());

		rotateVectors.push_back(Vector3(-normales[i].y, normales[i].x, 0));
		angles.push_back(acos(normales[i].z / normales[i].norm()));

	}

	vertexGlobal.resize(trSize);
	for (int i = 0; i < trSize; i++)
	{
		int sectSize = section.size();
		for (int j = 0; j < sectSize; j++)
		{
			vertexGlobal[i].push_back(transformToGlobal(
				section[j],
				trajectory[i],
				rotateVectors[i],
				angles[i],
				scales[i]
			));
		}
	}


	vertexNormales.resize(trSize);
	smoothVertexNormales.resize(trSize);
	for (int i = 0; i < trSize; i++)
	{
		vertexNormales[i].resize(section.size());
		smoothVertexNormales[i].resize(section.size());
	}

	initNormales();
}

void TriangleObject::initNormales()
{
	int trSize = trajectory.size();
	std::vector<Vector3> prevSectionGlobal(section.size());

	for (int i = 0; i < trSize; ++i) {
		std::vector<Vector3> currentSectionGlobal = vertexGlobal[i];

		if (i == 0 || i == trSize - 1)
		{
			for (int j = 0; j < vertexNormales[i].size(); j++)
				if(i == 0)
					vertexNormales[i][j].push_back(-(normales[i].normalized()));
				else
					vertexNormales[i][j].push_back(normales[i].normalized());
		}

		if (i > 0) {
			for (int j = 0; j < section.size(); ++j) {
				int nextIndex = (j + 1) % section.size();

				Vector3& psg_j = prevSectionGlobal[j];
				Vector3& psg_n = prevSectionGlobal[nextIndex];
				Vector3& csg_j = currentSectionGlobal[j];
				Vector3& csg_n = currentSectionGlobal[nextIndex];

				Vector3 a = psg_j - psg_n;
				Vector3 b = csg_n - psg_n;
				Vector3 normal = Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x).normalized();

				vertexNormales[i - 1][j].push_back(normal);
				vertexNormales[i - 1][nextIndex].push_back(normal);
				vertexNormales[i][j].push_back(normal);
				vertexNormales[i][nextIndex].push_back(normal);
			}
		}
		prevSectionGlobal = currentSectionGlobal;
	}

	for (int i = 0; i < trSize; i++)
	{
		for (int j = 0; j < section.size(); j++)
		{
			Vector3 resultVertexNormal;
			int nCount = vertexNormales[i][j].size();
			for (int k = 0; k < nCount; k++)
			{
				resultVertexNormal += vertexNormales[i][j][k];
			}
			smoothVertexNormales[i][j] = (resultVertexNormal / 3.).normalized();
		}
	}
}

void TriangleObject::loadFromFile(std::string filename)
{
	std::ifstream file;
	file.open(filename.c_str());
	if (!file.is_open())
		return;

	int sectionSize = 0;
	file >> sectionSize;
	section.reserve(sectionSize);
	for (int i = 0; i < sectionSize && !file.eof(); i++)
	{
		float x, y;
		file >> x >> y;
		section.push_back(Vector2(x, y));
	}

	int trajectorySize = 0;
	file >> trajectorySize;
	trajectory.reserve(trajectorySize);
	for (int i = 0; i < trajectorySize && !file.eof(); i++)
	{
		float x, y, z;
		file >> x >> y >> z;
		trajectory.push_back(Vector3(x, y, z));
	}

	scales.reserve(sectionSize);
	for (int i = 0; i < trajectorySize && !file.eof(); i++)
	{
		float s;
		file >> s;
		scales.push_back(s);
	}

	normales.reserve(trajectorySize);
	rotateVectors.reserve(trajectorySize);
	angles.reserve(trajectorySize);
	initValues();
}

void TriangleObject::loadTexture(const char* filename)
{
	int width, height, channels;
	unsigned char* data = stbi_load("tex.bmp", &width, &height, &channels, 0);
	GLuint textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, width, height,
		GL_BGR_EXT, GL_UNSIGNED_BYTE, data);

	stbi_image_free(data);
}

Vector3 TriangleObject::transformToGlobal(
	Vector2& localVertex,
	Vector3& position,
	Vector3& rotationAxis,
	float rotationAngle,
	float scale
) {
	Vector3 normalizedAxis = rotationAxis.normalized();

	// ѕостроение матрицы вращени€
	float c = std::cos(rotationAngle);
	float s = std::sin(rotationAngle);
	float oneMinusC = 1.0f - c;

	float xx = normalizedAxis.x * normalizedAxis.x;
	float yy = normalizedAxis.y * normalizedAxis.y;
	float zz = normalizedAxis.z * normalizedAxis.z;
	float xy = normalizedAxis.x * normalizedAxis.y;
	float xz = normalizedAxis.x * normalizedAxis.z;
	float yz = normalizedAxis.y * normalizedAxis.z;

	float m00 = c + xx * oneMinusC;
	float m01 = xy * oneMinusC - normalizedAxis.z * s;
	float m02 = xz * oneMinusC + normalizedAxis.y * s;

	float m10 = xy * oneMinusC + normalizedAxis.z * s;
	float m11 = c + yy * oneMinusC;
	float m12 = yz * oneMinusC - normalizedAxis.x * s;

	float m20 = xz * oneMinusC - normalizedAxis.y * s;
	float m21 = yz * oneMinusC + normalizedAxis.x * s;
	float m22 = c + zz * oneMinusC;

	float scaledX = localVertex.x * scale;
	float scaledY = localVertex.y * scale;

	float rotatedX = m00 * scaledX + m01 * scaledY + m02 * 0;
	float rotatedY = m10 * scaledX + m11 * scaledY + m12 * 0;
	float rotatedZ = m20 * scaledX + m21 * scaledY + m22 * 0;

	return Vector3(rotatedX + position.x, rotatedY + position.y, rotatedZ + position.z);
}

void drawVertexNormal(const Vector3& vertex, const Vector3& normal)
{
	glBegin(GL_LINES);

	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex3f(vertex.x, vertex.y, vertex.z);
	glVertex3f(vertex.x + normal.x * 0.5f, vertex.y + normal.y * 0.5f, vertex.z + normal.z * 0.5f);

	glEnd();
}


void TriangleObject::draw(bool showNormales = true, bool smoothNormales = true, bool showCarcass = false, bool showTexture = false)
{
	loadTexture("Textures/tex.bmp");
	glMatrixMode(GL_MODELVIEW);
	if (showCarcass) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	else {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}
	glShadeModel(GL_SMOOTH);

	int trSize = trajectory.size();
	std::vector<Vector3> prevSectionGlobal(section.size());
	std::vector<std::vector<Vector3>>& vn = smoothVertexNormales;

	// ќтрисовка объекта
	for (int i = 0; i < trSize; ++i) {
		// ѕреобразование координат текущего сечени€ в глобальные
		std::vector<Vector3> currentSectionGlobal = vertexGlobal[i];

		// ќтрисовка начального и конечного сечений, чтобы "закрыть" фигуру
		if (i == 0 || i == trSize - 1)
		{
			glBegin(GL_TRIANGLES);
			for (int j = 0; j < section.size(); j++)
			{
				Vector3 cv = currentSectionGlobal[j];
				if (smoothNormales)
					glNormal3f(vn[i][j].x, vn[i][j].y, vn[i][j].z);
				else
					glNormal3f(-normales[i].x, -normales[i].y, -normales[i].z);
				glTexCoord2f((j / 2), (j % 2) / 2.);
				glVertex3f(cv.x, cv.y, cv.z);
			}
			glEnd();

			// ќтрисовка нормалей дл€ каждой грани
			if (showNormales && !smoothNormales)
			{
				glDisable(GL_LIGHTING);
				glBegin(GL_LINES);
				for (int j = 0; j < section.size(); ++j) {
					Vector3 cv = currentSectionGlobal[j];
					glVertex3f(cv.x - normales[i].x, cv.y - normales[i].y, cv.z - normales[i].z);
					glVertex3f(cv.x, cv.y, cv.z);
				}
				glEnd();
				glEnable(GL_LIGHTING);
			}
		}

		// ≈сли это не перва€ итераци€, рисуем грани между предыдущим и текущим сечением
		if (i > 0) {
			glBegin(GL_QUADS);
			for (int j = 0; j < section.size(); j++) {
				int nextIndex = (j + 1) % section.size();

				Vector3& psg_j = prevSectionGlobal[j];
				Vector3& psg_n = prevSectionGlobal[nextIndex];
				Vector3& csg_j = currentSectionGlobal[j];
				Vector3& csg_n = currentSectionGlobal[nextIndex];

				// ¬ычисление нормали дл€ этой грани через векторное произведение
				Vector3 a = psg_j - psg_n;
				Vector3 b = csg_n - psg_n;
				Vector3 normal = Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x).normalized();

				if (smoothNormales)
				{
					glNormal3f(vn[i - 1][j].x, vn[i - 1][j].y, vn[i - 1][j].z);
					glTexCoord2f(0, 0); glVertex3f(psg_j.x, psg_j.y, psg_j.z);

					glNormal3f(vn[i][j].x, vn[i][j].y, vn[i][j].z);
					glTexCoord2f(1, 0); glVertex3f(csg_j.x, csg_j.y, csg_j.z);

					glNormal3f(vn[i][nextIndex].x, vn[i][nextIndex].y, vn[i][nextIndex].z);
					glTexCoord2f(1, 1); glVertex3f(csg_n.x, csg_n.y, csg_n.z);

					glNormal3f(vn[i - 1][nextIndex].x, vn[i - 1][nextIndex].y, vn[i - 1][nextIndex].z);
					glTexCoord2f(0, 1); glVertex3f(psg_n.x, psg_n.y, psg_n.z);
				}
				else
				{
					glNormal3f(normal.x, normal.y, normal.z);
					glTexCoord2f(0, 0); glVertex3f(psg_j.x, psg_j.y, psg_j.z);
					glTexCoord2f(1, 0); glVertex3f(csg_j.x, csg_j.y, csg_j.z);
					glTexCoord2f(1, 1); glVertex3f(csg_n.x, csg_n.y, csg_n.z);
					glTexCoord2f(0, 1); glVertex3f(psg_n.x, psg_n.y, psg_n.z);
				}
			}
			glEnd();




			// ќтрисовка нормалей дл€ каждой грани
			if (showNormales && !smoothNormales)
			{
				glDisable(GL_LIGHTING);
				glBegin(GL_LINES);
				for (int j = 0; j < section.size(); ++j) {
					int nextIndex = (j + 1) % section.size();

					Vector3& psg_j = prevSectionGlobal[j];
					Vector3& psg_n = prevSectionGlobal[nextIndex];
					Vector3& csg_j = currentSectionGlobal[j];
					Vector3& csg_n = currentSectionGlobal[nextIndex];

					// ¬ычисление нормали дл€ этой грани через векторное произведение
					Vector3 a = psg_j - psg_n;
					Vector3 b = csg_n - psg_n;
					Vector3 normal = Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x).normalized();

					glVertex3f(psg_j.x, psg_j.y, psg_j.z);
					glVertex3f(psg_j.x + normal.x, psg_j.y + normal.y, psg_j.z + normal.z);

					glVertex3f(csg_j.x, csg_j.y, csg_j.z);
					glVertex3f(csg_j.x + normal.x, csg_j.y + normal.y, csg_j.z + normal.z);

					glVertex3f(csg_n.x, csg_n.y, csg_n.z);
					glVertex3f(csg_n.x + normal.x, csg_n.y + normal.y, csg_n.z + normal.z);

					glVertex3f(psg_n.x, psg_n.y, psg_n.z);
					glVertex3f(psg_n.x + normal.x, psg_n.y + normal.y, psg_n.z + normal.z);
				}
				glEnd();
				glEnable(GL_LIGHTING);
			}
		}
		prevSectionGlobal = currentSectionGlobal;
	}

	
	// ќтрисовка сглаженных нормалей дл€ каждой вершины
	if (showNormales && smoothNormales)
	{
		glDisable(GL_LIGHTING);
		glBegin(GL_LINES);
		for (int i = 0; i < vertexNormales.size(); i++) {
			for (int j = 0; j < section.size(); j++)
			{
				Vector3& cv = vertexGlobal[i][j];
				Vector3& cn = smoothVertexNormales[i][j];
				glVertex3f(cv.x, cv.y, cv.z);
				glVertex3f(cv.x + cn.x, cv.y + cn.y, cv.z + cn.z);
			}
		}
		glEnd();
		glEnable(GL_LIGHTING);
	}
}