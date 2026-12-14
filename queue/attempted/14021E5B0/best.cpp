struct Point_14021E5B0
{
    int nX;
    int nY;
};

struct Object_14021E5B0
{
    char pad000[0x5DC];
    int nExtraX;        // 0x5DC
    int nExtraY;        // 0x5E0
    int nOffsetX;       // 0x5E4
    int nOffsetY;       // 0x5E8
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918
bool sub_00000001400A3BB0(void* pTable, unsigned long long nHash);   // 0x00000001400A3BB0
void sub_00000001401F3DB0(Object_14021E5B0* pThis, Point_14021E5B0* pPoint);   // 0x00000001401F3DB0

// Converts the point by the object's offset, plus the extra offset when the flag is set.
// 0x000000014021E5B0
Point_14021E5B0* sub_000000014021E5B0(Object_14021E5B0* pThis, Point_14021E5B0* pPoint)
{
    sub_00000001401F3DB0(pThis, pPoint);
    Point_14021E5B0 tResult;
    tResult.nX = pPoint->nX + pThis->nOffsetX;
    tResult.nY = pThis->nOffsetY + pPoint->nY;
    if (sub_00000001400A3BB0(g_0000000141EF6918, 0xF2D7CF8E9CC08212ull))
    {
        tResult.nX += pThis->nExtraX;
        tResult.nY += pThis->nExtraY;
    }
    *pPoint = tResult;
    return pPoint;
}
