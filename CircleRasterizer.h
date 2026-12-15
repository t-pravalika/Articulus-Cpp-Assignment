#ifndef CircleRasterizer_h
#define CircleRasterizer_h

#include "GridModel.h"

struct RasterizedCircle
{
    float innerRadius;
    float outerRadius;
    bool hasSelection;
};

class CircleRasterizer
{
public:
    static RasterizedCircle rasterize(GridModel& grid, float centerX,
                                      float centerY, float radius);
};

#endif // CircleRasterizer_h
