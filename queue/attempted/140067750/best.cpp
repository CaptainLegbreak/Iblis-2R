// Unlinks the unit with this id and type from its hash bucket list and frees it.

struct Unit_140067750
{
    int nUnitType;                          // 0x00
    char aUnk04[0x08 - 0x04];
    int nUnitId;                            // 0x08
    char aUnk0C[0x158 - 0x0C];
    Unit_140067750* pListNext;              // 0x158
};

Unit_140067750** sub_000000014006CEB0(int nUnitType);   // 0x000000014006CEB0
void sub_0000000140069B10(Unit_140067750* pUnit);   // 0x0000000140069B10

// 0x0000000140067750
void sub_0000000140067750(int nUnitId, int nUnitType)
{
    Unit_140067750** pBucket = &sub_000000014006CEB0(nUnitType)[nUnitId & 0x7F];
    Unit_140067750* pPrevious = nullptr;
    for (Unit_140067750* pUnit = *pBucket; pUnit; pPrevious = pUnit, pUnit = pUnit->pListNext)
    {
        if (pUnit->nUnitId == nUnitId && pUnit->nUnitType == nUnitType)
        {
            if (pPrevious)
                pPrevious->pListNext = pUnit->pListNext;
            else
                *pBucket = pUnit->pListNext;
            sub_0000000140069B10(pUnit);
            return;
        }
    }
}
