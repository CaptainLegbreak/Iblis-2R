// A slot's value: an id and a second word that is not compared.
struct Value_1409E3D30
{
    unsigned long long nId;                 // 0x00
    void* pData;                            // 0x08
};

// A pending change: the new value and the slot it goes to.
struct Change_1409E3D30
{
    Value_1409E3D30 tValue;                 // 0x00
    unsigned int nSlot;                     // 0x10
};

// Slot values plus the list of changes not yet applied to them.
struct SlotTable_1409E3D30
{
    char pad00[0x1800];                     // 0x0000
    Change_1409E3D30* pChanges;             // 0x1800
    char pad1808[8];                        // 0x1808
    unsigned int nChanges;                  // 0x1810
    Value_1409E3D30 aValues[1];             // 0x1818

    void SetValues(unsigned int nFirst, unsigned int nCount, const Value_1409E3D30* pValues);
};

// Drops the pending changes for slots nFirst to nFirst + nCount - 1, then queues a change for each of those slots whose
// id differs from the one given.
// 0x00000001409E3D30
void SlotTable_1409E3D30::SetValues(unsigned int nFirst, unsigned int nCount, const Value_1409E3D30* pValues)
{
    unsigned int nLast = nFirst + nCount - 1;
    for (unsigned long long i = nChanges; i != 0; --i)
    {
        Change_1409E3D30& tChange = pChanges[i - 1];
        if (tChange.nSlot >= nFirst && tChange.nSlot <= nLast)
        {
            tChange = pChanges[nChanges - 1];
            --nChanges;
        }
    }
    for (unsigned int i = 0; i < nCount; ++i, ++nFirst, ++pValues)
    {
        if (aValues[nFirst].nId != pValues->nId)
        {
            Change_1409E3D30 tChange = { *pValues, nFirst };
            pChanges[nChanges] = tChange;
            ++nChanges;
        }
    }
}
