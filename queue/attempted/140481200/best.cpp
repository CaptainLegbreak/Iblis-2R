struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Optional_140481200
{
    long long nValue;
    bool bHasValue;
    ~Optional_140481200() { bHasValue = false; }
};

struct Object_140481200
{
    Buffer tFirst;                          // 0x00
    unsigned char pad18[0x58 - 0x18];
    Buffer tSecond;                         // 0x58
    unsigned char pad70[0xB0 - 0x70];
    Buffer tThird;                          // 0xB0
    unsigned char padC8[0xE0 - 0xC8];
    Optional_140481200 tOptionalA;          // 0xE0
    Optional_140481200 tOptionalB;          // 0xF0
};

// Destructor: resets both optional members, then frees the three owned buffers in reverse order.
// 0x0000000140481200
void sub_0000000140481200(Object_140481200* pThis)
{
    pThis->~Object_140481200();
}
