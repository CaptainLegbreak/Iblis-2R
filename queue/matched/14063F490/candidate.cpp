struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_14063F490
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    ~Array_14063F490()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Member_14063F490;
void sub_0000000140483EF0(Member_14063F490* pThis);   // 0x0000000140483EF0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Member_14063F490
{
    char aData[0x208 - 0x88];

    ~Member_14063F490() { sub_0000000140483EF0(this); }
};

struct Optional_14063F490
{
    union
    {
        Array_14063F490 tValue;             // 0x00
        char aStorage[0x50];
    };
    bool bHasValue;                         // 0x50

    ~Optional_14063F490()
    {
        if (bHasValue)
            tValue.~Array_14063F490();
        bHasValue = false;
    }
};

struct Element_14063F490
{
    Array_14063F490 tArray;                 // 0x00
    char pad18[0x28 - 0x18];
    Optional_14063F490 tOptional;           // 0x28
    char pad80[0x88 - 0x80];
    Member_14063F490 tMember;               // 0x88
};

// 0x000000014063F490
void sub_000000014063F490(Element_14063F490* pFirst, Element_14063F490* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_14063F490();
}
