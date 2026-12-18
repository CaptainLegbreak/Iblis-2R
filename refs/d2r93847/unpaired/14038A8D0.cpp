// Corpse field getter (D2MOO/Iblis-Codex: INVENTORY_GetUnitGUIDFromCorpse), with D2R's assert on the corpse.
#include "D2Assert.h"

struct D2CorpseStrc
{
    int nUnitId;                 // +0x00
    unsigned int dwUnitId;       // +0x04
    unsigned int nMercNameId;    // +0x08
    unsigned char _unk0x0C[0x4];
    D2CorpseStrc* pNext;         // +0x10
};

// 0x000000014038A8D0
unsigned int INVENTORY_GetUnitGUIDFromCorpse(D2CorpseStrc* pCorpse)
{
#line 4339 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pCorpse);
    if (!pCorpse)
    {
        return 0;
    }

    return pCorpse->dwUnitId;
}
