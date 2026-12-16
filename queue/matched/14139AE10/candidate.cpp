typedef unsigned long long size_t;
extern "C" void* memset(void* pDest, int nValue, size_t nCount);
#pragma intrinsic(memset)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Value_14139AE10
{
    void* pData;            // 0x00
    void* pExtra;           // 0x08
    long long nType;        // 0x10, only the low 32 bits are tested
};

struct Entry_14139AE10
{
    void* pName;            // 0x00
    unsigned long long nNameLength;   // 0x08
    long long nNameCapacity;          // 0x10, negative: storage not owned
    char aInline[0x10];     // 0x18
    Value_14139AE10 tValue; // 0x28
};

// Destroys the entries in [pFirst, pLast): frees an owned type-3 value and resets it, then frees the owned name.
// 0x000000014139AE10
void sub_000000014139AE10(Entry_14139AE10* pFirst, Entry_14139AE10* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Value_14139AE10* pValue = &pFirst->tValue;
        if ((int)pValue->nType == 3 && pValue->pData)
            sub_0000000140BB4BD0()->Free(pValue->pData);
        memset(pValue, 0, sizeof(*pValue));
        if (pFirst->nNameCapacity >= 0)
        {
            void* pMemory = pFirst->pName;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
}
