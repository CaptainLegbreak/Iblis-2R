// A slot's value: an id and two words.
struct Value_1409E3C50
{
    unsigned long long nId;                 // 0x00
    unsigned int nFirst;                    // 0x08
    unsigned int nSecond;                   // 0x0C
};

// A pending change: the new value and the slot it goes to.
struct Change_1409E3C50
{
    Value_1409E3C50 tValue;                 // 0x00
    unsigned int nSlot;                     // 0x10
};

// Slot values plus the list of changes not yet applied to them.
struct SlotTable_1409E3C50
{
    char pad00[0x8];                        // 0x00
    Change_1409E3C50 aChanges[14];          // 0x08
    unsigned int nChanges;                  // 0x158
    Value_1409E3C50 aValues[1];             // 0x160

    void SetValues(unsigned int nFirst, unsigned int nCount, const Value_1409E3C50* pValues);
};

// Drops the pending changes for slots nFirst to nFirst + nCount - 1, then queues a change for each of those slots whose
// value differs from the one given.
// 0x00000001409E3C50
void SlotTable_1409E3C50::SetValues(unsigned int nFirst, unsigned int nCount, const Value_1409E3C50* pValues)
{
    unsigned int nLast = nFirst + nCount - 1;
    for (unsigned long long i = nChanges; i != 0; --i)
    {
        Change_1409E3C50& tChange = aChanges[i - 1];
        if (tChange.nSlot >= nFirst && tChange.nSlot <= nLast)
        {
            tChange = aChanges[nChanges - 1];
            --nChanges;
        }
    }
    for (unsigned int i = 0; i < nCount; ++i, ++nFirst, ++pValues)
    {
        const Value_1409E3C50& tValue = aValues[nFirst];
        if (tValue.nId != pValues->nId || tValue.nFirst != pValues->nFirst || tValue.nSecond != pValues->nSecond)
        {
            Change_1409E3C50 tChange = { *pValues, nFirst };
            aChanges[nChanges] = tChange;
            ++nChanges;
        }
    }
}
