struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140481200;
void sub_0000000140481200(Object_140481200* pThis);   // 0x0000000140481200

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

struct OptionalBuffer_140483EF0
{
    union { Buffer tValue; unsigned char aStorage[0x28]; };   // 0x00
    bool bHasValue;                                          // 0x28
    ~OptionalBuffer_140483EF0()
    {
        if (bHasValue)
            tValue.~Buffer();
        bHasValue = false;
    }
};

struct OptionalLong_140483EF0
{
    long long nValue;
    bool bHasValue;
    ~OptionalLong_140483EF0() { bHasValue = false; }
};

struct OptionalInner_140483EF0
{
    union { unsigned char aStorage[0x100]; long long nAlign; };   // 0x00
    bool bHasValue;                  // 0x120
    ~OptionalInner_140483EF0()
    {
        if (bHasValue)
            sub_0000000140481200((Object_140481200*)aStorage);
        bHasValue = false;
    }
};

struct OptionalInt_140483EF0
{
    int nValue;
    bool bHasValue;
    ~OptionalInt_140483EF0() { bHasValue = false; }
};

struct Object_140483EF0
{
    unsigned long long nHeader;            // 0x00
    Buffer tFirst;                         // 0x08
    unsigned char pad20[0x30 - 0x20];
    OptionalBuffer_140483EF0 tSecond;      // 0x30
    OptionalLong_140483EF0 tThird;         // 0x60
    OptionalInner_140483EF0 tInner;        // 0x70
    OptionalInt_140483EF0 tLast;           // 0x198
};

// Destructor: resets the optional members in reverse order, then frees the owned buffer.
// 0x0000000140483EF0
void sub_0000000140483EF0(Object_140483EF0* pThis)
{
    pThis->~Object_140483EF0();
}
