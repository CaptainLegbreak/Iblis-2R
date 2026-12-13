struct Point_1400837D0
{
    int nX;     // 0x00
    int nY;     // 0x04
};

struct Rect_1400837D0
{
    unsigned char pad00[0x14];
    Point_1400837D0 tPoint;     // 0x14
    unsigned char pad1C[0x24];
};

struct Info_1400837D0
{
    unsigned char pad00[0x30];
    unsigned char nFlags;           // 0x30
    unsigned char pad31[0x47];
    Rect_1400837D0 tRect;           // 0x78
};

struct Source_1400837D0
{
    int nKind;                      // 0x00
    unsigned char pad04[0x0C];
    Info_1400837D0* pInfo;          // 0x10
};

void sub_0000000140083210(void* pContext, Point_1400837D0* pOut, Source_1400837D0* pSource);   // 0x0000000140083210

// Takes the base position, then the record's position when the source carries one.
// 0x00000001400837D0
Point_1400837D0* sub_00000001400837D0(void* pContext, Point_1400837D0* pOut, Source_1400837D0* pSource)
{
    sub_0000000140083210(pContext, pOut, pSource);
    if (pSource && pSource->nKind == 1 && pSource->pInfo && (pSource->pInfo->nFlags & 4))
    {
        Rect_1400837D0 tRect = pSource->pInfo->tRect;
        *pOut = tRect.tPoint;
    }
    return pOut;
}
