#pragma once
#include "../../../Utils/Graphics/Mesh.h"
#include <vector>

class RhombicTriacontahedronViewController
{
public:
    explicit RhombicTriacontahedronViewController(const float size)
        : m_size(size),
        m_mesh(CreateMesh())
    {}

    void Draw() const
    {
        glPushMatrix();
        glScalef(m_size * 0.5f, m_size * 0.5f, m_size * 0.5f);
        m_mesh.DrawWithArrays();
        glPopMatrix();
    }
private:
    float m_size;
    Mesh m_mesh;

    static Mesh CreateMesh()
    {
        constexpr float phi = 1.6180339887f;
        constexpr float invPhi = 0.6180339887f;

        glm::vec3 pos[32] = {
            {0, 1, phi}, {0, -1, phi}, {0, 1, -phi}, {0, -1, -phi},
            {1, phi, 0}, {-1, phi, 0}, {1, -phi, 0}, {-1, -phi, 0},
            {phi, 0, 1}, {-phi, 0, 1}, {phi, 0, -1}, {-phi, 0, -1},
            {1, 1, 1}, {1, 1, -1}, {1, -1, 1}, {1, -1, -1},
            {-1, 1, 1}, {-1, 1, -1}, {-1, -1, 1}, {-1, -1, -1},
            {0, phi, invPhi}, {0, -phi, invPhi}, {0, phi, -invPhi}, {0, -phi, -invPhi},
            {phi, invPhi, 0}, {-phi, invPhi, 0}, {phi, -invPhi, 0}, {-phi, -invPhi, 0},
            {invPhi, 0, phi}, {-invPhi, 0, phi}, {invPhi, 0, -phi}, {-invPhi, 0, -phi}
        };

        std::vector<unsigned int> faceIndices = {
            0, 28, 1, 29,
            0, 12, 4, 20,
            0, 20, 5, 16,
            0, 28, 8, 12,
            0, 16, 9, 29,
            1, 14, 6, 21,
            1, 21, 7, 18,
            1, 28, 8, 14,
            1, 18, 9, 29,
            2, 30, 3, 31,
            2, 13, 4, 22,
            2, 22, 5, 17,
            2, 30, 10, 13,
            2, 17, 11, 31,
            3, 15, 6, 23,
            3, 23, 7, 19,
            3, 30, 10, 15,
            3, 19, 11, 31,
            4, 12, 8, 24,
            4, 24, 10, 13,
            4, 20, 5, 22,
            5, 16, 9, 25,
            5, 25, 11, 17,
            6, 14, 8, 26,
            6, 26, 10, 15,
            6, 21, 7, 23,
            7, 18, 9, 27,
            7, 27, 11, 19,
            8, 24, 10, 26,
            9, 25, 11, 27
        };

        glm::u8vec4 colors[5] = {
            {255, 80, 80, 255},
            {80, 255, 80, 255},
            {80, 80, 255, 255},
            {255, 255, 80, 255},
            {255, 80, 255, 255}
        };

        Mesh::Vertices vertices;
        Mesh::Indices indices;

        for (size_t i = 0; i < faceIndices.size(); i += 4)
        {
            glm::u8vec4 color = colors[(i / 4) % 5];

            glm::vec3 v0 = pos[faceIndices[i]];
            glm::vec3 v1 = pos[faceIndices[i + 1]];
            glm::vec3 v2 = pos[faceIndices[i + 2]];
            glm::vec3 v3 = pos[faceIndices[i + 3]];

            glm::vec3 normal = normalize(cross(v1 - v0, v2 - v0));

            glm::vec3 faceCenter = (v0 + v1 + v2 + v3) / 4.0f;

            if (dot(normal, faceCenter) < 0.0f)
            {
                normal = -normal;
                for (int j = 3; j >= 0; --j)
                {
                    vertices.push_back({ pos[faceIndices[i + j]], normal, color });
                    indices.push_back(static_cast<unsigned int>(vertices.size() - 1));
                }
            }
            else
            {
                for (unsigned j = 0; j < 4; ++j)
                {
                    vertices.push_back({ pos[faceIndices[i + j]], normal, color });
                    indices.push_back(static_cast<unsigned int>(vertices.size() - 1));
                }
            }
        }

        return {
            vertices,
            indices,
            PrimitiveType::QUADS
        };
    }
};