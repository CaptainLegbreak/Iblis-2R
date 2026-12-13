struct ShortString_141454C40
{
    union
    {
        char* pData;            // 0x00 when the capacity is 16 or more
        char aBuffer[16];       // 0x00 otherwise
    };
    unsigned long long nSize;       // 0x10
    unsigned long long nCapacity;   // 0x18
};

struct IntVector_141454C40
{
    int* pFirst;                    // 0x00
    int* pLast;                     // 0x08
    int* pEnd;                      // 0x10
};

struct Entry_141454C40
{
    ShortString_141454C40 tName;    // 0x00
    void* p20;                      // 0x20
    IntVector_141454C40 tValues;    // 0x28
};

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// 0x0000000141454C40
void sub_0000000141454C40(Entry_141454C40* pEntry)
{
    if (pEntry->tValues.pFirst)
    {
        sub_00000001407C3A90(pEntry->tValues.pFirst, (pEntry->tValues.pEnd - pEntry->tValues.pFirst) * sizeof(int));
        pEntry->tValues.pFirst = 0;
        pEntry->tValues.pLast = 0;
        pEntry->tValues.pEnd = 0;
    }
    if (pEntry->tName.nCapacity >= 16)
    {
        sub_00000001407C3A90(pEntry->tName.pData, pEntry->tName.nCapacity + 1);
    }
    pEntry->tName.nSize = 0;
    pEntry->tName.nCapacity = 15;
    pEntry->tName.aBuffer[0] = 0;
}
