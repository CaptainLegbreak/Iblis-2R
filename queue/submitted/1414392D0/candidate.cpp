// 0x00000001414392D0: looks a key up in a sorted table and returns the entry's payload, or the fallback when there is no table.

struct Value_1414392D0
{
    unsigned char a0;
    unsigned char a1;
    unsigned char nMark0;   // 0x02
    unsigned char nMark1;   // 0x03
    int nUnk04;
    char aPayload[8];       // 0x08
};

struct Entry_1414392D0
{
    void* pKey;
    Value_1414392D0* pValue;
};

struct Table_1414392D0
{
    unsigned int nCount;                 // 0x00
    Entry_1414392D0 aEntries[1];         // 0x08
};

struct Map_1414392D0
{
    void* p0;
    void* pFallback;                     // 0x08
    Table_1414392D0* pTable;             // 0x10
};

int sub_00000001414390C0(void* pKey, Entry_1414392D0* pEntries, unsigned int nCount);   // 0x00000001414390C0

// 0x00000001414392D0
void* sub_00000001414392D0(Map_1414392D0* pMap, void* pKey, int* pIndex)
{
    Table_1414392D0* pTable = pMap->pTable;
    if (pTable)
    {
        int nFound = sub_00000001414390C0(pKey, pTable->aEntries, pTable->nCount);
        if (nFound >= 0)
        {
            *pIndex = -1;
            Value_1414392D0* pValue = pTable->aEntries[nFound].pValue;
            if (!pValue || (pValue->nMark0 == 0xDA && pValue->nMark1 == 0x27))
                return pValue;
            return pValue->aPayload;
        }
        return 0;
    }
    return pMap->pFallback;
}
