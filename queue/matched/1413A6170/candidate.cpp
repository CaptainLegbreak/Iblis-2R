// Removes the key from an ICU-style hash table and returns the removed value; shrinks the table when the count drops
// below its low-water mark.
struct HashTable_140A62C10
{
    void* pElements;                                    // +0x00
    int (*pfnKeyHasher)(const void* pKey);              // +0x08
    char aUnknown10[0x20];
    int nCount;                                         // +0x30
    int nLength;                                        // +0x34
    int nHighWaterMark;                                 // +0x38
    int nLowWaterMark;                                  // +0x3C
};

union HashToken_140A62C10
{
    void* pPointer;
    int nInteger;
};

struct Element_140A62C10
{
    int nHashCode;                                      // +0x00
    HashToken_140A62C10 tValue;                         // +0x08
    HashToken_140A62C10 tKey;                           // +0x10
};

Element_140A62C10* sub_00000001413A5F70(HashTable_140A62C10* pTable, const void* pKey, int nHashCode);   // 0x00000001413A5F70
HashToken_140A62C10 sub_00000001413A5CF0(HashTable_140A62C10* pTable, Element_140A62C10* pElement, int nHashCode, HashToken_140A62C10 tKey, HashToken_140A62C10 tValue);   // 0x00000001413A5CF0
void _uhash_rehash(HashTable_140A62C10* pTable, int* pStatus);   // 0x00000001413A6070

static inline HashToken_140A62C10 RemoveElement_1413A6170(HashTable_140A62C10* pTable, Element_140A62C10* pElement)
{
    HashToken_140A62C10 tEmpty;
    tEmpty.pPointer = 0;
    tEmpty.nInteger = 0;
    --pTable->nCount;
    return sub_00000001413A5CF0(pTable, pElement, (int)0x80000000, tEmpty, tEmpty);
}

// 0x00000001413A6170
void* sub_00000001413A6170(void* pOut, void* pKey)
{
    HashTable_140A62C10* pTable = (HashTable_140A62C10*)pOut;
    HashToken_140A62C10 tResult;
    Element_140A62C10* pElement = sub_00000001413A5F70(pTable, pKey, pTable->pfnKeyHasher(pKey));
    tResult.pPointer = 0;
    if (!(pElement->nHashCode < 0))
    {
        tResult = RemoveElement_1413A6170(pTable, pElement);
        if (pTable->nCount < pTable->nLowWaterMark)
        {
            int nStatus = 0;
            _uhash_rehash(pTable, &nStatus);
        }
    }
    return tResult.pPointer;
}
