struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs the call passes the item to free in rcx, so it takes one pointer argument

struct Buffer_1405B71B0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_1405B71B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct OwnedPtr_1405B71B0
{
    void* pItem;
    ~OwnedPtr_1405B71B0() { if (pItem) sub_000000014091C340(pItem); }
};

struct Entry_1405B71B0
{
    char unk0x00[0x10];
    Buffer_1405B71B0 tFirst;                // 0x10
    char unk0x28[0xC8 - 0x28];
    Buffer_1405B71B0 tSecond;               // 0xC8
    char unk0xE0[0x110 - 0xE0];
    OwnedPtr_1405B71B0 tItem;               // 0x110
};

// 0x00000001405B71B0
void sub_00000001405B71B0(Entry_1405B71B0* pFirst, Entry_1405B71B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_1405B71B0();
}
