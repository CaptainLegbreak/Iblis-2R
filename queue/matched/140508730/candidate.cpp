struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Table_140508730
{
    void* pTable;                               // 0x00
    void* pFirst;                               // 0x08
    void* pSecond;                              // 0x10
    float fLoad;                                // 0x18

    Table_140508730(Table_140508730&& other)
        : pFirst(nullptr)
    {
        pTable = other.pTable;
        fLoad = other.fLoad;
        pSecond = other.pSecond;
        pFirst = other.pFirst;
        other.pSecond = nullptr;
        other.pFirst = nullptr;
    }
    ~Table_140508730() { Member_14006EFD0((D2BucketTable*)this); }
};

struct Entry_140508730
{
    String_14025D300 tName;                     // 0x00
    Table_140508730 tTable;                     // 0xB8

    Entry_140508730(Entry_140508730&& other)
        : tName(static_cast<String_14025D300&&>(other.tName)), tTable(static_cast<Table_140508730&&>(other.tTable)) {}
};

struct Object_14050EFB0;
Object_14050EFB0* sub_000000014050EFB0(Object_14050EFB0* pThis, Object_14050EFB0* pFrom);   // 0x000000014050EFB0

struct Pool_140508730
{
    char aPad00[0x38];
    Entry_140508730* pFirst;                    // 0x38
    Entry_140508730* pLast;                     // 0x40

    void SwapAndPop(unsigned long long nIndex);
};

// Removes an entry by moving the last one over it.
// 0x0000000140508730
void Pool_140508730::SwapAndPop(unsigned long long nIndex)
{
    Entry_140508730 tLast(static_cast<Entry_140508730&&>(pLast[-1]));
    sub_000000014050EFB0((Object_14050EFB0*)&pFirst[nIndex], (Object_14050EFB0*)&tLast);
    pLast[-1].~Entry_140508730();
    --pLast;
}
