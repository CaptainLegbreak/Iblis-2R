#include "D2Assert.h"

struct Info_1402387A0
{
    void* pData;                            // 0x00
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

// A 6-byte entry of the info's data.
struct Entry_1400B9A30
{
    unsigned char a00[2];
    unsigned char nValue;                   // 0x02
    unsigned char a03[3];
};

struct Object_1402387A0
{
    char unk0x00[0xC];
    int nCurrent;                           // 0x0C
};

Info_1402387A0* sub_000000014028B420(Object_1402387A0* pObject);   // 0x000000014028B420
void sub_00000001400CB3B0(Object_1402387A0* pObject);   // 0x00000001400CB3B0

static __forceinline int EntryValue_1400B9A30(Entry_1400B9A30* pEntries, int nIndex)
{
    if (!pEntries)
        return 0;
    Entry_1400B9A30* pEntry = &pEntries[nIndex];
    D2_ASSERT(pEntry);
    return pEntry->nValue;
}

// Runs 0x1400CB3B0 once for each entry of the object's info, with the entry's value set as the current one.
// 0x00000001400B9A30
void sub_00000001400B9A30(Object_1402387A0* pObject)
{
    Info_1402387A0* pInfo = sub_000000014028B420(pObject);
    Entry_1400B9A30* pEntries = !pInfo ? nullptr : static_cast<Entry_1400B9A30*>(pInfo->pData);
    pInfo = sub_000000014028B420(pObject);
    if (!pInfo)
        return;
    int nCount = (pInfo->nWidth << 8) >> 8;
    for (int i = 0; i < nCount; ++i)
    {
        pObject->nCurrent = EntryValue_1400B9A30(pEntries, (i << 8) >> 8);
        sub_00000001400CB3B0(pObject);
    }
}
