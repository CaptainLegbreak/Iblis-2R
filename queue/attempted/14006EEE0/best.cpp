// Unlinks the unit with this id and type from its hash bucket list and frees it.

struct Unit_14006EEE0
{
    int nUnitType;                          // 0x00
    char aUnk04[0x08 - 0x04];
    int nUnitId;                            // 0x08
    char aUnk0C[0x158 - 0x0C];
    Unit_14006EEE0* pListNext;              // 0x158
};

Unit_14006EEE0** sub_000000014006CEB0(int nUnitType);   // 0x000000014006CEB0
void sub_0000000140071550(Unit_14006EEE0* pUnit);   // 0x0000000140071550

// 0x000000014006EEE0
void sub_000000014006EEE0(int nUnitId, int nUnitType)
{
    Unit_14006EEE0** pBucket = &sub_000000014006CEB0(nUnitType)[nUnitId & 0x7F];
    Unit_14006EEE0* pPrevious = nullptr;
    for (Unit_14006EEE0* pUnit = *pBucket; pUnit; pPrevious = pUnit, pUnit = pUnit->pListNext)
    {
        if (pUnit->nUnitId == nUnitId && pUnit->nUnitType == nUnitType)
        {
            if (pPrevious)
                pPrevious->pListNext = pUnit->pListNext;
            else
                *pBucket = pUnit->pListNext;
            sub_0000000140071550(pUnit);
            return;
        }
    }
}
