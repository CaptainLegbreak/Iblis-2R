struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14067B290
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_14067B290()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_14067B290
{
    String_14067B290 tFirst;                        // 0x00
    String_14067B290 tSecond;                       // 0x28
    unsigned char pad50[0x2E8 - 0x50];
};

// Destroys a range of entries, each one's two strings.
// 0x000000014067B290
void sub_000000014067B290(Entry_14067B290* pFirst, Entry_14067B290* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_14067B290();
}
