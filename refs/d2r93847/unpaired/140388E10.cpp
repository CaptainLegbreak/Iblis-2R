struct D2CorpseStrc
{
    int nUnitId;
    unsigned char pad0004[12];
    D2CorpseStrc* pNext;
};
struct D2InventoryStrc
{
    unsigned char pad0000[0x68];
    D2CorpseStrc* pFirstCorpse;
};
// 0x0000000140388E10
D2CorpseStrc* INVENTORY_FindCorpse(const D2InventoryStrc* pInventory, int nUnitId)
{
    D2CorpseStrc* pCorpse = pInventory->pFirstCorpse;
    while (pCorpse && pCorpse->nUnitId != nUnitId)
        pCorpse = pCorpse->pNext;
    return pCorpse;
}
