struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14059F970
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_14059F970()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_14059F970
{
    String_14059F970 tName;                                // 0x00
    unsigned char pad28[0x58 - 0x28];
};

struct Owner_14059F970
{
    unsigned char pad00[0x38];
    Entry_14059F970* pBegin;                               // 0x38
    Entry_14059F970* pEnd;                                 // 0x40
};

// Destroys every entry of the owner's list and empties it.
// 0x000000014059F970
void sub_000000014059F970(Owner_14059F970* pThis)
{
    Entry_14059F970* pEnd = pThis->pEnd;
    for (Entry_14059F970* p = pThis->pBegin; p != pEnd; ++p)
        p->~Entry_14059F970();
    pThis->pEnd = pThis->pBegin;
}
