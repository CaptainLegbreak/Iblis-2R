// The stair-warp record of a level (D2Common LvlTbls.cpp): the entry with this id whose direction fits, 'b' fitting both.
// iblis: std:c++17
#include "D2Assert.h"

struct D2LvlWarpTxt
{
    char unk0x00[0x2C];
    int dwLevelId;                          // 0x2C
    char unk0x30[0x5C - 0x30];
    char szDirection;                       // 0x5C
    char unk0x5D[3];
};
struct LvlWarpArray
{
    D2LvlWarpTxt* pData;                    // 0x00
    unsigned long long nSize;               // 0x08

    bool empty() const { return nSize == 0; }
    D2LvlWarpTxt* begin() const { return pData; }
    D2LvlWarpTxt* end() const { return pData + nSize; }
};
struct D2DataTablesStrc
{
    char unk0x00[0x1890];
    LvlWarpArray warpDefs;                  // 0x1890
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

template <class Iterator, class Predicate>
inline Iterator FindIf(Iterator itFirst, Iterator itLast, Predicate fnMatches)
{
    for (; itFirst != itLast; ++itFirst)
    {
        if (fnMatches(*itFirst))
            break;
    }
    return itFirst;
}

// 0x0000000140259D10
D2LvlWarpTxt* sub_0000000140259D10(unsigned char nVersion, int dwLevelId, char szDirection)
{
    D2DataTablesStrc* const dataTable = DATATBLS_GetDataTables(nVersion);
    D2_ASSERT(!dataTable->warpDefs.empty());
    D2LvlWarpTxt* const i = FindIf(dataTable->warpDefs.begin(), dataTable->warpDefs.end(),
        [=](const D2LvlWarpTxt& tWarp)
        {
            return tWarp.dwLevelId == dwLevelId
                && (szDirection == 'b' || tWarp.szDirection == 'b' || tWarp.szDirection == szDirection);
        });
    D2_ASSERT(i != dataTable->warpDefs.end());
    return i == dataTable->warpDefs.end() ? nullptr : i;
}
