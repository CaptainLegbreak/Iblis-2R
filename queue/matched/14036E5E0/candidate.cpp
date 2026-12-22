#include "D2Assert.h"
// Posts a level-2 event for a unit: the event id comes from the first type-13 entry in the game's list at +0x21D8
// (0x1404119F0), or 0x133 when there is none; it goes to 0x1403767C0 with the two values, the game and the unit.
struct Entry_14036E5E0
{
    int nType;                              // 0x000
    char pad004[0x310 - 0x04];
    Entry_14036E5E0* pNext;                 // 0x310
};
struct List_14036E5E0
{
    Entry_14036E5E0* pFirst;                // 0x00
};
struct Game_14036E5E0
{
    char pad0000[0x21D8];
    List_14036E5E0* pList;                  // 0x21D8
};
struct Unit_14036E5E0;
int sub_00000001404119F0(Entry_14036E5E0* pEntry);   // 0x00000001404119F0
void sub_00000001403767C0(int nLevel, int nEvent, int nFirst, int nSecond, Game_14036E5E0* pGame, Unit_14036E5E0* pUnit,
                          short nCount, int nA, int nB, void* pExtra);   // 0x00000001403767C0

inline int GetEvent_14036E5E0(Game_14036E5E0* pGame)
{
    if (pGame->pList)
    {
        for (Entry_14036E5E0* pEntry = pGame->pList->pFirst; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->nType == 0xD)
                return sub_00000001404119F0(pEntry);
        }
    }
    return 0x133;
}

// 0x000000014036E5E0
void sub_000000014036E5E0(Game_14036E5E0* pGame, Unit_14036E5E0* pUnit, void* pUnused, int nFirst, int nSecond)
{
    int nEvent = GetEvent_14036E5E0(pGame);
    D2_ASSERT(pUnit);
    sub_00000001403767C0(2, nEvent, nFirst, nSecond, pGame, pUnit, 1, 0, 0, nullptr);
}
