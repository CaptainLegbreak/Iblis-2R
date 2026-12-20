// previous contour at the last point, then counts the new one; with no outline, returns the bad file format error.
struct Unk1409F3410Buffer
{
    char unk0x00[0x08];
    unsigned int nCapacity;                 // 0x08
    unsigned int nContourCapacity;          // 0x0C
    char unk0x10[0x18 - 0x10];
    short nBaseContours;                    // 0x18
    short nOffset;                          // 0x1A
    char unk0x1C[0x60 - 0x1C];
    short nContours;                        // 0x60
    short nUsed;                            // 0x62
};

int sub_00000001409D5B90(Unk1409F3410Buffer* pBuffer, int nCount, int nFlags);   // 0x00000001409D5B90

struct Outline_00000001409F3560
{
    short nContours;                        // 0x00
    short nPoints;                          // 0x02
    void* pPoints;                          // 0x08
    char* pTags;                            // 0x10
    short* pContours;                       // 0x18
};

struct Builder_00000001409F3560
{
    char aUnk00[0x18];
    Unk1409F3410Buffer* pBuffer;            // 0x18
    char aUnk20[0x08];
    Outline_00000001409F3560* pOutline;     // 0x28
    char aUnk30[0x2C];
    bool bLoad;                             // 0x5C
};

struct Vector_1409F34B0
{
    int x;
    int y;
};

// Adds one point to the builder's outline after making room for it: with points being loaded, stores the rounded
// coordinates and marks the point on the curve; counts it either way.
// 0x00000001409F34B0
int sub_00000001409F34B0(Builder_00000001409F3560* pBuilder, int x, int y)
{
    Unk1409F3410Buffer* pBuffer = pBuilder->pBuffer;
    int nError = (unsigned int)(1 + pBuffer->nUsed + pBuffer->nOffset) <= pBuffer->nCapacity
        ? 0 : sub_00000001409D5B90(pBuffer, 1, 0);
    if (!nError)
    {
        Outline_00000001409F3560* pOutline = pBuilder->pOutline;
        if (pBuilder->bLoad)
        {
            Vector_1409F34B0* pPoint = static_cast<Vector_1409F34B0*>(pOutline->pPoints) + pOutline->nPoints;
            char* pTag = pOutline->pTags + pOutline->nPoints;
            pPoint->x = (x + 0x8000 - (x < 0)) >> 16;
            pPoint->y = (y + 0x8000 - (y < 0)) >> 16;
            *pTag = 1;
        }
        pOutline->nPoints++;
    }
    return nError;
}
