// iblis: std:c++17
extern "C" void _mm_mfence(void);
#pragma intrinsic(_mm_mfence)

struct RelativeArray_140B73590
{
    int nOffset;                   // self-relative offset to the first element

    int* Get() { return (int*)((char*)this + nOffset); }
    int& operator[](unsigned long long nIndex) { return Get()[nIndex]; }
};

struct Table_140B73590
{
    volatile int nReady;           // 0x00
    int nActive;                   // 0x04: set and not in state 2
    int nUsed;                     // 0x08: set
    unsigned int nSkip;            // 0x0C: slot cleared first
    char pad10[8];
    unsigned int nCount;           // 0x18
    RelativeArray_140B73590 tValues;   // 0x1C
    char pad20[4];
    RelativeArray_140B73590 tStates;   // 0x24
};

// Clears one slot, then counts the set slots and those not in state 2, and publishes the table as ready.
// 0x0000000140B73590
void sub_0000000140B73590(Table_140B73590* pTable)
{
    pTable->tValues[pTable->nSkip] = 0;
    int nUsed = 0;
    int nActive = 0;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (pTable->tValues[i] != 0)
        {
            ++nUsed;
            if (pTable->tStates[i] != 2)
                ++nActive;
        }
    }
    pTable->nUsed = nUsed;
    pTable->nActive = nActive;
    _mm_mfence();
    pTable->nReady = 1;
    _mm_mfence();
}
