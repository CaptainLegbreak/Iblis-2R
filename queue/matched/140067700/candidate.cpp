// Removes the unit with this id and type from bucket nBucket of a unit hash table and frees it.
struct Unit_140067700
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    int nUnitId;                            // 0x08
    char _unk0x0C[0x14C];
    Unit_140067700* pListNext;              // 0x158
};
void sub_0000000140069B10(Unit_140067700* pUnit);   // 0x0000000140069B10

// 0x0000000140067700
void sub_0000000140067700(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType)
{
    Unit_140067700** ppHead = &ppTable[nBucket];
    Unit_140067700* pPrevious = nullptr;
    for (Unit_140067700* pUnit = *ppHead; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->nUnitId == nUnitId && pUnit->nUnitType == nUnitType)
        {
            if (!pPrevious)
                *ppHead = pUnit->pListNext;
            else
                pPrevious->pListNext = pUnit->pListNext;
            sub_0000000140069B10(pUnit);
            return;
        }
        pPrevious = pUnit;
    }
}
