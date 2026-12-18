// Corpse field getter (D2MOO/Iblis-Codex: INVENTORY_GetCorpseMercNameId), with D2R's assert on the corpse.
#include "D2Assert.h"

struct D2CorpseStrc
{
    int nUnitId;                 // +0x00
    unsigned int dwUnitId;       // +0x04
    unsigned int nMercNameId;    // +0x08
    unsigned char _unk0x0C[0x4];
    D2CorpseStrc* pNext;         // +0x10
};

// 0x000000014038A870
unsigned int INVENTORY_GetCorpseMercNameId(D2CorpseStrc* pCorpse)
{
#line 4353 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pCorpse);
    if (!pCorpse)
    {
        return 0;
    }

    return pCorpse->nMercNameId;
}
