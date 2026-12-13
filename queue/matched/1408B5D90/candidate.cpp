struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1408B5D90
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_1408B5D90()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_1408B5D90
{
    String_1408B5D90 tName;                                // 0x00
    unsigned char pad28[0xB8 - 0x28];
};

struct Owner_1408B5D90
{
    unsigned char pad00[0x38];
    Entry_1408B5D90* pBegin;                               // 0x38
    Entry_1408B5D90* pEnd;                                 // 0x40
};

// Destroys every entry of the owner's list and empties it.
// 0x00000001408B5D90
void sub_00000001408B5D90(Owner_1408B5D90* pThis)
{
    Entry_1408B5D90* pEnd = pThis->pEnd;
    for (Entry_1408B5D90* p = pThis->pBegin; p != pEnd; ++p)
        p->~Entry_1408B5D90();
    pThis->pEnd = pThis->pBegin;
}
