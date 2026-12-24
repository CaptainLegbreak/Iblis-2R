struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10  negative: the text is in aBuffer
    char aBuffer[0xA0];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// A named record of 0xC8 bytes: the name, three ints and three flags.
struct Record_140686330
{
    String_14025D300 tName;                 // 0x00
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    int nC0;                                // 0xC0
    bool bC4;                               // 0xC4
    bool bC5;                               // 0xC5
    bool bC6;                               // 0xC6

    Record_140686330(Record_140686330&& other)
        : tName(static_cast<String_14025D300&&>(other.tName)), nB8(other.nB8), nBC(other.nBC), nC0(other.nC0),
          bC4(other.bC4), bC5(other.bC5), bC6(other.bC6)
    {
    }
};
Record_140686330* sub_0000000140686330(Record_140686330* pThis, Record_140686330* pOther);   // 0x0000000140686330

struct Owner_1406860C0
{
    char pad00[0x38];
    Record_140686330* pFirst;               // 0x38
    Record_140686330* pLast;                // 0x40

    void sub_00000001406860C0(unsigned long long nIndex);
};

// Removes the record at the index by moving the last record into its place.
// 0x00000001406860C0
void Owner_1406860C0::sub_00000001406860C0(unsigned long long nIndex)
{
    Record_140686330 tLast(static_cast<Record_140686330&&>(pLast[-1]));
    sub_0000000140686330(&pFirst[nIndex], &tLast);
    pLast[-1].~Record_140686330();
    --pLast;
}
