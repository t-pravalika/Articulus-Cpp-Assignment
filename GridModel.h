#ifndef GridModel_h
#define GridModel_h

struct GridPoint
{
    GridPoint();
    float x;
    float y;
    bool selected;
};

class GridModel
{
public:
    static const int ColumnCount = 20;
    static const int RowCount = 20;
    static const int PointCount = ColumnCount * RowCount;

    GridModel();
    void initialize(int canvasWidth, int canvasHeight);
    void clearSelection();
    void toggleNearest(float canvasX, float canvasY, float threshold);

    GridPoint points[PointCount];
    float spacing;

private:
    int nearestIndex(float canvasX, float canvasY, float& distanceSquared) const;
};

#endif // GridModel_h
