// Looks a key up in the unit's sorted table (lower_bound) and returns the found entry's value field at +0x18,
// or 0 when the unit, its table or the key is missing.
struct sub_00000001400DEFC0_Value
{
    char pad0x00[0x18];
    void* pResult;                              // 0x18
};

struct sub_00000001400DEFC0_Entry
{
    unsigned int nKey;                          // 0x00
    char pad0x04[0x04];
    sub_00000001400DEFC0_Value* pValue;         // 0x08
};

struct sub_00000001400DEFC0_Table
{
    char pad0x00[0x28];
    sub_00000001400DEFC0_Entry* pData;          // 0x28
    unsigned long long nCount;                  // 0x30

    sub_00000001400DEFC0_Entry* Begin() { return pData; }
    sub_00000001400DEFC0_Entry* End() { return pData + nCount; }
};

struct sub_00000001400DEFC0_Unit
{
    char pad0x00[0x78];
    sub_00000001400DEFC0_Table* pTable;         // 0x78
};

inline sub_00000001400DEFC0_Entry* sub_00000001400DEFC0_LowerBound(sub_00000001400DEFC0_Entry* pFirst, sub_00000001400DEFC0_Entry* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        sub_00000001400DEFC0_Entry* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// 0x00000001400DEFC0
void* sub_00000001400DEFC0(sub_00000001400DEFC0_Unit* pUnit, unsigned int nKey)
{
    if (!pUnit || !pUnit->pTable)
        return nullptr;
    sub_00000001400DEFC0_Table* pTable = pUnit->pTable;
    sub_00000001400DEFC0_Entry* pFirst = pTable->pData;
    sub_00000001400DEFC0_Entry* const pBegin = pFirst;
    sub_00000001400DEFC0_Entry* pLast = pFirst + pTable->nCount;
    while (pFirst != pLast)
    {
        sub_00000001400DEFC0_Entry* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pFirst == pBegin + pTable->nCount || pFirst->nKey != nKey)
        return nullptr;
    return pFirst->pValue->pResult;
}
