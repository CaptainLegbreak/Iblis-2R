// Resets an optional value holding two owned arrays: when the value is present, frees the second array's storage
// and then the first's (only storage they own, capacity not negative), then marks the value absent.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140C0ADD0
{
    void* pData;                    // +0x00
    unsigned long long nCount;      // +0x08
    long long nCapacity;            // +0x10  negative: storage not owned
};

struct Optional_140C0ADD0
{
    Array_140C0ADD0 tFirst;         // +0x00
    char pad18[0x28 - 0x18];
    Array_140C0ADD0 tSecond;        // +0x28
    char pad40[0x50 - 0x40];
    bool bHasValue;                 // +0x50
};

inline void DestroyArray_140C0ADD0(Array_140C0ADD0* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

// 0x0000000140C0ADD0
void sub_0000000140C0ADD0(Optional_140C0ADD0* pOptional)
{
    if (pOptional->bHasValue)
    {
        DestroyArray_140C0ADD0(&pOptional->tSecond);
        DestroyArray_140C0ADD0(&pOptional->tFirst);
    }
    pOptional->bHasValue = false;
}
