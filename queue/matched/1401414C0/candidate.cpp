#include "D2Assert.h"
extern int g_0000000141EDB0E4;   // 0x0000000141EDB0E4

#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0xBB];
    int nLinked;                            // 0xBB
    char unk0xBF[0xC7 - 0xBF];
    int nValue;                             // 0xC7
    char unk0xCB[0x138 - 0xCB];
};
#pragma pack(pop)

struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

#pragma pack(push, 4)
struct Entry_140610610
{
    char unk0x00[0x04];
    int nIndex;                             // 0x04
    char unk0x08[0x04];
    void* pKey;                             // 0x0C
};
#pragma pack(pop)

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
// iblis: differs this caller reads the entry's index at 0x04 as well as its key
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
extern bool g_0000000141D6826A;   // 0x0000000141D6826A

namespace
{
// Returns the value at 0xC7 of record nIndex, taken from its linked record when linking is on.
// 0x00000001400AB780
__declspec(noinline) int sub_00000001400AB780_impl(int nIndex)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return 0;

    Record_1400AB780* pRecord;
    if (nIndex >= 0 && nIndex < nRecords)
    {
        pRecord = &pTables->pRecords[nIndex];
        if ((*(char*)&g_0000000141D6826A))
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

inline int sub_00000001400AB780(int nIndex) { return sub_00000001400AB780_impl(nIndex); }

// Returns whether the listed entry for pKey has record nIndex: its own record, that record's value, or the value
// of nIndex's linked record matching.
// 0x000000014010FEE0
__declspec(noinline) bool sub_000000014010FEE0_impl(void* pKey, int nIndex)
{
    if (!pKey)
        return false;
    Entry_140610610** pEnd = g_0000000141E122A0 + g_0000000141E122A8;
    Entry_140610610** pEntry = g_0000000141E122A0;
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
    int nValue = sub_00000001400AB780(nOwn);
    if (nValue == nIndex)
        return true;
    DataTables_1400AB780* pTables = g_0000000141E14C70;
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

inline bool sub_000000014010FEE0(void* pKey, int nIndex) { return sub_000000014010FEE0_impl(pKey, nIndex); }

struct Item_1401414C0;

struct Node_1401414C0
{
    Item_1401414C0* pItem;      // 0x00
    Node_1401414C0* pNext;      // 0x08
};

struct Owner_1401414C0
{
    char unk0x00[0xC0];
    Node_1401414C0* pFirst;     // 0xC0
};


// Returns the owner's first item that matches the record value for the index, when the feature is on.
// 0x00000001401414C0
Item_1401414C0* sub_00000001401414C0(Owner_1401414C0* pOwner, int nIndex)
{
    if (g_0000000141EDB0E4)
    {
        int nValue = sub_00000001400AB780(nIndex);
        D2_ASSERT(pOwner);
        for (Node_1401414C0* pNode = pOwner->pFirst; pNode; pNode = pNode->pNext)
        {
            Item_1401414C0* pItem = pNode->pItem;
            if (sub_000000014010FEE0(pItem, nValue))
                return pItem;
        }
    }
    return nullptr;
}
