#include "D2Assert.h"
// Posts a level-2 event for a unit: the event id comes from the first type-13 entry in the game's list at +0x21D8
// (0x1403B9610), or 0x133 when there is none; it goes to 0x14032B170 with the two values, the game and the unit.
struct Entry_140323190
{
    int nType;                              // 0x000
    char pad004[0x310 - 0x04];
    Entry_140323190* pNext;                 // 0x310
};
struct List_140323190
{
    Entry_140323190* pFirst;                // 0x00
};
struct Game_140323190
{
    char pad0000[0x21D8];
    List_140323190* pList;                  // 0x21D8
};
struct Unit_140323190;
int sub_00000001403B9610(Entry_140323190* pEntry);   // 0x00000001403B9610
void sub_000000014032B170(int nLevel, int nEvent, int nFirst, int nSecond, Game_140323190* pGame, Unit_140323190* pUnit,
                          short nCount, int nA, int nB, void* pExtra);   // 0x000000014032B170

inline int GetEvent_140323190(Game_140323190* pGame)
{
    if (pGame->pList)
    {
        for (Entry_140323190* pEntry = pGame->pList->pFirst; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->nType == 0xD)
                return sub_00000001403B9610(pEntry);
        }
    }
    return 0x133;
}

// 0x0000000140323190
void sub_0000000140323190(Game_140323190* pGame, Unit_140323190* pUnit, void* pUnused, int nFirst, int nSecond)
{
    int nEvent = GetEvent_140323190(pGame);
    D2_ASSERT(pUnit);
    sub_000000014032B170(2, nEvent, nFirst, nSecond, pGame, pUnit, 1, 0, 0, nullptr);
}
