// Puts a key and value into an ICU-style hash table (a null pointer value removes the key instead); growing the
// table when past its high-water mark. On failure the key and value are handed to their deleters.
struct HashTable_140A62C10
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

void* sub_00000001413A6170(void* pOut, void* pKey);   // 0x00000001413A6170

// 0x00000001413A6200
HashToken_140A62C10 sub_00000001413A6200(HashTable_140A62C10* pTable, HashToken_140A62C10 tKey, HashToken_140A62C10 tValue, signed char nHint, int* pStatus)
{
    int nHashCode;
    Element_140A62C10* pElement;
    HashToken_140A62C10 tEmpty;
    if (*pStatus > 0)
        goto Error;
    if ((nHint & 2) && tValue.pPointer == 0)
    {
        HashToken_140A62C10 tRemoved;
        tRemoved.pPointer = sub_00000001413A6170(pTable, tKey.pPointer);
        return tRemoved;
    }
    if (pTable->nCount > pTable->nHighWaterMark)
    {
        _uhash_rehash(pTable, pStatus);
        if (*pStatus > 0)
            goto Error;
    }
    nHashCode = pTable->pfnKeyHasher(tKey.pPointer);
    pElement = sub_00000001413A5F70(pTable, tKey.pPointer, nHashCode);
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
    return sub_00000001413A5CF0(pTable, pElement, nHashCode & 0x7FFFFFFF, tKey, tValue);
Error:
    if (pTable->pfnKeyDeleter && tKey.pPointer)
        pTable->pfnKeyDeleter(tKey.pPointer);
    if (pTable->pfnValueDeleter && tValue.pPointer)
        pTable->pfnValueDeleter(tValue.pPointer);
    tEmpty.pPointer = 0;
    tEmpty.nInteger = 0;
    return tEmpty;
}
