struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_14008B440;
void sub_000000014008B440(Object_14008B440* pThis);   // 0x000000014008B440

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

struct OptionalBuffer_14008D240
{
    union { Buffer tValue; unsigned char aStorage[0x28]; };   // 0x00
    bool bHasValue;                                          // 0x28
    ~OptionalBuffer_14008D240()
    {
        if (bHasValue)
            tValue.~Buffer();
        bHasValue = false;
    }
};

struct OptionalLong_14008D240
{
    long long nValue;
    bool bHasValue;
    ~OptionalLong_14008D240() { bHasValue = false; }
};

struct OptionalInner_14008D240
{
    union { unsigned char aStorage[0x120]; long long nAlign; };   // 0x00
    bool bHasValue;                  // 0x120
    ~OptionalInner_14008D240()
    {
        if (bHasValue)
            sub_000000014008B440((Object_14008B440*)aStorage);
        bHasValue = false;
    }
};

struct OptionalInt_14008D240
{
    int nValue;
    bool bHasValue;
    ~OptionalInt_14008D240() { bHasValue = false; }
};

struct Object_14008D240
{
    unsigned long long nHeader;            // 0x00
    Buffer tFirst;                         // 0x08
    unsigned char pad20[0x30 - 0x20];
    OptionalBuffer_14008D240 tSecond;      // 0x30
    OptionalLong_14008D240 tThird;         // 0x60
    OptionalInner_14008D240 tInner;        // 0x70
    OptionalInt_14008D240 tLast;           // 0x198
};

// Destructor: resets the optional members in reverse order, then frees the owned buffer.
// 0x000000014008D240
void sub_000000014008D240(Object_14008D240* pThis)
{
    pThis->~Object_14008D240();
}
