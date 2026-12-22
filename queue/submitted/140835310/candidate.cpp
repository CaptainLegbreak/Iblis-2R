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

  // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
  __declspec(noalias)   String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (!bNotOwned)
        {
            // non-original: volatile read, keeps the load before the allocator call where the original has it
            char* p = *(char* volatile*)&pData;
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
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MoveFrom(String_140088E90& tOther); // 0x0000000140088E90
};

// An entry: its name, a value and a flag.
struct Entry_140835310
{
    String_1402A5050 tName;   // 0x00
    float fValue;             // 0xB8
    bool bFlag;               // 0xBC

    Entry_140835310(Entry_140835310&& tOther) : tName((String_1402A5050&&)tOther.tName)
    {
        bool b = tOther.bFlag;
        float f = tOther.fValue;
        fValue = f;
        bFlag = b;
    }
    Entry_140835310& operator=(Entry_140835310&& tOther)
    {
        ((String_140088E90&)tName).MoveFrom((String_140088E90&)tOther.tName);
        fValue = tOther.fValue;
        bFlag = tOther.bFlag;
        return *this;
    }
};

struct Entries_140835310
{
    char pad00[0x38];
    Entry_140835310* pBegin;   // 0x38
    Entry_140835310* pEnd;     // 0x40

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x0000000140835310
void Entries_140835310::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140835310& tFirst = pBegin[nFirst];
    Entry_140835310& tSecond = pBegin[nSecond];
    Entry_140835310 tTemp((Entry_140835310&&)tFirst);
    tFirst = (Entry_140835310&&)tSecond;
    tSecond = (Entry_140835310&&)tTemp;
}
