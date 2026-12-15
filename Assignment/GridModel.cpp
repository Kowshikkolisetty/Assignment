#include "GridModel.h"
#include <cmath>
#include <limits>

GridModel::GridModel()
{
}

void GridModel::Initialize(int canvasWidth, int canvasHeight)
{
    _points.clear();
    _points.reserve(400);
    const double marginX = canvasWidth * 0.075;
    const double marginY = canvasHeight * 0.075;
    const double spacingX = (canvasWidth - 2.0 * marginX) / 19.0;
    const double spacingY = (canvasHeight - 2.0 * marginY) / 19.0;

    for (int row = 0; row < 20; ++row) {
        for (int column = 0; column < 20; ++column) {
            GridPoint point;
            point.row = row;
            point.column = column;
            point.x = marginX + column * spacingX;
            point.y = marginY + row * spacingY;
            point.selected = false;
            _points.push_back(point);
        }
    }
}

void GridModel::ClearSelection()
{
    for (std::vector<GridPoint>::size_type i = 0; i < _points.size(); ++i) {
        _points[i].selected = false;
    }
}

const GridPoint& GridModel::GetPoint(int index) const
{
    return _points[index];
}

GridPoint& GridModel::GetPoint(int index)
{
    return _points[index];
}

int GridModel::Size() const
{
    return static_cast<int>(_points.size());
}

int GridModel::FindNearest(int x, int y, double maxDistance) const
{
    int nearest = -1;
    double nearestDistanceSquared = maxDistance * maxDistance;
    for (int i = 0; i < Size(); ++i) {
        const double dx = _points[i].x - x;
        const double dy = _points[i].y - y;
        const double distanceSquared = dx * dx + dy * dy;
        if (distanceSquared < nearestDistanceSquared) {
            nearestDistanceSquared = distanceSquared;
            nearest = i;
        }
    }
    return nearest;
}
