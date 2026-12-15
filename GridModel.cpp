#include "GridModel.h"
#include <cmath>

GridPoint::GridPoint()
: x(0.0f)
, y(0.0f)
, selected(false)
{
}

GridModel::GridModel()
: spacing(0.0f)
{
}

void GridModel::initialize(int canvasWidth, int canvasHeight)
{
    const float margin = 35.0f;
    const float usableWidth = static_cast<float>(canvasWidth) - 2.0f * margin;
    const float usableHeight = static_cast<float>(canvasHeight) - 2.0f * margin;
    spacing = usableWidth / static_cast<float>(ColumnCount - 1);

    // Use the smaller usable dimension so the grid remains square.
    const float squareSpacing = usableHeight / static_cast<float>(RowCount - 1);
    if (squareSpacing < spacing)
        spacing = squareSpacing;

    const float left = (static_cast<float>(canvasWidth) - spacing * (ColumnCount - 1)) * 0.5f;
    const float top = (static_cast<float>(canvasHeight) - spacing * (RowCount - 1)) * 0.5f;

    for (int row = 0; row < RowCount; ++row) {
        for (int column = 0; column < ColumnCount; ++column) {
            GridPoint& point = points[row * ColumnCount + column];
            point.x = left + column * spacing;
            point.y = top + row * spacing;
            point.selected = false;
        }
    }
}

void GridModel::clearSelection()
{
    for (int i = 0; i < PointCount; ++i)
        points[i].selected = false;
}

int GridModel::nearestIndex(float canvasX, float canvasY, float& distanceSquared) const
{
    int nearest = -1;
    distanceSquared = 1.0e20f;
    for (int i = 0; i < PointCount; ++i) {
        const float dx = points[i].x - canvasX;
        const float dy = points[i].y - canvasY;
        const float candidate = dx * dx + dy * dy;
        if (candidate < distanceSquared) {
            distanceSquared = candidate;
            nearest = i;
        }
    }
    return nearest;
}

void GridModel::toggleNearest(float canvasX, float canvasY, float threshold)
{
    float distanceSquared = 0.0f;
    const int index = nearestIndex(canvasX, canvasY, distanceSquared);
    if (index >= 0 && distanceSquared <= threshold * threshold)
        points[index].selected = !points[index].selected;
}
