#include "CircleRasterizer.h"
#include "GeometryUtils.h"
#include <algorithm>
#include <cmath>
#include <limits>

RasterizedCircle CircleRasterizer::rasterize(GridModel& grid, float centerX,
                                              float centerY, float radius)
{
    RasterizedCircle result = {0.0f, 0.0f, false};
    grid.clearSelection();

    if (radius <= 1.0e-4f)
        return result;

    const float tolerance = grid.spacing * 0.58f;
    float innerRadius = std::numeric_limits<float>::max();
    float outerRadius = 0.0f;
    bool selectedAny = false;

    // Select all points within radial tolerance and track the inner/outer bounds.
    for (int i = 0; i < GridModel::PointCount; ++i) {
        const float distance = Distance(centerX, centerY,
                                        grid.points[i].x, grid.points[i].y);
        if (std::fabs(distance - radius) <= tolerance) {
            grid.points[i].selected = true;
            selectedAny = true;
            innerRadius = std::min(innerRadius, distance);
            outerRadius = std::max(outerRadius, distance);
        }
    }

    if (!selectedAny) {
        int nearestIndex = -1;
        float nearestError = std::numeric_limits<float>::max();
        for (int i = 0; i < GridModel::PointCount; ++i) {
            const float distance = Distance(centerX, centerY,
                                            grid.points[i].x, grid.points[i].y);
            const float error = std::fabs(distance - radius);
            if (error < nearestError) {
                nearestError = error;
                nearestIndex = i;
            }
        }
        if (nearestIndex >= 0) {
            grid.points[nearestIndex].selected = true;
            const float distance = Distance(centerX, centerY,
                                            grid.points[nearestIndex].x,
                                            grid.points[nearestIndex].y);
            innerRadius = distance;
            outerRadius = distance;
            selectedAny = true;
        }
    }

    if (selectedAny) {
        result.innerRadius = innerRadius;
        result.outerRadius = outerRadius;
        result.hasSelection = true;
    }

    return result;
}
