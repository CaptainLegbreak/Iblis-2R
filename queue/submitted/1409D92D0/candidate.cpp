struct Point_1409D92D0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct Polygon_1409D92D0
{
    short nUnknown00;                       // 0x00
    short nPoints;                          // 0x02
    char aUnknown04[4];
    Point_1409D92D0* pPoints;               // 0x08
};

struct Rect_1409D92D0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

// The bounding rectangle of a polygon's points (all zero for an empty polygon).
// 0x00000001409D92D0
void sub_00000001409D92D0(const Polygon_1409D92D0* pPolygon, Rect_1409D92D0* pRect)
{
    if (!pPolygon || !pRect)
        return;

    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
    if (!pPolygon->nPoints)
    {
        nLeft = 0;
        nTop = 0;
        nRight = 0;
        nBottom = 0;
    }
    else
    {
        const Point_1409D92D0* pPoint = pPolygon->pPoints;
        const Point_1409D92D0* pEnd = pPoint + pPolygon->nPoints;
        nRight = pPoint->nX;
        nBottom = pPoint->nY;
        nLeft = nRight;
        nTop = nBottom;
        for (++pPoint; pPoint < pEnd; ++pPoint)
        {
            nLeft = pPoint->nX < nLeft ? pPoint->nX : nLeft;
            nRight = pPoint->nX > nRight ? pPoint->nX : nRight;
            nTop = pPoint->nY < nTop ? pPoint->nY : nTop;
            nBottom = pPoint->nY > nBottom ? pPoint->nY : nBottom;
        }
    }
    pRect->nLeft = nLeft;
    pRect->nRight = nRight;
    pRect->nTop = nTop;
    pRect->nBottom = nBottom;
}
