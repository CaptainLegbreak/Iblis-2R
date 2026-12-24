struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14052D5F0
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_14052D5F0()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Entry_14052D5F0
{
    String_14052D5F0 tName;                                // 0x00
    unsigned char pad28[0x68 - 0x28];
};

struct Owner_14052D5F0
{
    unsigned char pad00[0x38];
    Entry_14052D5F0* pBegin;                               // 0x38
    Entry_14052D5F0* pEnd;                                 // 0x40
};

// Destroys every entry of the owner's list and empties it.
// 0x000000014052D5F0
void sub_000000014052D5F0(Owner_14052D5F0* pThis)
{
    Entry_14052D5F0* pEnd = pThis->pEnd;
    for (Entry_14052D5F0* p = pThis->pBegin; p != pEnd; ++p)
        p->~Entry_14052D5F0();
    pThis->pEnd = pThis->pBegin;
}
