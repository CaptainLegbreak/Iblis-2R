// Looks the key up in the object's hash table (ICU style: returns 0 at once when the status already holds an
// error, sets error 0x10315 when the entry's value is 0).
struct HashTable_140A62C10
{
    void* pElements;                                    // +0x00
    int (*pfnKeyHasher)(const void* pKey);              // +0x08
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

struct Object_140A62C10
{
    unsigned char aUnknown00[0xD0];
    HashTable_140A62C10* pTable;                        // +0xD0
};

Element_140A62C10* sub_00000001413A5F70(HashTable_140A62C10* pTable, const void* pKey, int nHashCode);   // 0x00000001413A5F70

// 0x0000000140A62C10
int sub_0000000140A62C10(Object_140A62C10* pThis, const void* pKey, int* pStatus)
{
    if (*pStatus > 0)
        return 0;
    HashTable_140A62C10* pTable = pThis->pTable;
    int nValue = sub_00000001413A5F70(pTable, pKey, pTable->pfnKeyHasher(pKey))->tValue.nInteger;
    if (nValue == 0)
        *pStatus = 0x10315;
    return nValue;
}
