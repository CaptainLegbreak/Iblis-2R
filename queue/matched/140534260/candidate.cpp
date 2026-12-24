struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Entry_1405486E0;
void sub_00000001405486E0(Entry_1405486E0* pFirst, Entry_1405486E0* pLast);   // 0x00000001405486E0
void Release(void* pData);   // 0x00000001408AAD30
// iblis: differs the image passes the item in rcx here (as in 0x1405486E0 and 0x1404D5A00)

struct Array_140534970;
void sub_0000000140534970(Array_140534970* pThis, Array_140534970* pOther);   // 0x0000000140534970

struct Array_140534970
{
    Entry_1405486E0* pFirst;              // 0x00 (0x118-byte entries)
    long long pLast;                     // 0x08
    long long pCapacity;                    // 0x10
    String_14007A040 tSecond;                // 0x18
    char unk0x40[0xD0 - 0x40];
    String_14007A040 aThird;               // 0xD0
    char unk0xF8[0x118 - 0xF8];
    void* pOwned;                            // 0x118
};

// Move assignment: drops this record's entries and takes over the other's, moves the two strings across, then
// releases this record's item and takes the other's.
// 0x0000000140534260
Array_140534970* sub_0000000140534260(Array_140534970* pThis, Array_140534970* pOther)
{
    if (pThis != pOther)
    {
        sub_00000001405486E0(pThis->pFirst, (Entry_1405486E0*)((char*)pThis->pFirst + pThis->pLast * 0x118));
        if (pThis->pCapacity >= 0)
        {
            void* pMemory = pThis->pFirst;
            sub_0000000140B3AC60()->Free(pMemory);
            pThis->pFirst = nullptr;
        }
        sub_0000000140534970(pThis, pOther);
    }
    pThis->tSecond.MoveFrom(pOther->tSecond);
    pThis->aThird.MoveFrom(pOther->aThird);
    if (pThis->pOwned)
        Release(pThis->pOwned);
    pThis->pOwned = pOther->pOwned;
    pOther->pOwned = nullptr;
    return pThis;
}
