// Adds a contour to the builder's outline: with points being loaded, makes room for one more contour, closes the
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

// 0x00000001409F3560
int sub_00000001409F3560(Builder_00000001409F3560* pBuilder)
{
    Outline_00000001409F3560* pOutline = pBuilder->pOutline;
    if (!pOutline)
        return 3;
    if (!pBuilder->bLoad)
    {
        pOutline->nContours++;
        return 0;
    }
    Unk1409F3410Buffer* pBuffer = pBuilder->pBuffer;
    int nError = (unsigned int)(pBuffer->nBaseContours + pBuffer->nContours + 1) <= pBuffer->nContourCapacity
        ? 0 : sub_00000001409D5B90(pBuffer, 0, 1);
    if (!nError)
    {
        if (pOutline->nContours > 0)
            pOutline->pContours[pOutline->nContours - 1] = (short)(pOutline->nPoints - 1);
        pOutline->nContours++;
    }
    return nError;
}
