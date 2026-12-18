// From Iblis-Codex's INVENTORY_GetNextCorpse (1.14d), with D2R's assert on the corpse.
#include "D2Assert.h"

struct D2CorpseStrc
{
    int nUnitId;                                     // +0x00
    char _unk0x04[0xC];
    D2CorpseStrc* pNext;                             // +0x10
};

// 0x000000014038A8A0
D2CorpseStrc* INVENTORY_GetNextCorpse(D2CorpseStrc* pCorpse)
{
#line 4325 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pCorpse);
    if (!pCorpse)
    {
        return nullptr;
    }

    return pCorpse->pNext;
}
