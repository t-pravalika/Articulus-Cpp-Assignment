#ifndef MyCanvasApplication_h
#define MyCanvasApplication_h

#include "Canvas.h"
#include "GridModel.h"
#include "CircleFitter.h"
#include <vector>

class MyCanvasApplication : public Canvas
{
public:
    MyCanvasApplication();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    void clearAll();
    void resetRasterization();
    void rasterizeCircle();

    GridModel _grid;
    int _mode;
    bool _dragging;
    float _centerX;
    float _centerY;
    float _radius;
    float _previewRadius;
    float _innerRadius;
    float _outerRadius;
    bool _rasterComplete;
    FittedCircle _fittedCircle;
    bool _fitComplete;
};

#endif
