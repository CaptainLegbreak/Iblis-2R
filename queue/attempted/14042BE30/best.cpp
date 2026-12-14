// Finds the player with the event's GUID in its game and, when present, posts the 'rin ' event to it with the event's two values.
#include "D2Assert.h"
struct D2UnitStrc;
struct D2GameStrc;

struct Unit_000000014042BE30
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    unsigned int dwUnitId;                  // 0x008
    char _unk0x00C[0x158 - 0xC];
    Unit_000000014042BE30* pListNext;       // 0x158
};

struct Event_000000014042BE30
{
    char _unk0x00[0x8];
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x4];
    D2GameStrc* pGame;                      // 0x10
    int nValue18;                           // 0x18
    int nValue1C;                           // 0x1C
};

D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
void sub_0000000140369690(D2GameStrc* pGame, Unit_000000014042BE30* pUnit, unsigned int dwCode, int nValue1, int nValue2, int nFlag);   // 0x0000000140369690

// 0x000000014042BE30
void sub_000000014042BE30(Event_000000014042BE30* pEvent)
{
    D2GameStrc* pGame = pEvent->pGame;
    unsigned int dwUnitId = pEvent->dwUnitId;
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(0, pGame, dwUnitId);
    if (!ppList)
        return;
    for (Unit_000000014042BE30* pUnit = (Unit_000000014042BE30*)*ppList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == dwUnitId)
        {
            sub_0000000140369690(pGame, pUnit, 0x206E6972, pEvent->nValue18, pEvent->nValue1C, 1);
            return;
        }
    }
}
