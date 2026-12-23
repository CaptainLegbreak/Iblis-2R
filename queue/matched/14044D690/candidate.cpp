#include "D2Assert.h"
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct D2UnitStrc
{
    char unk0x00[0x88];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    unsigned long long nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D8[0x60];
    unsigned int* pStateMask0x338;          // 0x338
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

extern const int g_aLowestBit[256];   // 0x0000000141754910
extern const int g_dwBitMasks[32];   // 0x000000014165ABB0
struct List;
struct Entry_140254A60;
struct Unit_140254A60;
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
int sub_000000014029D720(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x000000014029D720
// iblis: differs the image tests eax after this call, so the result is an int, not a pointer

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline unsigned int* STATLIST_GetStateBits(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->dwFlags >= 0)
        return nullptr;
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30);
}

// The number of the lowest set bit, -1 for none.
__forceinline int BITS_GetLowestSetBit(unsigned int nValue)
{
    if (nValue)
    {
        if (static_cast<unsigned char>(nValue))
            return g_aLowestBit[static_cast<unsigned char>(nValue)];
        if (static_cast<unsigned char>(nValue >> 8))
            return g_aLowestBit[static_cast<unsigned char>(nValue >> 8)] + 8;
        if (static_cast<unsigned char>(nValue >> 16))
            return g_aLowestBit[static_cast<unsigned char>(nValue >> 16)] + 16;
        if (static_cast<unsigned char>(nValue >> 24))
            return g_aLowestBit[nValue >> 24] + 24;
    }
    return -1;
}

inline void STATLIST_FreeUnlinkedStatList(unsigned char nVersion, D2StatListStrc* pStatList)
{
    if (pStatList->dwFlags >= 0)
        STATLIST_FreeStatList(nVersion, reinterpret_cast<List*>(pStatList));
}

// Takes every state away from the unit that the mask at +0x338 of the data tables names.
// 0x000000014044D690
void sub_000000014044D690(D2UnitStrc* pUnit)
{
    if (!sub_000000014029D720(pUnit, DATATBLS_GetDataTables(UNITS_GetItemsTxtVersion(pUnit))->pStateMask0x338))
        return;
    const unsigned int* pStates = STATLIST_GetStateBits(pUnit);
    const unsigned char nVersion = pUnit->nItemsTxtVersion;
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    const int nCount = static_cast<int>((pDataTables->nStatesTxtRecordCount + 31) / 32);
    unsigned int aStates[16];
    memcpy(aStates, pStates, sizeof(unsigned int) * nCount);
    int nFirst = 0;
    for (int i = 0; i < nCount; ++i, nFirst += 32)
    {
        int nBit = BITS_GetLowestSetBit(aStates[i]);
        while (nBit >= 0)
        {
            const int nState = nBit + nFirst;
            aStates[i] &= ~(1 << nBit);
            if (pDataTables->pStateMask0x338[nState >> 5] & g_dwBitMasks[nState & 31])
            {
                D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), nState));
                if (pStatList)
                {
                    sub_0000000140252850(pUnit->nItemsTxtVersion, pStatList);
                    STATLIST_FreeUnlinkedStatList(nVersion, pStatList);
                }
                sub_000000014029D1C0(pUnit, nState, 0);
            }
            nBit = BITS_GetLowestSetBit(aStates[i]);
        }
    }
}
