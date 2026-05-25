#pragma once
#include <GLFW/glfw3.h>
#include <vector>
#include <glm/gtc/type_ptr.hpp>
#include "./Core/Vertex3d.h"
#include "./Core/PrimitiveType.h"

class Mesh
{
public:
    using Vertices = std::vector<Vertex3d>;
    using Indices = std::vector<unsigned>;

    Mesh(Vertices vertices, Indices indices, const PrimitiveType primitiveType)
        : m_vertices(std::move(vertices)),
        m_indices(std::move(indices)),
        m_primitiveType(primitiveType)
    {}

    void Draw() const
    {
        glBegin(GetGLPrimitiveType());
        for (const auto& index : m_indices)
        {
            glColor4ubv(glm::value_ptr(m_vertices[index].color));
            glNormal3fv(glm::value_ptr(m_vertices[index].normal));
            glVertex3fv(glm::value_ptr(m_vertices[index].position));
        }
        glEnd();
    }

    void DrawWithArrays() const
    {
        if (m_vertices.empty() || m_indices.empty()) return;

        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(3, GL_FLOAT, sizeof(Vertex3d),
            value_ptr(m_vertices.data()->position));

        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(Vertex3d),
            value_ptr(m_vertices.data()->color));

        glDrawElements(GetGLPrimitiveType(),
            static_cast<GLsizei>(m_indices.size()),
            GL_UNSIGNED_INT,
            m_indices.data());

        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);
    }

private:
    Vertices m_vertices;
    Indices m_indices;
    PrimitiveType m_primitiveType;

    GLenum GetGLPrimitiveType() const
    {
        switch (m_primitiveType)
        {
            case PrimitiveType::QUADS:
                return GL_QUADS;
            case PrimitiveType::TRIANGLE:
                return GL_TRIANGLES;
        }
        return GL_POINTS;
    }
};