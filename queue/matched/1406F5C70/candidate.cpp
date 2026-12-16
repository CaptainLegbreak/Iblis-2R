struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1406F5C70
{
    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18

    ~String_1406F5C70()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_1406F5C70
{
    String_1406F5C70 tName;                                // 0x00
    unsigned char pad28[0xC8 - 0x28];
};

struct Owner_1406F5C70
{
    unsigned char pad00[0x38];
    Entry_1406F5C70* pBegin;                               // 0x38
    Entry_1406F5C70* pEnd;                                 // 0x40
};

// Destroys every entry of the owner's list and empties it.
// 0x00000001406F5C70
void sub_00000001406F5C70(Owner_1406F5C70* pThis)
{
    Entry_1406F5C70* pEnd = pThis->pEnd;
    for (Entry_1406F5C70* p = pThis->pBegin; p != pEnd; ++p)
        p->~Entry_1406F5C70();
    pThis->pEnd = pThis->pBegin;
}
