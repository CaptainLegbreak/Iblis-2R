#include "D2Assert.h"

struct Info_14027F740
{
    void* pData;                            // 0x00
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

// A 6-byte entry of the info's data.
struct Entry_1400D1130
{
    unsigned char a00[2];
    unsigned char nValue;                   // 0x02
    unsigned char a03[3];
};

struct Object_14027F740
{
    char unk0x00[0xC];
    int nCurrent;                           // 0x0C
};

Info_14027F740* sub_00000001402D4C60(Object_14027F740* pObject);   // 0x00000001402D4C60
void sub_00000001400E2A20(Object_14027F740* pObject);   // 0x00000001400E2A20

static __forceinline int EntryValue_1400D1130(Entry_1400D1130* pEntries, int nIndex)
{
    if (!pEntries)
        return 0;
    Entry_1400D1130* pEntry = &pEntries[nIndex];
    D2_ASSERT(pEntry);
    return pEntry->nValue;
}

// Runs 0x1400E2A20 once for each entry of the object's info, with the entry's value set as the current one.
// 0x00000001400D1130
void sub_00000001400D1130(Object_14027F740* pObject)
{
    Info_14027F740* pInfo = sub_00000001402D4C60(pObject);
    Entry_1400D1130* pEntries = !pInfo ? nullptr : static_cast<Entry_1400D1130*>(pInfo->pData);
    pInfo = sub_00000001402D4C60(pObject);
    if (!pInfo)
        return;
    int nCount = (pInfo->nWidth << 8) >> 8;
    for (int i = 0; i < nCount; ++i)
    {
        pObject->nCurrent = EntryValue_1400D1130(pEntries, (i << 8) >> 8);
        sub_00000001400E2A20(pObject);
    }
}
