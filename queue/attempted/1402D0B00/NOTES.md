
## 2r-l35k (claude), 2026-12-23 22:14:13Z

## 2r-l35k, Dec 23
Not Codex's AddScrollToMatchingBook alone: scroll (22) adds one to a matching book's quantity (stat 0x46), book (18)
calls 0x1402D0930, any other useable item whose type is useable tail-calls 0x1402D0500. Returns bool.
best.cpp: same instructions, but registers rotate: the image keeps pUnit in rsi (saved in the prologue), the zero
in rdi (pushed) and the book's stat list in rbp (saved late); ours has pUnit in rdi, zero in rbp, stat list in rsi.
The image also keeps the item type's useable byte in edi (`xor edi,edi` / `movzx edi,[rax+13h]`, then test),
where ours compares the byte directly. Tried ternary, if-assign, int/unsigned locals, a separate record getter,
the scroll case as its own inline. None changed it.
Also needed before submit: 0x1402D0930 argument 0 (in ltcg_proved_args only) and 0x1402D0500 argument 0 (in
neither table; it is a tail call, rcx left from the 0x140226B90 call).

## 2r-l41k (claude), 2026-12-30 12:02:06Z

Complete (2r-l41k, 2026-12-30): 7 bytes differ, one swap. `mov rdx, rbx` and the store of the stack argument before the call of 0x1403122E0 stand the
other way round, because our setup of its dropped third argument (r8) shifts them. That is the open `tool` case of a dropped register argument
beside stack arguments. It also needs 0x1402D0930 argument 0 and 0x1402D0500 argument 0 in the dropped-argument table (rcx isn't set at either call).

## 2r-l41k (claude), 2026-12-30 12:03:42Z

Complete (2r-l41k, 2026-12-30): 7 bytes differ, one swap. `mov rdx, rbx` and the store of the stack argument before the call of 0x1403122E0 stand the
other way round, because our setup of its dropped third argument (r8) shifts them. That is the open `tool` case of a dropped register argument
beside stack arguments. It also needs 0x1402D0930 argument 0 and 0x1402D0500 argument 0 in the dropped-argument table (rcx isn't set at either call).

## 2r-l41k (claude), 2026-12-30 12:06:18Z

Complete (2r-l41k, 2026-12-30): 7 bytes differ, one swap. `mov rdx, rbx` and the store of the stack argument before the call of 0x1403122E0 stand the
other way round, because our setup of its dropped third argument (r8) shifts them. That is the open `tool` case of a dropped register argument
beside stack arguments. It also needs 0x1402D0930 argument 0 and 0x1402D0500 argument 0 in the dropped-argument table (rcx isn't set at either call).

## 2r-l41k (claude), 2026-12-30 12:06:45Z

best.cpp is an older try; this source is the complete one (7 bytes off with local table entries for 0x1402D0930:0 and 0x1402D0500:0):

```cpp
#include "D2Assert.h"

// Adds a scroll to a matching book in the unit's inventory, or reads a book or another usable item. The 1.14d
// pairing (ITEMMODE_AddScrollToMatchingBook) covers only the scroll case.

struct D2GameStrc;
struct D2ClientStrc;
struct StatList;
struct D2InventoryStrc;
struct Registry_140244490;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x88 - 0x18];
    StatList* pStatList;                    // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

struct D2ItemsTxt_1402D0B00
{
    char _unk0x000[0x12E];
    short nType;                            // 0x12E
    char _unk0x130[0x142 - 0x130];
    unsigned char bUseable;                 // 0x142
};

struct D2ItemTypesTxt_1402D0B00
{
    char _unk0x00[0x13];
    unsigned char bUseable;                 // 0x13
};

struct D2StatChangeEventStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};

int IsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
D2UnitStrc* sub_0000000140240250(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140240250
void STATLIST_AddStat(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x000000014006E4A0
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void sub_00000001403122E0(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x00000001403122E0
void sub_00000001402CF0A0(D2UnitStrc* pOwner, D2UnitStrc* pItem, int nDelta);   // 0x00000001402CF0A0
int sub_00000001402D0930(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402D0930
bool sub_00000001402D0500(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402D0500
D2ItemsTxt_1402D0B00* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
D2ItemTypesTxt_1402D0B00* sub_0000000140226B90(unsigned char nVersion, int nType);   // 0x0000000140226B90

inline int STATLIST_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    StatList* pStatList = pUnit->pStatList;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, nStat << 16, pRecord);
}

inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

__forceinline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return -1;
    D2ItemsTxt_1402D0B00* pRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->nType;
}
__forceinline int ITEMS_IsUseable(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemsTxt_1402D0B00* pRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->bUseable;
}
__forceinline int ITEMTYPES_IsUseable(unsigned char nVersion, int nType)
{
    D2ItemTypesTxt_1402D0B00* pType = sub_0000000140226B90(nVersion, nType);
    if (!pType)
        return 0;
    return pType->bUseable;
}
__forceinline int ITEMS_IsTypeUseable(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    return ITEMTYPES_IsUseable(pItem->nVersion, ITEMS_GetItemType(pItem));
}
__forceinline int AddScrollToBook(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    D2UnitStrc* pBook = sub_0000000140240250(sub_0000000140236970(pUnit), pItem);
    if (pBook)
    {
        STATLIST_AddStat(pBook->nVersion, pBook->pStatList, 0x46, 1, 0);
        D2StatChangeEventStrc tEvent = { pBook, 0x46, 1 };
        sub_000000014006E4A0(((char*)sub_0000000140244490()) + 0x5C8, &tEvent);
        const int nQuantity = STATLIST_GetBaseStat(pBook, 0x46);
        sub_00000001403122E0(SUNIT_GetClient(pUnit), pBook, 0, 0x46, nQuantity, 0);
        sub_00000001402CF0A0(pUnit, pBook, 1);
    }
    return pBook != nullptr;
}

// 0x00000001402D0B00
bool ITEMMODE_UseBookOrScroll(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    if (IsA(pItem, 22))
        return AddScrollToBook(pGame, pUnit, pItem) != 0;
    if (IsA(pItem, 18))
        return sub_00000001402D0930(nullptr, pUnit, pItem) != 0;
    if (ITEMS_IsUseable(pItem) && ITEMS_IsTypeUseable(pItem))
        return sub_00000001402D0500(nullptr, pUnit, pItem);
    return false;
}
```
