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

  // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
  __declspec(noalias)   String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (!bNotOwned)
        {
            // non-original: volatile read, keeps the load before the allocator call where the original has it
            char* p = *(char* volatile*)&pData;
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
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void MoveFrom(String_14007A040& tOther); // 0x000000014007A040
};

// An entry: its name, a value and a flag.
struct Entry_1407C4150
{
    String_14025D300 tName;   // 0x00
    float fValue;             // 0xB8
    bool bFlag;               // 0xBC

    Entry_1407C4150(Entry_1407C4150&& tOther) : tName((String_14025D300&&)tOther.tName)
    {
        bool b = tOther.bFlag;
        float f = tOther.fValue;
        fValue = f;
        bFlag = b;
    }
    Entry_1407C4150& operator=(Entry_1407C4150&& tOther)
    {
        ((String_14007A040&)tName).MoveFrom((String_14007A040&)tOther.tName);
        fValue = tOther.fValue;
        bFlag = tOther.bFlag;
        return *this;
    }
};

struct Entries_1407C4150
{
    char pad00[0x38];
    Entry_1407C4150* pBegin;   // 0x38
    Entry_1407C4150* pEnd;     // 0x40

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x00000001407C4150
void Entries_1407C4150::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1407C4150& tFirst = pBegin[nFirst];
    Entry_1407C4150& tSecond = pBegin[nSecond];
    Entry_1407C4150 tTemp((Entry_1407C4150&&)tFirst);
    tFirst = (Entry_1407C4150&&)tSecond;
    tSecond = (Entry_1407C4150&&)tTemp;
}
