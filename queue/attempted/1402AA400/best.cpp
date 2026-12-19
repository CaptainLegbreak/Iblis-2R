#include "D2Assert.h"

struct D2ActiveRoomStrc
{
    char _unk0x00[0x44];
    int nAllies;                                     // +0x44
    char _unk0x48[0x60];
    struct D2UnitStrc* pUnitFirst;                   // +0xA8
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x20];
    D2ActiveRoomStrc* pRoom;                         // +0x20
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                         // +0x00
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
    char _unk0x40[0x79];
    unsigned char bInRoom;                           // +0xB9
    char _unk0xBA[0x6A];
    unsigned int dwUpdateFlags;                      // +0x124 (0x2000: queued for update)
    unsigned int dwFlagEx;                           // +0x128
    char _unk0x12C[0x34];
    D2UnitStrc* ptRoomNext;                          // +0x160
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void UNITROOM_RemoveUnitFromUpdateQueue(D2UnitStrc* hUnit);   // 0x00000001402AA5F0
int sub_0000000140255080(int* pKind);   // 0x0000000140255080

// Inlined across files (LTCG).
inline void DUNGEON_DecreaseAlliedCountOfRoom(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom->nAllies > 0);
    --pRoom->nAllies;
}

// Inlined across files (LTCG).
inline void UNITS_ResetRoom(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
        if (!(pUnit->dwFlagEx & 0x4000000))
        {
            pUnit->bInRoom = 0;
        }
        break;

    case 2:
    case 4:
    case 5:
        pUnit->pStaticPath->pRoom = nullptr;
        return;
    }
    if (pUnit->pDynamicPath)
    {
        pUnit->pDynamicPath->pRoom = nullptr;
    }
}

// Unlinks a unit from its room's unit list and from the room's update queue.
// 0x00000001402AA400
void sub_00000001402AA400(D2UnitStrc* hUnit)
{
    int bReset = 0;
    D2_ASSERT(hUnit);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(hUnit);
    if (!pRoom)
    {
        D2_ASSERT(!hUnit->ptRoomNext);
        return;
    }

    D2UnitStrc** ppRoomUnit = &pRoom->pUnitFirst;
    D2UnitStrc* pPreviousUnit = nullptr;
    for (D2UnitStrc* pRoomUnit = *ppRoomUnit; pRoomUnit; pRoomUnit = pRoomUnit->ptRoomNext)
    {
        if (pRoomUnit == hUnit)
        {
            bReset = 1;
            if (!pPreviousUnit)
            {
                *ppRoomUnit = pRoomUnit->ptRoomNext;
            }
            else
            {
                pPreviousUnit->ptRoomNext = pRoomUnit->ptRoomNext;
            }
            pRoomUnit->ptRoomNext = nullptr;

            switch (hUnit->dwUnitType)
            {
            case 0:
                DUNGEON_DecreaseAlliedCountOfRoom(pRoom);
                break;

            case 1:
                if (sub_0000000140255080(&hUnit->dwUnitType) == 2)
                {
                    DUNGEON_DecreaseAlliedCountOfRoom(pRoom);
                }
                break;
            }
            break;
        }
        pPreviousUnit = pRoomUnit;
    }

    UNITROOM_RemoveUnitFromUpdateQueue(hUnit);
    hUnit->dwUpdateFlags &= ~0x2000;
    if (bReset)
    {
        UNITS_ResetRoom(hUnit);
    }
}
