struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Optional_14008B440
{
    long long nValue;
    bool bHasValue;
    ~Optional_14008B440() { bHasValue = false; }
};

struct Object_14008B440
{
    Buffer tFirst;                          // 0x00
    unsigned char pad18[0x58 - 0x18];
    Buffer tSecond;                         // 0x58
    unsigned char pad70[0xB0 - 0x70];
    Buffer tThird;                          // 0xB0
    unsigned char padC8[0xE0 - 0xC8];
    Optional_14008B440 tOptionalA;          // 0xE0
    Optional_14008B440 tOptionalB;          // 0xF0
};

// Destructor: resets both optional members, then frees the three owned buffers in reverse order.
// 0x000000014008B440
void sub_000000014008B440(Object_14008B440* pThis)
{
    pThis->~Object_14008B440();
}
