#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_140214DE0
{
    char data[0x1C0];
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

struct ItemData_14022D320
{
    char _unk00[0x18];
    unsigned int dwFlags;               // 0x18
};

struct Unit_14022D320
{
    int nType;                          // 0x00
    int nClassId;                       // 0x04
    char _unk08[8];
    ItemData_14022D320* pItemData;      // 0x10
    char _unk18[0x1BD - 0x18];
    unsigned char nVersion;             // 0x1BD
};

static __forceinline unsigned int CheckItemFlag(Unit_14022D320* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->nType == 4 && pItem->pItemData)
        return pItem->pItemData->dwFlags & dwFlag;
    return 0;
}

// Nonzero when the item can be used: not flagged 0x1000, and its items.txt row is not a quest item and not item type 0x27.
template <class T> inline int IdOf_nClassId(T* p) { int nId = -1; if (p) nId = p->nClassId; return nId; }
// 0x000000014022D320
int sub_000000014022D320(Unit_14022D320* pItem)
{
    if (CheckItemFlag(pItem, 0x1000))
        return 0;
    int nClassId = IdOf_nClassId(pItem);
    unsigned char nVersion = pItem ? pItem->nVersion : 0;
    Record_140214DE0* pRecord = sub_0000000140214DE0(nVersion, nClassId);
    D2_ASSERT(pRecord);
    if (*(unsigned char*)&pRecord->data[0x13A] >= 1 || *(short*)&pRecord->data[0x12E] == 0x27)
        return 0;
    return 1;
}
