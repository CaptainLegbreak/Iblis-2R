// 0x0000000140DD4CE0  adds this object's memory to a size counter: its own block, a frame-sized buffer when one was
// allocated here (not borrowed), whatever its callback adds, and a 64K-per-row block for a position outside the
// owner's ranges; returns 0
struct Counter_140D95FF0;
void sub_0000000140DB6C40(void* pCounter, int nUnused, int nAlign, int nSize);   // 0x0000000140DB6C40

struct Range_140DD4CE0
{
    unsigned long long nStart;      // 0x00
    unsigned long long nEnd;        // 0x08
};

struct Owner_140DD4CE0
{
    char pad000[0x7D0];
    int nWidth;                     // 0x7D0
    int nHeight;                    // 0x7D4
    char pad7D8[0x1C];
    int nScale;                     // 0x7F4
    char pad7F8[0x9750 - 0x7F8];
    int nRanges;                    // 0x9750
    char pad9754[4];
    Range_140DD4CE0* pRanges;       // 0x9758
};

__forceinline int GetMaxSide(const Owner_140DD4CE0* pOwner)
{
    return pOwner->nHeight < pOwner->nWidth ? pOwner->nWidth : pOwner->nHeight;
}

typedef void (*MeasureFn_140DD4CE0)(void* pState, Counter_140D95FF0* pCounter);

struct Object_140DD4CE0
{
    char pad000[0x28];
    Owner_140DD4CE0* pOwner;        // 0x28
    char pad030[8];
    char tState[0x58];              // 0x38
    void* pBorrowed;                // 0x90
    void* pBuffer;                  // 0x98
    char pad0A0[0xC0];
    int nSize;                      // 0x160
    char pad164[0x2C];
    MeasureFn_140DD4CE0 pfnMeasure; // 0x190
    char pad198[0x38];
    unsigned long long nPosition;   // 0x1D0
};

// 0x0000000140DD4CE0
int sub_0000000140DD4CE0(Object_140DD4CE0* pObject, Counter_140D95FF0* pCounter)
{
    sub_0000000140DB6C40(pCounter, 0, 0x4000, pObject->nSize);
    if (pObject->pBuffer && !pObject->pBorrowed)
    {
        Owner_140DD4CE0* pOwner = pObject->pOwner;
        sub_0000000140DB6C40(pCounter, 0, 0x4000, GetMaxSide(pOwner) * pOwner->nScale * 4 + 0x10);
    }
    if (pObject->pfnMeasure)
        pObject->pfnMeasure(pObject->tState, pCounter);
    unsigned long long nPosition = pObject->nPosition;
    if (nPosition)
    {
        int nMax = GetMaxSide(pObject->pOwner);
        Range_140DD4CE0* pRanges = pObject->pOwner->pRanges;
        if (!pRanges || pRanges[0].nEnd > nPosition || nPosition > pRanges[pObject->pOwner->nRanges - 1].nEnd)
            sub_0000000140DB6C40(pCounter, 0, 0x4000, nMax << 16);
    }
    return 0;
}
