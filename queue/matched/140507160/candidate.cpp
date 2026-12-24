struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The base string's move assignment (16-character buffer layout).
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300

    String_14025D300& operator=(String_14025D300&& other)
    {
        ((String_14007A040*)this)->MoveFrom(*(String_14007A040*)&other);
        return *this;
    }

    ~String_14025D300()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// A named entry: the name and a flag.
struct Entry_140507160
{
    String_14025D300 tName;                 // 0x00
    unsigned char nFlag;                    // 0xB8

    Entry_140507160(Entry_140507160&& tOther) : tName(static_cast<String_14025D300&&>(tOther.tName)), nFlag(tOther.nFlag) {}

    Entry_140507160& operator=(Entry_140507160&& tOther) = default;
};

struct List_140507160
{
    char unk0x00[0x38];
    Entry_140507160* pEntries;              // 0x38

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries through a temporary.
// 0x0000000140507160
void List_140507160::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140507160& tB = pEntries[nSecond];
    {
        Entry_140507160& tA = pEntries[nFirst];
        Entry_140507160 tTemp(static_cast<Entry_140507160&&>(tA));
        tA = static_cast<Entry_140507160&&>(tB);
        tB = static_cast<Entry_140507160&&>(tTemp);
    }
}
