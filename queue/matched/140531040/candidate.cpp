struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140531040
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_140531040()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Entry_140531040
{
    String_140531040 tName;                                // 0x00
    unsigned char pad28[0x58 - 0x28];
};

struct Owner_140531040
{
    unsigned char pad00[0x38];
    Entry_140531040* pBegin;                               // 0x38
    Entry_140531040* pEnd;                                 // 0x40
};

// Destroys every entry of the owner's list and empties it.
// 0x0000000140531040
void sub_0000000140531040(Owner_140531040* pThis)
{
    Entry_140531040* pEnd = pThis->pEnd;
    for (Entry_140531040* p = pThis->pBegin; p != pEnd; ++p)
        p->~Entry_140531040();
    pThis->pEnd = pThis->pBegin;
}
