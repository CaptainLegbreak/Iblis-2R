struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014091E930(void* pObject);   // 0x000000014091E930
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct Buffer_405975B0
{
    void* pData;                    // 0x00
    char pad08[0x10 - 0x08];
    long long nHandle;              // 0x10
    char pad18[0x30 - 0x18];

    ~Buffer_405975B0()
    {
        if (nHandle >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_405975B0
{
    char pad00[0x10];
    Buffer_405975B0 tBuffer;        // 0x10
    char pad40[0xC8 - 0x40];
    void* pObject;                  // 0xC8

    ~Entry_405975B0()
    {
        if (pObject)
            sub_000000014091E930(pObject);
    }
};

// Destroys the entries in [pFirst, pLast).
// 0x00000001405975B0
void sub_00000001405975B0(Entry_405975B0* pFirst, Entry_405975B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_405975B0();
}
