// A slot's value: an id and a second word that is not compared.
struct Value_140A56850
{
    unsigned long long nId;                 // 0x00
    void* pData;                            // 0x08
};

// A pending change: the new value and the slot it goes to.
struct Change_140A56850
{
    Value_140A56850 tValue;                 // 0x00
    unsigned int nSlot;                     // 0x10
};

// Slot values plus the list of changes not yet applied to them.
struct SlotTable_140A56850
{
    char pad00[0xC00];                      // 0x000
    Change_140A56850* pChanges;             // 0xC00
    char padC08[8];                         // 0xC08
    unsigned int nChanges;                  // 0xC10
    Value_140A56850 aValues[1];             // 0xC18

    void SetValues(unsigned int nFirst, unsigned int nCount, const Value_140A56850* pValues);
};

// Drops the pending changes for slots nFirst to nFirst + nCount - 1, then queues a change for each of those slots whose
// id differs from the one given.
// 0x0000000140A56850
void SlotTable_140A56850::SetValues(unsigned int nFirst, unsigned int nCount, const Value_140A56850* pValues)
{
    unsigned int nLast = nFirst + nCount - 1;
    for (unsigned long long i = nChanges; i != 0; --i)
    {
        Change_140A56850& tChange = pChanges[i - 1];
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
            Change_140A56850 tChange = { *pValues, nFirst };
            pChanges[nChanges] = tChange;
            ++nChanges;
        }
    }
}
