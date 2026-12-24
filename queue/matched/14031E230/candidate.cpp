#include "D2Assert.h"

struct Unit;

struct Entry_14031E230
{
    int nType;                      // 0x000
    unsigned char aUnknown004[0x0D];
    bool bHasValue;                 // 0x011
    unsigned char aUnknown012[0x26];
    int nValue;                     // 0x038
    unsigned char aUnknown03C[0x2D4];
    Entry_14031E230* pNext;         // 0x310
};

struct List_14031E230
{
    Entry_14031E230* pFirst;        // 0x00
};

struct Game_14031E230
{
    unsigned char aUnknown0000[0x21D8];
    List_14031E230* pList;          // 0x21D8
};

struct Context_14031E230
{
    Game_14031E230* pGame;          // 0x00
    Unit* pTarget;                  // 0x08
};

void UNITS_ChangeAnimMode(Unit* pUnit, int nMode);   // 0x0000000140238380

// Finds the game's type-15 entry and passes its value (2 when it has none) on to the target.
// 0x000000014031E230
void sub_000000014031E230(Context_14031E230* pContext)
{
    List_14031E230* pList = pContext->pGame->pList;
    Entry_14031E230* pEntry = nullptr;
    if (pList)
    {
        for (pEntry = pList->pFirst; pEntry && pEntry->nType != 15; pEntry = pEntry->pNext)
            ;
    }
    D2_ASSERT(pEntry);
    int nValue = 2;
    if (pEntry->bHasValue)
        nValue = pEntry->nValue;
    UNITS_ChangeAnimMode(pContext->pTarget, nValue);
}
