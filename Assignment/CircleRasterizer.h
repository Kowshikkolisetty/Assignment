#ifndef CircleRasterizer_h
#define CircleRasterizer_h

#include "GridModel.h"
#include <vector>

class CircleRasterizer
{
public:
    static void Rasterize(const GridModel& grid,
                          double centerX,
                          double centerY,
                          double radius,
                          std::vector<int>& selectedIndices,
                          double& innerRadius,
                          double& outerRadius);
};

#endif
