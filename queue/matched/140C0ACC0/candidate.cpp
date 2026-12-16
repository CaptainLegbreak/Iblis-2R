// Destroys an array of optional 0x98-byte entries (each engaged entry resets its five optional members), then frees
// the storage through the engine allocator when the array owns it and clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The engaged flag of an optional member; resetting it is all its destructor does.
struct Engaged_0000000140C0ACC0
{
    bool bEngaged;
    __forceinline ~Engaged_0000000140C0ACC0() { bEngaged = false; }
};

struct Value_0000000140C0ACC0
{
    char a00[0x40];
    Engaged_0000000140C0ACC0 t40;           // 0x40
    char a41[0x0F];
    Engaged_0000000140C0ACC0 t50;           // 0x50
    char a51[0x17];
    Engaged_0000000140C0ACC0 t68;           // 0x68
    char a69[0x0F];
    Engaged_0000000140C0ACC0 t78;           // 0x78
    char a79[0x0F];
    Engaged_0000000140C0ACC0 t88;           // 0x88
    char a89[0x07];
};

struct Entry_0000000140C0ACC0
{
    union
    {
        Value_0000000140C0ACC0 tValue;      // 0x00
    };
    bool bEngaged;                          // 0x90
    char a91[7];

    __forceinline ~Entry_0000000140C0ACC0()
    {
        if (bEngaged)
            tValue.~Value_0000000140C0ACC0();
        bEngaged = false;
    }
};

struct Array_0000000140C0ACC0
{
    Entry_0000000140C0ACC0* pData;          // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

// 0x0000000140C0ACC0
void sub_0000000140C0ACC0(Array_0000000140C0ACC0* pThis)
{
    Entry_0000000140C0ACC0* pEnd = pThis->pData + pThis->nSize;
    for (Entry_0000000140C0ACC0* p = pThis->pData; p != pEnd; ++p)
        p->~Entry_0000000140C0ACC0();
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = 0;
    }
}
