struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140B8F690
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140B8F690()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The value held by the optional: three buffers.
struct Value_140B8F690
{
    Buffer_140B8F690 tFirst;    // 0x00
    char aPad18[0x40];
    Buffer_140B8F690 tSecond;   // 0x58
    char aPad70[0x40];
    Buffer_140B8F690 tThird;    // 0xB0
    char aPadC8[0x88];
};

struct Optional_140B8F690
{
    Value_140B8F690 tValue;   // 0x00
    bool bHasValue;           // 0x150
};

// Destroys the held value, if any, and marks the optional empty.
// 0x0000000140B8F690
void sub_0000000140B8F690(Optional_140B8F690* pOptional)
{
    if (pOptional->bHasValue)
    {
        pOptional->tValue.~Value_140B8F690();
    }
    pOptional->bHasValue = false;
}
