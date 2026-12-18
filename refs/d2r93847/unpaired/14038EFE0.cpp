// Unlinks a unit from its room's unit list and from the room's update queue. Shape from Iblis-Codex's
// UNITROOM_RemoveUnitFromRoom (UnitRoom.cpp); D2R inlines UNITROOM_RemoveUnitFromUpdateQueue and repeats
// the unit asserts through its helpers' parameter names (BC_ASSERT details).
#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2UnitStrc
{
    char _unk0x00[0x124];
    unsigned int dwUpdateFlags;                      // +0x124 (0x2000: queued for update; UNITROOM_RefreshUnit sets it)
    char _unk0x128[0x28];
    D2UnitStrc* pChangeNextUnit;                     // +0x150
    char _unk0x158[0x8];
    D2UnitStrc* ptRoomNext;                          // +0x160
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

#define D2_BC_ASSERT(expr, details) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", details }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc** DUNGEON_GetUnitListFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402E8070
D2UnitStrc** DUNGEON_GetUnitUpdateListFromRoom(D2ActiveRoomStrc* pRoom, int bUpdate);   // 0x00000001402EFDA0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x00000001402F4190
void DUNGEON_DecreaseAlliedCountOfRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0360
void UNITS_ResetRoom(D2UnitStrc* pUnit);   // 0x000000014034CC80

static __forceinline void UNITROOM_RemoveUnitFromUpdateQueue(D2UnitStrc* hUnit)
{
#line 312 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_BC_ASSERT(hUnit, "BC_ASSERT: hUnit");
    D2UnitStrc* ptUnit = hUnit;
#line 315 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_BC_ASSERT(ptUnit, "BC_ASSERT: ptUnit");

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(ptUnit);
    if (!pRoom)
    {
#line 324 "D2Common\\src\\Units\\UnitRoom.cpp"
        D2_BC_ASSERT(!ptUnit->pChangeNextUnit, "BC_ASSERT: !ptUnit->ptChangedNext");
        return;
    }

    D2UnitStrc** ppUpdateUnit = DUNGEON_GetUnitUpdateListFromRoom(pRoom, 0);
    D2UnitStrc* pPreviousUnit = nullptr;
    for (D2UnitStrc* pUpdateUnit = *ppUpdateUnit; pUpdateUnit; pUpdateUnit = pUpdateUnit->pChangeNextUnit)
    {
        if (pUpdateUnit == ptUnit)
        {
            if (!pPreviousUnit)
            {
                *ppUpdateUnit = pUpdateUnit->pChangeNextUnit;
            }
            else
            {
                pPreviousUnit->pChangeNextUnit = pUpdateUnit->pChangeNextUnit;
            }
            pUpdateUnit->pChangeNextUnit = nullptr;
            return;
        }
        pPreviousUnit = pUpdateUnit;
    }
}

// 0x000000014038EFE0
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit)
{
    int bReset = 0;
#line 252 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_BC_ASSERT(hUnit, "BC_ASSERT: hUnit");
    D2UnitStrc* ptUnit = hUnit;
#line 255 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_BC_ASSERT(ptUnit, "BC_ASSERT: ptUnit");

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(ptUnit);
    if (!pRoom)
    {
#line 261 "D2Common\\src\\Units\\UnitRoom.cpp"
        D2_BC_ASSERT(!ptUnit->ptRoomNext, "BC_ASSERT: !ptUnit->ptRoomNext");
        return;
    }

    D2UnitStrc** ppRoomUnit = DUNGEON_GetUnitListFromRoom(pRoom);
    D2UnitStrc* pPreviousUnit = nullptr;
    for (D2UnitStrc* pRoomUnit = *ppRoomUnit; pRoomUnit; pRoomUnit = pRoomUnit->ptRoomNext)
    {
        if (pRoomUnit == ptUnit)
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

            switch (UNITS_GetUnitType(hUnit))
            {
            case 0:
                DUNGEON_DecreaseAlliedCountOfRoom(pRoom);
                break;

            case 1:
                if (STATLIST_GetUnitAlignment(hUnit) == 2)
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
