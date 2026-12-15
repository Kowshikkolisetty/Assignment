#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>
#include <limits>

void CircleRasterizer::Rasterize(const GridModel& grid,
                                 double centerX,
                                 double centerY,
                                 double radius,
                                 std::vector<int>& selectedIndices,
                                 double& innerRadius,
                                 double& outerRadius)
{
    selectedIndices.clear();
    innerRadius = 0.0;
    outerRadius = 0.0;
    if (radius <= 0.0) return;

    const double spacingEstimate = (grid.Size() > 1)
        ? std::max(grid.GetPoint(1).x - grid.GetPoint(0).x,
                   grid.GetPoint(20).y - grid.GetPoint(0).y)
        : 1.0;

    for (int sector = 0; sector < 72; ++sector) {
        const double angle = 2.0 * 3.14159265358979323846 * sector / 72.0;
        int bestIndex = -1;
        double bestError = std::numeric_limits<double>::infinity();
        for (int i = 0; i < grid.Size(); ++i) {
            const GridPoint& point = grid.GetPoint(i);
            const double dx = point.x - centerX;
            const double dy = point.y - centerY;
            const double distance = std::sqrt(dx * dx + dy * dy);
            const double pointAngle = std::atan2(dy, dx);
            double angleDifference = std::fabs(pointAngle - angle);
            if (angleDifference > 3.14159265358979323846) {
                angleDifference = 2.0 * 3.14159265358979323846 - angleDifference;
            }
            const double angularTolerance = 5.0 * 3.14159265358979323846 / 180.0;
            if (angleDifference > angularTolerance) continue;
            const double error = std::fabs(distance - radius);
            if (error < bestError) {
                bestError = error;
                bestIndex = i;
            }
        }
        if (bestIndex >= 0 && bestError <= spacingEstimate * 0.75) {
            bool duplicate = false;
            for (std::size_t i = 0; i < selectedIndices.size(); ++i) {
                if (selectedIndices[i] == bestIndex) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) selectedIndices.push_back(bestIndex);
        }
    }

    if (selectedIndices.empty()) return;
    innerRadius = std::numeric_limits<double>::infinity();
    outerRadius = 0.0;
    for (std::size_t i = 0; i < selectedIndices.size(); ++i) {
        const GridPoint& point = grid.GetPoint(selectedIndices[i]);
        const double dx = point.x - centerX;
        const double dy = point.y - centerY;
        const double distance = std::sqrt(dx * dx + dy * dy);
        if (distance < innerRadius) innerRadius = distance;
        if (distance > outerRadius) outerRadius = distance;
    }
}
