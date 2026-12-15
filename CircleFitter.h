#ifndef CircleFitter_h
#define CircleFitter_h

#include <vector>

struct GridPoint;

struct FittedCircle
{
    float centerX;
    float centerY;
    float radius;
};

class CircleFitter
{
public:
    static bool fit(const std::vector<GridPoint>& points, FittedCircle& result);

private:
    static bool solveLinearSystem(double matrix[3][4]);
};

#endif // CircleFitter_h
