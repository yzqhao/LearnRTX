#pragma once

#include <vector>
#include <glad/glad.h>

class Canvas;
void updatebuff(Canvas& canvas);

class Canvas
{
public:
    Canvas(int w, int h) :m_width(w), m_height(h) {}

    void init()
    {
        renderBuff.resize(m_width * m_height * 4, 0.0f);
        glGenBuffers(1, &pixelVBO);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, pixelVBO);
        glBufferData(GL_SHADER_STORAGE_BUFFER, renderBuff.size() * sizeof(float), &renderBuff[0], GL_STREAM_COPY);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    }

    void render()
    {
        updatebuff(*this);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, pixelVBO);
        void* buf = glMapBufferRange(GL_SHADER_STORAGE_BUFFER, 0, renderBuff.size() * sizeof(GLfloat), GL_MAP_WRITE_BIT);
        memcpy(buf, &renderBuff[0], renderBuff.size() * sizeof(GLfloat));
        glUnmapBuffer(GL_SHADER_STORAGE_BUFFER);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    }

    int height() const { return m_height; }
    int width() const { return m_width; }
    int getSampleCount() const { return m_sampleCount; }
    int getMaxDepth() const { return m_maxDepth; }

    std::vector<float> renderBuff;
private:
    int m_width;
    int m_height;
    int m_maxDepth = 10;
    int m_sampleCount = 16;
    GLuint pixelVBO = 0;
};