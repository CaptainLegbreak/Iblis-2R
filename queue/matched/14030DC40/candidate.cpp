struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1413DD2B0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1413DD2B0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Entry_14030DC40
{
    unsigned long long nKey;        // 0x00
    String_1413DD2B0 tName;         // 0x08
    char unk0x20[0x10];
    String_1413DD2B0 tValue;        // 0x30
    char unk0x48[0x10];
};

// Destroys the entries in [pFirst, pLast): each frees its two strings.
// 0x000000014030DC40
void sub_000000014030DC40(Entry_14030DC40* pFirst, Entry_14030DC40* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_14030DC40();
}
