#include "CircleFitter.h"
#include "GridModel.h"
#include <cmath>
#include <limits>

bool CircleFitter::solveLinearSystem(double matrix[3][4])
{
    for (int column = 0; column < 3; ++column) {
        int pivot = column;
        for (int row = column + 1; row < 3; ++row) {
            if (std::fabs(matrix[row][column]) > std::fabs(matrix[pivot][column]))
                pivot = row;
        }

        const double scale = std::fabs(matrix[pivot][column]);
        if (scale < 1.0e-10)
            return false;

        if (pivot != column) {
            for (int k = column; k < 4; ++k) {
                const double temporary = matrix[column][k];
                matrix[column][k] = matrix[pivot][k];
                matrix[pivot][k] = temporary;
            }
        }

        const double pivotValue = matrix[column][column];
        for (int k = column; k < 4; ++k)
            matrix[column][k] /= pivotValue;

        for (int row = 0; row < 3; ++row) {
            if (row == column)
                continue;
            const double factor = matrix[row][column];
            for (int k = column; k < 4; ++k)
                matrix[row][k] -= factor * matrix[column][k];
        }
    }
    return true;
}

bool CircleFitter::fit(const std::vector<GridPoint>& points, FittedCircle& result)
{
    result.centerX = 0.0f;
    result.centerY = 0.0f;
    result.radius = 0.0f;

    if (points.size() < 3)
        return false;

    for (std::size_t i = 0; i < points.size(); ++i) {
        for (std::size_t j = i + 1; j < points.size(); ++j) {
            const double dx = points[i].x - points[j].x;
            const double dy = points[i].y - points[j].y;
            if (std::sqrt(dx * dx + dy * dy) < 1.0e-4)
                return false;
        }
    }

    double maxArea = 0.0;
    for (std::size_t i = 0; i < points.size(); ++i) {
        for (std::size_t j = i + 1; j < points.size(); ++j) {
            for (std::size_t k = j + 1; k < points.size(); ++k) {
                const double abx = points[j].x - points[i].x;
                const double aby = points[j].y - points[i].y;
                const double acx = points[k].x - points[i].x;
                const double acy = points[k].y - points[i].y;
                const double area = std::fabs(abx * acy - aby * acx);
                if (area > maxArea)
                    maxArea = area;
            }
        }
    }
    if (maxArea < 1.0e-5)
        return false;

    double meanX = 0.0;
    double meanY = 0.0;
    for (std::size_t i = 0; i < points.size(); ++i) {
        meanX += points[i].x;
        meanY += points[i].y;
    }
    meanX /= static_cast<double>(points.size());
    meanY /= static_cast<double>(points.size());

    double sumUU = 0.0, sumUV = 0.0, sumVV = 0.0;
    double sumU = 0.0, sumV = 0.0, sumU2 = 0.0, sumV2 = 0.0;
    double sumQ = 0.0;

    for (std::size_t i = 0; i < points.size(); ++i) {
        const double u = points[i].x - meanX;
        const double v = points[i].y - meanY;
        const double u2 = u * u;
        const double v2 = v * v;
        const double uv = u * v;
        const double q = u2 + v2;
        sumUU += u2;
        sumUV += uv;
        sumVV += v2;
        sumU += u;
        sumV += v;
        sumU2 += u * q;
        sumV2 += v * q;
        sumQ += q;
    }

    // Solve sum(u,u/v) normal equations for A, B, C.
    double matrix[3][4];
    matrix[0][0] = sumUU; matrix[0][1] = sumUV; matrix[0][2] = sumU; matrix[0][3] = -sumU2;
    matrix[1][0] = sumUV; matrix[1][1] = sumVV; matrix[1][2] = sumV; matrix[1][3] = -sumV2;
    matrix[2][0] = sumU;  matrix[2][1] = sumV;  matrix[2][2] = static_cast<double>(points.size()); matrix[2][3] = -sumQ;

    if (!solveLinearSystem(matrix))
        return false;

    const double coefficientA = matrix[0][3];
    const double coefficientB = matrix[1][3];
    const double coefficientC = matrix[2][3];

    const double centerX = meanX - coefficientA * 0.5;
    const double centerY = meanY - coefficientB * 0.5;
    const double radiusSquared = coefficientA * coefficientA * 0.25
                               + coefficientB * coefficientB * 0.25
                               - coefficientC;

    if (!std::isfinite(centerX) || !std::isfinite(centerY) || !std::isfinite(radiusSquared) || radiusSquared <= 0.0)
        return false;

    result.centerX = static_cast<float>(centerX);
    result.centerY = static_cast<float>(centerY);
    result.radius = static_cast<float>(std::sqrt(radiusSquared));
    if (result.radius < 1.0e-4f)
        return false;
    return true;
}
