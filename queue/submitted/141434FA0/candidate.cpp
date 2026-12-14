// Removes the key from an ICU-style hash table and returns the removed value; shrinks the table when the count drops
// below its low-water mark.
struct HashTable_140ADC9A0
{
    void* pElements;                                    // +0x00
    int (*pfnKeyHasher)(const void* pKey);              // +0x08
    char aUnknown10[0x20];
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

static inline HashToken_140ADC9A0 RemoveElement_141434FA0(HashTable_140ADC9A0* pTable, Element_140ADC9A0* pElement)
{
    HashToken_140ADC9A0 tEmpty;
    tEmpty.pPointer = 0;
    tEmpty.nInteger = 0;
    --pTable->nCount;
    return sub_0000000141434B20(pTable, pElement, (int)0x80000000, tEmpty, tEmpty);
}

// 0x0000000141434FA0
void* sub_0000000141434FA0(void* pOut, void* pKey)
{
    HashTable_140ADC9A0* pTable = (HashTable_140ADC9A0*)pOut;
    HashToken_140ADC9A0 tResult;
    Element_140ADC9A0* pElement = sub_0000000141434DA0(pTable, pKey, pTable->pfnKeyHasher(pKey));
    tResult.pPointer = 0;
    if (!(pElement->nHashCode < 0))
    {
        tResult = RemoveElement_141434FA0(pTable, pElement);
        if (pTable->nCount < pTable->nLowWaterMark)
        {
            int nStatus = 0;
            sub_0000000141434EA0(pTable, &nStatus);
        }
    }
    return tResult.pPointer;
}
