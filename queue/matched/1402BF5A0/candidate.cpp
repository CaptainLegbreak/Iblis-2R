// iblis: std:c++17
#include "D2Assert.h"
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void* Entry_1400E8D90;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1400E8D90
{
    Entry_1400E8D90* pFirst;                        // 0x00
    Entry_1400E8D90* pAssign;                       // 0x08
    Entry_1400E8D90* pLast;                         // 0x10
};

inline void FillN(Entry_1400E8D90* p, long long n)
{
    for (; n > 0; --n, ++p)
        *p = nullptr;
}
inline void Fill(Entry_1400E8D90* pFirst, Entry_1400E8D90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = nullptr;
}

struct Vector_1400E8D90
{
    Entry_1400E8D90* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

     Gap_1400E8D90 InsertGap(Entry_1400E8D90* pPosition, unsigned long long n);   // 0x00000001400E8D90

    Entry_1400E8D90* begin() { return pData; }
    Entry_1400E8D90* end() { return pData + nSize; }
    __forceinline void Erase(Entry_1400E8D90* pFirst, Entry_1400E8D90* pLast)
    {
        if (pFirst == pLast)
            return;
        const unsigned long long nCount = end() - pLast;
        memcpy(pFirst, pLast, nCount * sizeof(Entry_1400E8D90));
        nSize = pFirst + nCount - pData;
    }
    __forceinline void Insert(Entry_1400E8D90* pPosition, unsigned long long n)
    {
        const Gap_1400E8D90 tGap = InsertGap(pPosition, n);
        Entry_1400E8D90* pAssign = tGap.pAssign;
        FillN(tGap.pFirst, pAssign - tGap.pFirst);
        Fill(pAssign, tGap.pLast);
    }
    __forceinline void Resize(unsigned long long n)
    {
        if (n < nSize)
            Erase(pData + n, end());
        else if (n > nSize)
            Insert(end(), n - nSize);
    }
};

struct DataTables_1402BF5A0
{
    char unk0x000[0x108];
    int nActs;                              // 0x108
};
struct D2DataTablesSlotStrc
{
    DataTables_1402BF5A0* pDataTables;      // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern int g_0000000141DEE970;   // 0x0000000141DEE970

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x190 - 0x107];
    Vector_1400E8D90 t190;                  // 0x190
    char unk0x1A8[8];
    Vector_1400E8D90 t1B0;                  // 0x1B0
};

inline int DATATBLS_GetActCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nActs;
}

// Gives a game a place for each act of its version in its two lists.
// 0x00000001402BF5A0
void sub_00000001402BF5A0(D2GameStrc* pGame)
{
    const int nActs = DATATBLS_GetActCount(pGame->nVersion);
    pGame->t190.Resize(nActs);
    pGame->t1B0.Resize(nActs);
    if (g_0000000141DEE970 > nActs - 1)
        g_0000000141DEE970 = nActs - 1;
}
