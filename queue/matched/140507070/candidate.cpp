// Removes the entry at an index by moving the last entry into its place (unordered erase), then pops the back.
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
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity:63;
    unsigned long long bLocal:1;
    char aBuffer[16];
    void MoveFrom(String_14007A040& tOther); // 0x000000014007A040
};

struct Entry_140507070
{
    String_14025D300 tName;   // 0x00
    bool bFlag;   // 0xB8

    Entry_140507070(Entry_140507070&& tOther) : tName((String_14025D300&&)tOther.tName), bFlag(tOther.bFlag) {}
    Entry_140507070& operator=(Entry_140507070&& tOther)
    {
        ((String_14007A040&)tName).MoveFrom((String_14007A040&)tOther.tName);
        bFlag = tOther.bFlag;
        return *this;
    }
};

struct Entries_140507070
{
    char pad00[0x38];
    Entry_140507070* pBegin;   // 0x38
    Entry_140507070* pEnd;   // 0x40

    void sub_0000000140507070(unsigned long long nIndex);
};

// 0x0000000140507070
void Entries_140507070::sub_0000000140507070(unsigned long long nIndex)
{
    Entry_140507070 tLast((Entry_140507070&&)pEnd[-1]);
    pBegin[nIndex] = (Entry_140507070&&)tLast;
    pEnd[-1].tName.~String_14025D300();
    --pEnd;
}
