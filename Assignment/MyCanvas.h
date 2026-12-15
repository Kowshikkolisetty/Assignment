#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "GridModel.h"
#include "CircleFitter.h"
#include <vector>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
private:
    enum Mode { Rasterization = 1, CircleFitting = 2 };

    GridModel _grid;
    Mode _mode;
    bool _dragging;
    double _circleCenterX;
    double _circleCenterY;
    double _previewRadius;
    double _rasterRadius;
    double _innerRadius;
    double _outerRadius;
    double _fittedCenterX;
    double _fittedCenterY;
    double _fittedRadius;
    bool _hasRasterResult;
    bool _hasFittedResult;
    std::vector<int> _rasterizedPoints;

    void InitializeGrid();
    void ResetProblem1();
    void ResetProblem2();
    void DrawGrid();
    int FindNearestGridPoint(int x, int y) const;
    void UpdateRadius(int x, int y);
    void RasterizeCircle();
};

#endif // MyCanvas_h
