// Looks the key up in the object's hash table (ICU style: returns 0 at once when the status already holds an
// error, sets error 0x10315 when the entry's value is 0).
struct HashTable_140ADC9A0
{
    void* pElements;                                    // +0x00
    int (*pfnKeyHasher)(const void* pKey);              // +0x08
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

struct Object_140ADC9A0
{
    unsigned char aUnknown00[0xD0];
    HashTable_140ADC9A0* pTable;                        // +0xD0
};

Element_140ADC9A0* sub_0000000141434DA0(HashTable_140ADC9A0* pTable, const void* pKey, int nHashCode);   // 0x0000000141434DA0

// 0x0000000140ADC9A0
int sub_0000000140ADC9A0(Object_140ADC9A0* pThis, const void* pKey, int* pStatus)
{
    if (*pStatus > 0)
        return 0;
    HashTable_140ADC9A0* pTable = pThis->pTable;
    int nValue = sub_0000000141434DA0(pTable, pKey, pTable->pfnKeyHasher(pKey))->tValue.nInteger;
    if (nValue == 0)
        *pStatus = 0x10315;
    return nValue;
}
