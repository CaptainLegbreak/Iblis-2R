// Puts a key and value into an ICU-style hash table (a null pointer value removes the key instead); growing the
// table when past its high-water mark. On failure the key and value are handed to their deleters.
struct HashTable_140ADC9A0
{
    void* pElements;                                    // +0x00
    int (*pfnKeyHasher)(const void* pKey);              // +0x08
    char aUnknown10[0x10];
    void (*pfnKeyDeleter)(void* pKey);                  // +0x20
    void (*pfnValueDeleter)(void* pValue);              // +0x28
    int nCount;                                         // +0x30
    int nLength;                                        // +0x34
    int nHighWaterMark;                                 // +0x38
    int nLowWaterMark;                                  // +0x3C
};

union HashToken_140ADC9A0
{
    void* pPointer;
    int nInteger;
};

struct Element_140ADC9A0
{
    int nHashCode;                                      // +0x00
    HashToken_140ADC9A0 tValue;                         // +0x08
    HashToken_140ADC9A0 tKey;                           // +0x10
};

Element_140ADC9A0* sub_0000000141434DA0(HashTable_140ADC9A0* pTable, const void* pKey, int nHashCode);   // 0x0000000141434DA0
HashToken_140ADC9A0 sub_0000000141434B20(HashTable_140ADC9A0* pTable, Element_140ADC9A0* pElement, int nHashCode, HashToken_140ADC9A0 tKey, HashToken_140ADC9A0 tValue);   // 0x0000000141434B20
void sub_0000000141434EA0(HashTable_140ADC9A0* pTable, int* pStatus);   // 0x0000000141434EA0

void* sub_0000000141434FA0(void* pOut, void* pKey);   // 0x0000000141434FA0

// 0x0000000141435030
HashToken_140ADC9A0 sub_0000000141435030(HashTable_140ADC9A0* pTable, HashToken_140ADC9A0 tKey, HashToken_140ADC9A0 tValue, signed char nHint, int* pStatus)
{
    int nHashCode;
    Element_140ADC9A0* pElement;
    HashToken_140ADC9A0 tEmpty;
    if (*pStatus > 0)
        goto Error;
    if ((nHint & 2) && tValue.pPointer == 0)
    {
        HashToken_140ADC9A0 tRemoved;
        tRemoved.pPointer = sub_0000000141434FA0(pTable, tKey.pPointer);
        return tRemoved;
    }
    if (pTable->nCount > pTable->nHighWaterMark)
    {
        sub_0000000141434EA0(pTable, pStatus);
        if (*pStatus > 0)
            goto Error;
    }
    nHashCode = pTable->pfnKeyHasher(tKey.pPointer);
    pElement = sub_0000000141434DA0(pTable, tKey.pPointer, nHashCode);
    if (pElement->nHashCode < 0)
    {
        ++pTable->nCount;
        if (pTable->nCount == pTable->nLength)
        {
            --pTable->nCount;
            *pStatus = 7;
            goto Error;
        }
    }
    return sub_0000000141434B20(pTable, pElement, nHashCode & 0x7FFFFFFF, tKey, tValue);
Error:
    if (pTable->pfnKeyDeleter && tKey.pPointer)
        pTable->pfnKeyDeleter(tKey.pPointer);
    if (pTable->pfnValueDeleter && tValue.pPointer)
        pTable->pfnValueDeleter(tValue.pPointer);
    tEmpty.pPointer = 0;
    tEmpty.nInteger = 0;
    return tEmpty;
}
