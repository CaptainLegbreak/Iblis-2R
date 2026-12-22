struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The base string's move assignment (16-character buffer layout).
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050

    String_1402A5050& operator=(String_1402A5050&& other)
    {
        ((String_140088E90*)this)->MoveFrom(*(String_140088E90*)&other);
        return *this;
    }

    ~String_1402A5050()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// A named entry: the name and a flag.
struct Entry_140575B70
{
    String_1402A5050 tName;                 // 0x00
    unsigned char nFlag;                    // 0xB8

    Entry_140575B70(Entry_140575B70&& tOther) : tName(static_cast<String_1402A5050&&>(tOther.tName)), nFlag(tOther.nFlag) {}

    Entry_140575B70& operator=(Entry_140575B70&& tOther) = default;
};

struct List_140575B70
{
    char unk0x00[0x38];
    Entry_140575B70* pEntries;              // 0x38

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries through a temporary.
// 0x0000000140575B70
void List_140575B70::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140575B70& tB = pEntries[nSecond];
    {
        Entry_140575B70& tA = pEntries[nFirst];
        Entry_140575B70 tTemp(static_cast<Entry_140575B70&&>(tA));
        tA = static_cast<Entry_140575B70&&>(tB);
        tB = static_cast<Entry_140575B70&&>(tTemp);
    }
}
