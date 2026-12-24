// Makes room for one more point in the glyph loader, then adds an on-curve point (16.16 coordinates shifted to
// 26.6) when points are being loaded, and counts it.
struct Unk1409F3410Buffer
{
    char unk0x00[0x08];
    unsigned int nCapacity;                 // 0x08
    char unk0x0C[0x1A - 0x0C];
    short nOffset;                          // 0x1A
    char unk0x1C[0x62 - 0x1C];
    short nUsed;                            // 0x62
};

int sub_0000000140962F80(Unk1409F3410Buffer* pBuffer, int nCount, int nFlags);   // 0x0000000140962F80

struct Point_0000000140980D60
{
    int x;
    int y;
};

struct Outline_0000000140980D60
{
    short nContours;                        // 0x00
    short nPoints;                          // 0x02
    Point_0000000140980D60* pPoints;        // 0x08
    char* pTags;                            // 0x10
};

struct Builder_0000000140980D60
{
    char aUnk00[0x18];
    Unk1409F3410Buffer* pBuffer;            // 0x18
    char aUnk20[0x08];
    Outline_0000000140980D60* pOutline;     // 0x28
    char aUnk30[0x29];
    bool bLoad;                             // 0x59
};

// 0x0000000140980D60
int sub_0000000140980D60(Builder_0000000140980D60* pBuilder, int x, int y)
{
    Unk1409F3410Buffer* pBuffer = pBuilder->pBuffer;
    int nError = (unsigned int)(pBuffer->nUsed + pBuffer->nOffset + 1) <= pBuffer->nCapacity
        ? 0 : sub_0000000140962F80(pBuffer, 1, 0);
    if (!nError)
    {
        Outline_0000000140980D60* pOutline = pBuilder->pOutline;
        if (pBuilder->bLoad)
        {
            Point_0000000140980D60* pPoint = pOutline->pPoints + pOutline->nPoints;
            char* pTag = pOutline->pTags + pOutline->nPoints;
            pPoint->x = x >> 10;
            pPoint->y = y >> 10;
            *pTag = 1;
        }
        pOutline->nPoints++;
    }
    return nError;
}
