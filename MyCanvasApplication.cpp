#include "MyCanvasApplication.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

MyCanvasApplication::MyCanvasApplication()
: _mode(1), _dragging(false), _centerX(0), _centerY(0), _radius(0),
  _previewRadius(0), _innerRadius(0), _outerRadius(0), _rasterComplete(false),
  _fitComplete(false)
{
    _fittedCircle.centerX = 0.0f;
    _fittedCircle.centerY = 0.0f;
    _fittedCircle.radius = 0.0f;
}

void MyCanvasApplication::clearAll()
{
    _grid.clearSelection();
    _fitComplete = false;
    resetRasterization();
}

void MyCanvasApplication::resetRasterization()
{
    _dragging = false;
    _radius = 0.0f;
    _previewRadius = 0.0f;
    _innerRadius = 0.0f;
    _outerRadius = 0.0f;
    _rasterComplete = false;
    _grid.clearSelection();
}

void MyCanvasApplication::rasterizeCircle()
{
    _grid.clearSelection();
    _innerRadius = std::numeric_limits<float>::max();
    _outerRadius = 0.0f;

    if (_radius <= 1.0e-4f) {
        _rasterComplete = false;
        return;
    }

    // Select grid points within 58% of grid spacing of the ideal circumference.
    const float tolerance = _grid.spacing * 0.58f;
    for (int i = 0; i < GridModel::PointCount; ++i) {
        const float dx = _grid.points[i].x - _centerX;
        const float dy = _grid.points[i].y - _centerY;
        const float distance = std::sqrt(dx * dx + dy * dy);
        if (std::fabs(distance - _radius) <= tolerance) {
            _grid.points[i].selected = true;
            _innerRadius = std::min(_innerRadius, distance);
            _outerRadius = std::max(_outerRadius, distance);
        }
    }

    // Safe fallback for a circle that falls between grid points.
    if (_outerRadius <= 0.0f) {
        int nearest = -1;
        float nearestError = std::numeric_limits<float>::max();
        for (int i = 0; i < GridModel::PointCount; ++i) {
            const float dx = _grid.points[i].x - _centerX;
            const float dy = _grid.points[i].y - _centerY;
            const float distance = std::sqrt(dx * dx + dy * dy);
            const float error = std::fabs(distance - _radius);
            if (error < nearestError) {
                nearestError = error;
                nearest = i;
            }
        }
        if (nearest >= 0) {
            _grid.points[nearest].selected = true;
            const float dx = _grid.points[nearest].x - _centerX;
            const float dy = _grid.points[nearest].y - _centerY;
            const float distance = std::sqrt(dx * dx + dy * dy);
            _innerRadius = distance;
            _outerRadius = distance;
        }
    }

    _rasterComplete = _outerRadius > 0.0f;
}

void MyCanvasApplication::display()
{
    clear();
    if (_grid.spacing <= 0.0f)
        _grid.initialize(static_cast<int>(_width), static_cast<int>(_height));

    for (int i = 0; i < GridModel::PointCount; ++i) {
        const GridPoint& point = _grid.points[i];
        if (point.selected)
            drawPoint(static_cast<GLint>(point.x), static_cast<GLint>(point.y), 30, 100, 220);
        else
            drawPoint(static_cast<GLint>(point.x), static_cast<GLint>(point.y), 127, 127, 127);
    }

    if (_mode == 1) {
        if (_dragging) {
            glLineWidth(2.0f);
            drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                       static_cast<GLuint>(_previewRadius), 30, 100, 220);
            glLineWidth(1.3f);
        }
        else if (_rasterComplete) {
            glLineWidth(3.0f);
            drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                       static_cast<GLuint>(_radius), 30, 100, 220);
            glLineWidth(1.0f);
            if (_innerRadius > 0.0f)
                drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                           static_cast<GLuint>(_innerRadius), 220, 30, 30);
            if (_outerRadius > 0.0f)
                drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                           static_cast<GLuint>(_outerRadius), 220, 30, 30);
            glLineWidth(1.3f);
        }
    }
    else if (_fitComplete) {
        glLineWidth(3.0f);
        drawCircle(static_cast<GLint>(_fittedCircle.centerX),
                   static_cast<GLint>(_fittedCircle.centerY),
                   static_cast<GLuint>(_fittedCircle.radius), 30, 100, 220);
        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvasApplication::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    const float canvasY = static_cast<float>(_height) - y;
    if (_mode == 1) {
        if (state == GLUT_DOWN) {
            resetRasterization();
            _centerX = static_cast<float>(x);
            _centerY = canvasY;
            _previewRadius = 0.0f;
            _dragging = true;
        }
        else if (state == GLUT_UP && _dragging) {
            const float dx = static_cast<float>(x) - _centerX;
            const float dy = canvasY - _centerY;
            _radius = std::sqrt(dx * dx + dy * dy);
            _previewRadius = _radius;
            _dragging = false;
            rasterizeCircle();
        }
    }
    else if (state == GLUT_DOWN) {
        _grid.toggleNearest(static_cast<float>(x), canvasY, _grid.spacing * 0.55f);
        _fitComplete = false;
    }
    refresh();
}

void MyCanvasApplication::onMouseMotion(int x, int y)
{
    if (_mode == 1 && _dragging) {
        const float canvasY = static_cast<float>(_height) - y;
        const float dx = static_cast<float>(x) - _centerX;
        const float dy = canvasY - _centerY;
        _previewRadius = std::sqrt(dx * dx + dy * dy);
        refresh();
    }
}

void MyCanvasApplication::onKeyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;
    switch (key) {
    case 27:
        exit(0);
        break;
    case '1':
        _mode = 1;
        clearAll();
        std::cout << "Circle rasterization mode (Problem 1)" << std::endl;
        break;
    case '2':
        _mode = 2;
        clearAll();
        std::cout << "Best-fit circle mode (Problem 2)" << std::endl;
        break;
    case 'g':
    case 'G':
        if (_mode == 2) {
            std::vector<GridPoint> selected;
            for (int i = 0; i < GridModel::PointCount; ++i) {
                if (_grid.points[i].selected)
                    selected.push_back(_grid.points[i]);
            }
            if (selected.size() < 3) {
                _fitComplete = false;
                std::cout << "Best-fit circle requires at least 3 points." << std::endl;
            }
            else if (CircleFitter::fit(selected, _fittedCircle)) {
                _fitComplete = true;
                std::cout << "Fitted circle: center=(" << _fittedCircle.centerX << ", "
                          << _fittedCircle.centerY << "), radius=" << _fittedCircle.radius << std::endl;
            }
            else {
                _fitComplete = false;
                std::cout << "Unable to fit a stable circle (check repeated or collinear points)." << std::endl;
            }
        }
        break;
    case 'c':
    case 'C':
        clearAll();
        std::cout << "Grid cleared." << std::endl;
        break;
    }
    refresh();
}
