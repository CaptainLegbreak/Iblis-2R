// Appends a point to the outline: stores the 16.16 coordinates rounded to integers and its on/off flag, then bumps the count.
struct Point_1409F3440
{
    int x;
    int y;
};
struct Outline_1409F3440
{
    short nUnk00;
    short nPoints;                              // 0x02
    Point_1409F3440* pPoints;                   // 0x08
    char* pTags;                                // 0x10
};
struct Builder_1409F3440
{
    char aUnk00[0x28];
    Outline_1409F3440* pOutline;                // 0x28
    char aUnk30[0x2C];
    bool bLoad;                                 // 0x5C
};

// 0x00000001409F3440
void sub_00000001409F3440(Builder_1409F3440* pBuilder, int x, int y, char bOn)
{
    Outline_1409F3440* pOutline = pBuilder->pOutline;
    if (pBuilder->bLoad)
    {
        Point_1409F3440* pPoint = &pOutline->pPoints[pOutline->nPoints];
        char* pTag = &pOutline->pTags[pOutline->nPoints];
        pPoint->x = (x - (int)((unsigned)x >> 31) + 0x8000) >> 16;
        pPoint->y = (y - (int)((unsigned)y >> 31) + 0x8000) >> 16;
        *pTag = bOn ? 1 : 2;
    }
    pOutline->nPoints++;
}
