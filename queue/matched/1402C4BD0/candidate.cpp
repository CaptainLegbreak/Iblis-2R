struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14134E930
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_14134E930()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Entry_1402C4BD0
{
    unsigned long long nKey;        // 0x00
    String_14134E930 tName;         // 0x08
    char unk0x20[0x10];
    String_14134E930 tValue;        // 0x30
    char unk0x48[0x10];
};

// Destroys the entries in [pFirst, pLast): each frees its two strings.
// 0x00000001402C4BD0
void sub_00000001402C4BD0(Entry_1402C4BD0* pFirst, Entry_1402C4BD0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_1402C4BD0();
}
