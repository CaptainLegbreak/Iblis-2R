#include "D2Assert.h"
extern int g_0000000141DEBE7C;   // 0x0000000141DEBE7C

#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0xBB];
    int nLinked;                            // 0xBB
    char unk0xBF[0xC7 - 0xBF];
    int nValue;                             // 0xC7
    char unk0xCB[0x138 - 0xCB];
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char unk0x00[0x4E0];
    Record_14009AA00* pRecords;             // 0x4E0
    int nRecords;                           // 0x4E8
};

#pragma pack(push, 4)
struct Entry_1405A1630
{
    char unk0x00[0x04];
    int nIndex;                             // 0x04
    char unk0x08[0x04];
    void* pKey;                             // 0x0C
};
#pragma pack(pop)

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068
extern bool g_0000000141C79046;   // 0x0000000141C79046

namespace
{
// Returns the value at 0xC7 of record nIndex, taken from its linked record when linking is on.
// 0x000000014009AA00
__declspec(noinline) int sub_000000014009AA00_impl(int nIndex)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return 0;

    Record_14009AA00* pRecord;
    if (nIndex >= 0 && nIndex < nRecords)
    {
        pRecord = &pTables->pRecords[nIndex];
        if ((*(char*)&g_0000000141C79046))
        {
            int nLinked = pRecord->nLinked;
            if (nLinked > 0 && nLinked < nRecords)
                pRecord = &pTables->pRecords[nLinked];
        }
    }
    else
    {
        pRecord = nullptr;
    }
    return pRecord->nValue;
}

inline int sub_000000014009AA00(int nIndex) { return sub_000000014009AA00_impl(nIndex); }

// Returns whether the listed entry for pKey has record nIndex: its own record, that record's value, or the value
// of nIndex's linked record matching.
// 0x00000001400F0B30
__declspec(noinline) bool sub_00000001400F0B30_impl(void* pKey, int nIndex)
{
    if (!pKey)
        return false;
    Entry_1405A1630** pEnd = g_0000000141D23060 + g_0000000141D23068;
    Entry_1405A1630** pEntry = g_0000000141D23060;
    for (; pEntry != pEnd; ++pEntry)
    {
        if ((*pEntry)->pKey == pKey)
            break;
    }
    if (pEntry == pEnd)
        return false;
    int nOwn = (*pEntry)->nIndex;
    if (nOwn == nIndex)
        return true;
    int nValue = sub_000000014009AA00(nOwn);
    if (nValue == nIndex)
        return true;
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords || nIndex < 0 || nIndex >= nRecords)
        return false;
    int nLinked = pTables->pRecords[nIndex].nLinked;
    if (nLinked <= 0 || nLinked >= nRecords)
        return false;
    if (nValue != pTables->pRecords[nLinked].nValue)
        return false;
    return true;
}
}

inline bool sub_00000001400F0B30(void* pKey, int nIndex) { return sub_00000001400F0B30_impl(pKey, nIndex); }

struct Item_14011C0A0;

struct Node_14011C0A0
{
    Item_14011C0A0* pItem;      // 0x00
    Node_14011C0A0* pNext;      // 0x08
};

struct Unit_1400EE480
{
    char unk0x00[0xC0];
    Node_14011C0A0* pFirst;     // 0xC0
};


// Returns the owner's first item that matches the record value for the index, when the feature is on.
// 0x000000014011C0A0
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex)
{
    if (g_0000000141DEBE7C)
    {
        int nValue = sub_000000014009AA00(nIndex);
        D2_ASSERT(pOwner);
        for (Node_14011C0A0* pNode = pOwner->pFirst; pNode; pNode = pNode->pNext)
        {
            Item_14011C0A0* pItem = pNode->pItem;
            if (sub_00000001400F0B30(pItem, nValue))
                return pItem;
        }
    }
    return nullptr;
}
