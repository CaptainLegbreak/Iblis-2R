struct Key_14091E790
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};

struct Entry_14091E790
{
    Key_14091E790 tKey;                     // 0x00
    float fValue;                           // 0x08
};

struct Vector_14091E790
{
    Entry_14091E790* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

Entry_14091E790* sub_0000000140920B00(Vector_14091E790* pVector, const Key_14091E790* pKey);   // 0x0000000140920B00

struct Object_14091E790
{
    char unk0x000[0x138];
    Vector_14091E790 tEntries;              // 0x138
};

// Looks up the value stored for the (nFirst, nSecond) key in the sorted table at 0x138; 0.2 when absent.
// 0x000000014091E790
float sub_000000014091E790(Object_14091E790* pThis, int nFirst, int nSecond)
{
    Key_14091E790 tKey = { nFirst, nSecond };
    Vector_14091E790* pEntries = &pThis->tEntries;
    Entry_14091E790* pEnd = pEntries->pData + pEntries->nCount;
    Entry_14091E790* pEntry = sub_0000000140920B00(pEntries, &tKey);
    if (pEntry != pEnd && !(nFirst < pEntry->tKey.nFirst || (nFirst <= pEntry->tKey.nFirst && nSecond < pEntry->tKey.nSecond)))
        return pEntry->fValue;
    return 0.2f;
}
