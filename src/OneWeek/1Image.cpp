
#include "Canvas.h"

void updatebuff(Canvas& canvas)
{
    static int f = 0;

    for (int i = 0; i < canvas.height(); i++)
    {
        for (int j = 0; j < canvas.width(); j++)
        {
            auto ptr = &canvas.renderBuff[(i * canvas.width() + j) * 4];
            ptr[0] = 0.5f * i / (float)canvas.width();
            ptr[1] = 0.5f * j / (float)canvas.height();
            ptr[2] = 0.5f + 0.4f * sinf(0.001f * f);
        }
    }
    ++f;
}