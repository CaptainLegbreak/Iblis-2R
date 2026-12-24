#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x10 - 0x04];
    D2UnitStrc* pFirstItem;                 // 0x10
    char unk0x18[0x40 - 0x18];
    D2UnitStrc* pCursorItem;                // 0x40
};

struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
struct Block140243400
{
    char unk0x00[0x10];
    void* pValue;   // +0x10
};

struct Rec14028A4F0
{
    int nType;
    int nUnk4;
    long long nUnk8;
    char* pData;    // +0x10
};

namespace
{
// 0x0000000140243400
__declspec(noinline) void* sub_0000000140243400_impl(const Rec14028A4F0* pRec)
{
    if (pRec && pRec->nType == 4 && pRec->pData)
    {
        Block140243400* pBlock = (Block140243400*)(pRec->pData + 0xa0);
        if (pBlock)
            return pBlock->pValue;
    }
    return nullptr;
}
}

inline D2UnitStrc* sub_0000000140243400(D2UnitStrc* pItem) { return (D2UnitStrc*)sub_0000000140243400_impl((const Rec14028A4F0*)pItem); }

// Asserts that the item is not already in the unit's inventory list or on its cursor.
// 0x00000001402E3F80
void sub_00000001402E3F80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    D2InventoryStrc* pInventory = (D2InventoryStrc*)sub_0000000140236970((Unit_140236970*)pUnit);
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return;
    for (D2UnitStrc* pCurrent = pInventory->pFirstItem; pCurrent; pCurrent = sub_0000000140243400(pItem))
        D2_ASSERT(pItem != pCurrent);
    if (pInventory->pCursorItem)
        D2_ASSERT(pItem != pInventory->pCursorItem);
}
