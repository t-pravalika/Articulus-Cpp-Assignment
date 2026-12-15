#include "MyCanvas.h"
#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

static void DrawText(float x, float y, const char* text)
{
    glColor3ub(55, 55, 55);
    glRasterPos2f(x, y);
    for (const char* character = text; *character != '\0'; ++character)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *character);
}

MyCanvas::MyCanvas()
: _mode(1)
, _dragging(false)
, _centerX(0.0f)
, _centerY(0.0f)
, _radius(0.0f)
, _previewRadius(0.0f)
, _innerRadius(0.0f)
, _outerRadius(0.0f)
, _rasterComplete(false)
, _fitComplete(false)
{
    _fittedCircle.centerX = 0.0f;
    _fittedCircle.centerY = 0.0f;
    _fittedCircle.radius = 0.0f;
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::clearAll()
{
    _grid.clearSelection();
    _fitComplete = false;
    resetRasterization();
}

void MyCanvas::resetRasterization()
{
    _dragging = false;
    _radius = 0.0f;
    _previewRadius = 0.0f;
    _innerRadius = 0.0f;
    _outerRadius = 0.0f;
    _rasterComplete = false;
}

void MyCanvas::rasterizeCircle()
{
    const RasterizedCircle result = CircleRasterizer::rasterize(
        _grid, _centerX, _centerY, _radius);
    _innerRadius = result.innerRadius;
    _outerRadius = result.outerRadius;
    _rasterComplete = result.hasSelection;
}

void MyCanvas::display()
{
    clear();

    if (_grid.spacing <= 0.0f)
        _grid.initialize(static_cast<int>(_width), static_cast<int>(_height));

    for (int i = 0; i < GridModel::PointCount; ++i) {
        const GridPoint& point = _grid.points[i];
        if (point.selected)
            drawPoint(static_cast<GLint>(point.x), static_cast<GLint>(point.y),
                      30, 100, 220);
        else
            drawPoint(static_cast<GLint>(point.x), static_cast<GLint>(point.y),
                      127, 127, 127);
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
            drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                       static_cast<GLuint>(_innerRadius), 220, 30, 30);
            drawCircle(static_cast<GLint>(_centerX), static_cast<GLint>(_centerY),
                       static_cast<GLuint>(_outerRadius), 220, 30, 30);
            glLineWidth(1.3f);
        }
    }
    else if (_fitComplete) {
        glLineWidth(3.0f);
        drawCircle(static_cast<GLint>(_fittedCircle.centerX),
                   static_cast<GLint>(_fittedCircle.centerY),
                   static_cast<GLuint>(_fittedCircle.radius),
                   30, 100, 220);
        glLineWidth(1.3f);
    }

    if (_mode == 1)
        DrawText(8.0f, 10.0f,
                 "1: Rasterize  - Drag left mouse  - 2: Select points");
    else
        DrawText(8.0f, 10.0f,
                 "2: Select points  - Click to toggle  - G: Fit  - C: Clear");

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    if (_mode == 1) {
        if (state == GLUT_DOWN) {
            clearAll();
            _centerX = static_cast<float>(x);
            _centerY = static_cast<float>(_height - y);
            _previewRadius = 0.0f;
            _dragging = true;
        }
        else if (state == GLUT_UP && _dragging) {
            const float dx = static_cast<float>(x) - _centerX;
            const float dy = static_cast<float>(_height - y) - _centerY;
            _radius = std::sqrt(dx * dx + dy * dy);
            _previewRadius = _radius;
            _dragging = false;

            rasterizeCircle();
        }
    }
    else if (state == GLUT_DOWN) {
        _grid.toggleNearest(static_cast<float>(x), static_cast<float>(_height - y),
                            _grid.spacing * 0.55f);
        _fitComplete = false;
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_mode == 1 && _dragging) {
        const float dx = static_cast<float>(x) - _centerX;
        const float dy = static_cast<float>(_height - y) - _centerY;
        _previewRadius = std::sqrt(dx * dx + dy * dy);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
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
        std::cout << "Mode 1: circle rasterization" << std::endl;
        break;

    case '2':
        _mode = 2;
        clearAll();
        std::cout << "Mode 2: best-fit circle" << std::endl;
        break;

    case 'g':
    case 'G':
        if (_mode == 2) {
            std::vector<GridPoint> selected;
            selected.reserve(GridModel::PointCount);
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
                std::cout << "Fitted circle: center=(" << _fittedCircle.centerX
                          << ", " << _fittedCircle.centerY << "), radius="
                          << _fittedCircle.radius << std::endl;
            }
            else {
                _fitComplete = false;
                std::cout << "Unable to fit a stable circle: insufficient, repeated, "
                             "collinear, or numerically unstable points." << std::endl;
            }
        }
        break;

    case 'c':
    case 'C':
        clearAll();
        std::cout << "Grid cleared." << std::endl;
        break;

    default:
        break;
    }

    refresh();
}
