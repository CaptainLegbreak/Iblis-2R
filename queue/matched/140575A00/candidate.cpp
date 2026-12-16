struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140575A00
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_140575A00()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_140575A00
{
    String_140575A00 tName;                                // 0x00
    unsigned char pad28[0xC0 - 0x28];
};

struct Owner_140575A00
{
    unsigned char pad00[0x38];
    Entry_140575A00* pBegin;                               // 0x38
    Entry_140575A00* pEnd;                                 // 0x40
};

// Destroys every entry of the owner's list and empties it.
// 0x0000000140575A00
void sub_0000000140575A00(Owner_140575A00* pThis)
{
    Entry_140575A00* pEnd = pThis->pEnd;
    for (Entry_140575A00* p = pThis->pBegin; p != pEnd; ++p)
        p->~Entry_140575A00();
    pThis->pEnd = pThis->pBegin;
}
