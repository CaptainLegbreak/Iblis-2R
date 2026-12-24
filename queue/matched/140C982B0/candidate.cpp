// Clears an array of 0x38-byte entries: each entry frees its buffer through the engine allocator when it owns it,
// then the size is set to zero (the storage is kept).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_0000000140C982B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Buffer_0000000140C982B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Entry_0000000140C982B0
{
    char a00[0x10];
    Buffer_0000000140C982B0 tBuffer;        // 0x10
    char a28[0x10];
};

struct Array_0000000140C982B0
{
    Entry_0000000140C982B0* pData;          // 0x00
    unsigned long long nSize;               // 0x08
};

// 0x0000000140C982B0
void sub_0000000140C982B0(Array_0000000140C982B0* pThis)
{
    Entry_0000000140C982B0* pEnd = pThis->pData + pThis->nSize;
    for (Entry_0000000140C982B0* p = pThis->pData; p != pEnd; ++p)
        p->~Entry_0000000140C982B0();
    pThis->nSize = 0;
}
