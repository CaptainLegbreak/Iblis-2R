struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1406AEC90
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    ~Array_1406AEC90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Member_1406AEC90;
void sub_000000014008D240(Member_1406AEC90* pThis);   // 0x000000014008D240
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Member_1406AEC90
{
    char aData[0x228 - 0x88];

    ~Member_1406AEC90() { sub_000000014008D240(this); }
};

struct Optional_1406AEC90
{
    union
    {
        Array_1406AEC90 tValue;             // 0x00
        char aStorage[0x50];
    };
    bool bHasValue;                         // 0x50

    ~Optional_1406AEC90()
    {
        if (bHasValue)
            tValue.~Array_1406AEC90();
        bHasValue = false;
    }
};

struct Element_1406AEC90
{
    Array_1406AEC90 tArray;                 // 0x00
    char pad18[0x28 - 0x18];
    Optional_1406AEC90 tOptional;           // 0x28
    char pad80[0x88 - 0x80];
    Member_1406AEC90 tMember;               // 0x88
};

// 0x00000001406AEC90
void sub_00000001406AEC90(Element_1406AEC90* pFirst, Element_1406AEC90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_1406AEC90();
}
