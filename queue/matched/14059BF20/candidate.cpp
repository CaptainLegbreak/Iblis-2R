struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14059BF20
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_14059BF20()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_14059BF20
{
    String_14059BF20 tName;                                // 0x00
    unsigned char pad28[0x68 - 0x28];
};

struct Owner_14059BF20
{
    unsigned char pad00[0x38];
    Entry_14059BF20* pBegin;                               // 0x38
    Entry_14059BF20* pEnd;                                 // 0x40
};

// Destroys every entry of the owner's list and empties it.
// 0x000000014059BF20
void sub_000000014059BF20(Owner_14059BF20* pThis)
{
    Entry_14059BF20* pEnd = pThis->pEnd;
    for (Entry_14059BF20* p = pThis->pBegin; p != pEnd; ++p)
        p->~Entry_14059BF20();
    pThis->pEnd = pThis->pBegin;
}
