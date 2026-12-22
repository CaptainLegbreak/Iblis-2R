struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Entry_1405B71B0;
void sub_00000001405B71B0(Entry_1405B71B0* pFirst, Entry_1405B71B0* pLast);   // 0x00000001405B71B0
void sub_000000014091C340(void* pData);   // 0x000000014091C340
// iblis: differs the image passes the item in rcx here (as in 0x1405B71B0 and 0x1405442A0)

struct Object_1405A28F0;
void sub_00000001405A32A0(Object_1405A28F0* pThis, Object_1405A28F0* pOther);   // 0x00000001405A32A0

struct Object_1405A28F0
{
    Entry_1405B71B0* pFirst;              // 0x00 (0x118-byte entries)
    long long pLast;                     // 0x08
    long long pCapacity;                    // 0x10
    String_140088E90 tSecond;                // 0x18
    char unk0x40[0xD0 - 0x40];
    String_140088E90 aThird;               // 0xD0
    char unk0xF8[0x118 - 0xF8];
    void* pOwned;                            // 0x118
};

// Move assignment: drops this record's entries and takes over the other's, moves the two strings across, then
// releases this record's item and takes the other's.
// 0x00000001405A2B90
Object_1405A28F0* sub_00000001405A2B90(Object_1405A28F0* pThis, Object_1405A28F0* pOther)
{
    if (pThis != pOther)
    {
        sub_00000001405B71B0(pThis->pFirst, (Entry_1405B71B0*)((char*)pThis->pFirst + pThis->pLast * 0x118));
        if (pThis->pCapacity >= 0)
        {
            void* pMemory = pThis->pFirst;
            sub_0000000140BB4BD0()->Free(pMemory);
            pThis->pFirst = nullptr;
        }
        sub_00000001405A32A0(pThis, pOther);
    }
    pThis->tSecond.MoveFrom(pOther->tSecond);
    pThis->aThird.MoveFrom(pOther->aThird);
    if (pThis->pOwned)
        sub_000000014091C340(pThis->pOwned);
    pThis->pOwned = pOther->pOwned;
    pOther->pOwned = nullptr;
    return pThis;
}
