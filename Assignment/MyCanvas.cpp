
#include "MyCanvas.h"
#include "CircleRasterizer.h"
#include <iostream>
#include <cmath>
#include <cstdio>
#include <vector>

MyCanvas::MyCanvas()
: _mode(Rasterization)
, _dragging(false)
, _circleCenterX(0.0)
, _circleCenterY(0.0)
, _previewRadius(0.0)
, _rasterRadius(0.0)
, _innerRadius(0.0)
, _outerRadius(0.0)
, _fittedCenterX(0.0)
, _fittedCenterY(0.0)
, _fittedRadius(0.0)
, _hasRasterResult(false)
, _hasFittedResult(false)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();
    if (_grid.Size() == 0) {
        InitializeGrid();
    }

    DrawGrid();

    if (_mode == Rasterization) {
        if (_dragging) {
            glLineWidth(1.3f);
            drawCircle(static_cast<GLint>(_circleCenterX),
                       static_cast<GLint>(_circleCenterY),
                       static_cast<GLuint>(_previewRadius),
                       127, 127, 127);
        } else if (_hasRasterResult) {
            glLineWidth(3.0f);
            drawCircle(static_cast<GLint>(_circleCenterX),
                       static_cast<GLint>(_circleCenterY),
                       static_cast<GLuint>(_rasterRadius),
                       0, 0, 255);
            glLineWidth(1.0f);
            drawCircle(static_cast<GLint>(_circleCenterX),
                       static_cast<GLint>(_circleCenterY),
                       static_cast<GLuint>(_innerRadius),
                       255, 0, 0);
            drawCircle(static_cast<GLint>(_circleCenterX),
                       static_cast<GLint>(_circleCenterY),
                       static_cast<GLuint>(_outerRadius),
                       255, 0, 0);
            glLineWidth(1.3f);
        }
    } else if (_hasFittedResult) {
        glLineWidth(2.0f);
        drawCircle(static_cast<GLint>(_fittedCenterX),
                   static_cast<GLint>(_fittedCenterY),
                   static_cast<GLuint>(_fittedRadius),
                   255, 0, 0);
        glLineWidth(1.3f);
    }
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (_grid.Size() == 0) {
        InitializeGrid();
    }

    const int canvasY = static_cast<int>(_height) - y;
    if (button == GLUT_LEFT_BUTTON) {
        if (_mode == Rasterization) {
            if (state == GLUT_DOWN) {
                ResetProblem1();
                _dragging = true;
                _circleCenterX = x;
                _circleCenterY = canvasY;
                _previewRadius = 0.0;
            } else if (state == GLUT_UP && _dragging) {
                UpdateRadius(x, y);
                _dragging = false;
                RasterizeCircle();
            }
        } else if (state == GLUT_DOWN) {
            const int index = FindNearestGridPoint(x, canvasY);
            if (index >= 0) {
                GridPoint& point = _grid.GetPoint(index);
                point.selected = !point.selected;
                _hasFittedResult = false;
            }
        }
    }
    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_mode == Rasterization && _dragging) {
        UpdateRadius(x, y);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int /*x*/, int /*y*/)
{
    switch (key) {
    case 27: // ESC
        exit(0);
        break;
    case '1':
        _mode = Rasterization;
        ResetProblem1();
        ResetProblem2();
        std::cout << "Mode: Circle rasterization" << std::endl;
        break;
    case '2':
        _mode = CircleFitting;
        ResetProblem1();
        ResetProblem2();
        std::cout << "Mode: Best-fit circle" << std::endl;
        break;
    case 'g':
    case 'G':
        if (_mode == CircleFitting) {
            std::vector<double> selectedX;
            std::vector<double> selectedY;
            for (int i = 0; i < _grid.Size(); ++i) {
                if (_grid.GetPoint(i).selected) {
                    selectedX.push_back(_grid.GetPoint(i).x);
                    selectedY.push_back(_grid.GetPoint(i).y);
                }
            }
            char message[128] = "";
            CircleFit fit;
            if (CircleFitter::Fit(selectedX, selectedY, fit,
                                  message, sizeof(message))) {
                _fittedCenterX = fit.centerX;
                _fittedCenterY = fit.centerY;
                _fittedRadius = fit.radius;
                _hasFittedResult = true;
                std::cout << "Best-fit circle: center (" << fit.centerX
                          << ", " << fit.centerY << "), radius " << fit.radius
                          << std::endl;
            } else {
                _hasFittedResult = false;
                std::cout << message << std::endl;
            }
        }
        break;
    case 'c':
    case 'C':
        ResetProblem1();
        ResetProblem2();
        break;
    default:
        break;
    }
    refresh();
}

void MyCanvas::InitializeGrid()
{
    _grid.Initialize(static_cast<int>(_width), static_cast<int>(_height));
}

void MyCanvas::ResetProblem1()
{
    _dragging = false;
    _previewRadius = 0.0;
    _rasterRadius = 0.0;
    _innerRadius = 0.0;
    _outerRadius = 0.0;
    _hasRasterResult = false;
    _rasterizedPoints.clear();
    for (int i = 0; i < _grid.Size(); ++i) {
        _grid.GetPoint(i).selected = false;
    }
}

void MyCanvas::ResetProblem2()
{
    _grid.ClearSelection();
    _hasFittedResult = false;
    _fittedCenterX = 0.0;
    _fittedCenterY = 0.0;
    _fittedRadius = 0.0;
}

void MyCanvas::DrawGrid()
{
    for (int i = 0; i < _grid.Size(); ++i) {
        const GridPoint& point = _grid.GetPoint(i);
        if (point.selected) {
            drawPoint(static_cast<GLint>(point.x),
                      static_cast<GLint>(point.y),
                      0, 0, 255);
        } else {
            drawPoint(static_cast<GLint>(point.x),
                      static_cast<GLint>(point.y),
                      127, 127, 127);
        }
    }

    if (_mode == Rasterization) {
        for (std::vector<int>::size_type i = 0; i < _rasterizedPoints.size(); ++i) {
            const GridPoint& point = _grid.GetPoint(_rasterizedPoints[i]);
            drawPoint(static_cast<GLint>(point.x),
                      static_cast<GLint>(point.y),
                      0, 0, 255);
        }
    }
}

int MyCanvas::FindNearestGridPoint(int x, int y) const
{
    const double spacingX = (_grid.Size() > 1)
        ? _grid.GetPoint(1).x - _grid.GetPoint(0).x
        : 10.0;
    return _grid.FindNearest(x, y, spacingX * 0.55);
}

void MyCanvas::UpdateRadius(int x, int y)
{
    const int canvasY = static_cast<int>(_height) - y;
    const double dx = x - _circleCenterX;
    const double dy = canvasY - _circleCenterY;
    _previewRadius = std::sqrt(dx * dx + dy * dy);
    _rasterRadius = _previewRadius;
}

void MyCanvas::RasterizeCircle()
{
    if (_previewRadius <= 0.0) {
        _hasRasterResult = false;
        return;
    }
    double innerRadius = 0.0;
    double outerRadius = 0.0;
    CircleRasterizer::Rasterize(_grid, _circleCenterX, _circleCenterY,
                                _previewRadius, _rasterizedPoints,
                                innerRadius, outerRadius);
    if (_rasterizedPoints.empty()) {
        _hasRasterResult = false;
        std::cout << "No grid points represent this circle." << std::endl;
        return;
    }
    _innerRadius = innerRadius;
    _outerRadius = outerRadius;
    _hasRasterResult = true;
}
