#pragma once
#include "Vector2f.h"
#include "./RGBColor.h"
#include <GLFW/glfw3.h>

class Renderer
{
public:
    Renderer(const int width, const int height)
        : m_width(width),
          m_height(height)
    {
    }

    void DrawLine(const Vector2f& from, const Vector2f& to, const RGBColor& color)
    {
        glColor3f(color.r, color.g, color.b);
        glBegin(GL_LINES);
        glVertex2f(from.x, from.y);
        glVertex2f(to.x, to.y);
        glEnd();
    }

    void DrawPolygon(
        const std::vector<Vector2f>& vertices,
        const Vector2f& pos,
        const float angle,
        const float scale,
        const RGBColor& color)
    {
        glPushMatrix();

        glTranslatef(pos.x, pos.y, 0.0f);
        glRotatef(angle * 180.0f / static_cast<float>(M_PI), 0.0f, 0.0f, 1.0f);
        glScalef(scale, scale, 1.0f);

        glColor3f(color.r, color.g, color.b);

        glBegin(GL_LINE_LOOP);
        for (const auto& vertex : vertices)
        {
            glVertex2f(vertex.x, vertex.y);
        }
        glEnd();

        glPopMatrix();
    }

    void Clear()
    {
        SetupProjection();
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
private:
    int m_width;
    int m_height;

    void SetupProjection()
    {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0.0, m_width, 0.0, m_height, -1.0, 1.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }
};