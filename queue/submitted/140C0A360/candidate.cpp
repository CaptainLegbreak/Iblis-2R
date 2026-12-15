struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140C0A360
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C0A360()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The value held by the optional: three buffers.
struct Value_140C0A360
{
    Buffer_140C0A360 tFirst;    // 0x00
    char aPad18[0x40];
    Buffer_140C0A360 tSecond;   // 0x58
    char aPad70[0x40];
    Buffer_140C0A360 tThird;    // 0xB0
    char aPadC8[0x88];
};

struct Optional_140C0A360
{
    Value_140C0A360 tValue;   // 0x00
    bool bHasValue;           // 0x150
};

// Destroys the held value, if any, and marks the optional empty.
// 0x0000000140C0A360
void sub_0000000140C0A360(Optional_140C0A360* pOptional)
{
    if (pOptional->bHasValue)
    {
        pOptional->tValue.~Value_140C0A360();
    }
    pOptional->bHasValue = false;
}
