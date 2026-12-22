struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10  negative: the text is in aBuffer
    char aBuffer[0xA0];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// A named record of 0xC8 bytes: the name, three ints and three flags.
struct Record_1406F5F60
{
    String_1402A5050 tName;                 // 0x00
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    int nC0;                                // 0xC0
    bool bC4;                               // 0xC4
    bool bC5;                               // 0xC5
    bool bC6;                               // 0xC6

    Record_1406F5F60(Record_1406F5F60&& other)
        : tName(static_cast<String_1402A5050&&>(other.tName)), nB8(other.nB8), nBC(other.nBC), nC0(other.nC0),
          bC4(other.bC4), bC5(other.bC5), bC6(other.bC6)
    {
    }
};
Record_1406F5F60* sub_00000001406F5F60(Record_1406F5F60* pThis, Record_1406F5F60* pOther);   // 0x00000001406F5F60

struct Owner_1406F5CF0
{
    char pad00[0x38];
    Record_1406F5F60* pFirst;               // 0x38
    Record_1406F5F60* pLast;                // 0x40

    void sub_00000001406F5CF0(unsigned long long nIndex);
};

// Removes the record at the index by moving the last record into its place.
// 0x00000001406F5CF0
void Owner_1406F5CF0::sub_00000001406F5CF0(unsigned long long nIndex)
{
    Record_1406F5F60 tLast(static_cast<Record_1406F5F60&&>(pLast[-1]));
    sub_00000001406F5F60(&pFirst[nIndex], &tLast);
    pLast[-1].~Record_1406F5F60();
    --pLast;
}
