#ifndef GridModel_h
#define GridModel_h

#include <vector>

struct GridPoint
{
    int row;
    int column;
    double x;
    double y;
    bool selected;
};

class GridModel
{
public:
    GridModel();
    void Initialize(int canvasWidth, int canvasHeight);
    void ClearSelection();
    const GridPoint& GetPoint(int index) const;
    GridPoint& GetPoint(int index);
    int Size() const;
    int FindNearest(int x, int y, double maxDistance) const;
private:
    std::vector<GridPoint> _points;
};

#endif
