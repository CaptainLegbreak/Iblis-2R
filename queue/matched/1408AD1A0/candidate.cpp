struct Entry_1408AF510
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};

struct Entry_1408AD1A0
{
    Entry_1408AF510 tKey;                     // 0x00
    float fValue;                           // 0x08
};

struct Array_1408AF510
{
    Entry_1408AD1A0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

Entry_1408AF510* sub_00000001408AF510(Array_1408AF510* pArray, const Entry_1408AF510* pKey);   // 0x00000001408AF510

struct Object_1408AD1A0
{
    char unk0x000[0x138];
    Array_1408AF510 tEntries;              // 0x138
};

// Looks up the value stored for the (nFirst, nSecond) key in the sorted table at 0x138; 0.2 when absent.
// 0x00000001408AD1A0
float sub_00000001408AD1A0(Object_1408AD1A0* pThis, int nFirst, int nSecond)
{
    Entry_1408AF510 tKey = { nFirst, nSecond };
    Array_1408AF510* pEntries = &pThis->tEntries;
    Entry_1408AD1A0* pEnd = pEntries->pData + pEntries->nCount;
    Entry_1408AD1A0* pEntry = ((Entry_1408AD1A0*)sub_00000001408AF510(pEntries, &tKey));
    if (pEntry != pEnd && !(nFirst < pEntry->tKey.nFirst || (nFirst <= pEntry->tKey.nFirst && nSecond < pEntry->tKey.nSecond)))
        return pEntry->fValue;
    return 0.2f;
}
