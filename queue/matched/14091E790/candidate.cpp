struct Entry_140920B00
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};

struct Entry_14091E790
{
    Entry_140920B00 tKey;                     // 0x00
    float fValue;                           // 0x08
};

struct Array_140920B00
{
    Entry_14091E790* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

Entry_140920B00* sub_0000000140920B00(Array_140920B00* pArray, const Entry_140920B00* pKey);   // 0x0000000140920B00

struct Object_14091E790
{
    char unk0x000[0x138];
    Array_140920B00 tEntries;              // 0x138
};

// Looks up the value stored for the (nFirst, nSecond) key in the sorted table at 0x138; 0.2 when absent.
// 0x000000014091E790
float sub_000000014091E790(Object_14091E790* pThis, int nFirst, int nSecond)
{
    Entry_140920B00 tKey = { nFirst, nSecond };
    Array_140920B00* pEntries = &pThis->tEntries;
    Entry_14091E790* pEnd = pEntries->pData + pEntries->nCount;
    Entry_14091E790* pEntry = ((Entry_14091E790*)sub_0000000140920B00(pEntries, &tKey));
    if (pEntry != pEnd && !(nFirst < pEntry->tKey.nFirst || (nFirst <= pEntry->tKey.nFirst && nSecond < pEntry->tKey.nSecond)))
        return pEntry->fValue;
    return 0.2f;
}
