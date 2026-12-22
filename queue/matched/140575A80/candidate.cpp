// Removes the entry at an index by moving the last entry into its place (unordered erase), then pops the back.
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
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity:63;
    unsigned long long bLocal:1;
    char aBuffer[16];
    void MoveFrom(String_140088E90& tOther); // 0x0000000140088E90
};

struct Entry_140575A80
{
    String_1402A5050 tName;   // 0x00
    bool bFlag;   // 0xB8

    Entry_140575A80(Entry_140575A80&& tOther) : tName((String_1402A5050&&)tOther.tName), bFlag(tOther.bFlag) {}
    Entry_140575A80& operator=(Entry_140575A80&& tOther)
    {
        ((String_140088E90&)tName).MoveFrom((String_140088E90&)tOther.tName);
        bFlag = tOther.bFlag;
        return *this;
    }
};

struct Entries_140575A80
{
    char pad00[0x38];
    Entry_140575A80* pBegin;   // 0x38
    Entry_140575A80* pEnd;   // 0x40

    void sub_0000000140575A80(unsigned long long nIndex);
};

// 0x0000000140575A80
void Entries_140575A80::sub_0000000140575A80(unsigned long long nIndex)
{
    Entry_140575A80 tLast((Entry_140575A80&&)pEnd[-1]);
    pBegin[nIndex] = (Entry_140575A80&&)tLast;
    pEnd[-1].tName.~String_1402A5050();
    --pEnd;
}
