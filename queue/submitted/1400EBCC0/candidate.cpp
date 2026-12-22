#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2ActiveRoomStrc;
struct D2GameStrc;

struct D2ItemDataStrc
{
    char _unk0x00[0x18];
    uint32_t dwItemFlags;                   // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char _unk0x08[0x04];
    int mode;                               // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x124 - 0x18];
    uint32_t dwFlagEx;                      // 0x124
    char _unk0x128[0x1BD - 0x128];
    uint8_t tableIndex;                     // 0x1BD
};

struct Record_14025BCE0
{
    char _unk0x00[0xE4];
    uint8_t nFlags;                         // 0xE4
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
int IsA(void* pItem, int nType);   // 0x0000000140273980

// Whether an item has the given item-data flag (an item with no item data has none).
inline uint32_t CheckItemFlag_1400EBCC0(D2UnitStrc* pItem, uint32_t nFlag)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags & nFlag;
}

// Whether an item may take part in an action: for action 0x2B it must not be of one of six item types; for
// action 0x5A it must lie in a room, be of a type with record flag 2 and unit flag 2, be in mode 3 and carry
// item flag 0x10. Any other action, and anything that is not an item under 0x2B, is allowed.
// 0x00000001400EBCC0
bool sub_00000001400EBCC0(D2GameStrc* pGame, D2UnitStrc* pItem, int nAction)
{
    switch (nAction)
    {
    case 0x2B:
        if (!pItem || pItem->dwUnitType != 4)
            return true;
        if (IsA(pItem, 0x16) || IsA(pItem, 4) || IsA(pItem, 0x26) || IsA(pItem, 0x38) || IsA(pItem, 9) || IsA(pItem, 0x29))
            return true;
        return false;
    case 0x5A:
    {
        if (!UNITS_GetRoom(pItem) || !pItem || pItem->dwUnitType != 4)
            return false;
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
        D2_ASSERT(pRecord);
        if (!(pRecord->nFlags & 2) || !(pItem->dwFlagEx & 2) || pItem->mode != 3)
            return false;
        if (CheckItemFlag_1400EBCC0(pItem, 0x10))
            return true;
        return false;
    }
    }
    return true;
}
