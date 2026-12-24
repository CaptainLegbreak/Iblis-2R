// Appends a point to the outline: stores the 16.16 coordinates rounded to integers and its on/off flag, then bumps the count.
struct Point_140980830
{
    int x;
    int y;
};
struct Outline_140980830
{
    short nUnk00;
    short nPoints;                              // 0x02
    Point_140980830* pPoints;                   // 0x08
    char* pTags;                                // 0x10
};
struct Builder_140980830
{
    char aUnk00[0x28];
    Outline_140980830* pOutline;                // 0x28
    char aUnk30[0x2C];
    bool bLoad;                                 // 0x5C
};

// 0x0000000140980830
void sub_0000000140980830(Builder_140980830* pBuilder, int x, int y, char bOn)
{
    Outline_140980830* pOutline = pBuilder->pOutline;
    if (pBuilder->bLoad)
    {
        Point_140980830* pPoint = &pOutline->pPoints[pOutline->nPoints];
        char* pTag = &pOutline->pTags[pOutline->nPoints];
        pPoint->x = (x - (int)((unsigned)x >> 31) + 0x8000) >> 16;
        pPoint->y = (y - (int)((unsigned)y >> 31) + 0x8000) >> 16;
        *pTag = bOn ? 1 : 2;
    }
    pOutline->nPoints++;
}
