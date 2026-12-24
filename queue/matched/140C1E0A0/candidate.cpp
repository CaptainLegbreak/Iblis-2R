#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x20];                     // 0x18

    ~String_140035890()
    {
        if (!bNotOwned)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
String_140035890* sub_00000001401716A0(String_140035890* pString, const char* pText);   // 0x00000001401716A0

struct Result_140C20CA0
{
    void* aData[2];

    ~Result_140C20CA0();
};
Result_140C20CA0 sub_0000000140C20CA0(const char* const& szText);   // 0x0000000140C20CA0

// A leaderboard id paired with its display name.
struct NamedId_140C1E0A0
{
    unsigned long long nId;                 // 0x00
    String_140035890 tName;                 // 0x08

    NamedId_140C1E0A0(unsigned long long nId_, const char* pName) : nId(nId_)
    {
        sub_00000001401716A0(&tName, pName);
    }
};

struct Entry_140C1E0A0
{
    char pad0[0x10];
    int nState;                             // 0x10
    char pad14[0x0C];
    unsigned long long nId;                 // 0x20
    char pad28[0x68];
    Result_140C20CA0 tName;                 // 0x90
    char padA0[0x50];
};

struct Board_140C1E0A0
{
    char pad0[0x20];
    unsigned long long nCount;              // 0x20
    char pad28[0x18];
    Entry_140C1E0A0 aEntries[1];            // 0x40
};

inline const char* TEXT_Find(const char* pKey, unsigned long long nLength)
{
    StringView_1401EB9D0 tKey(pKey, nLength);
    return static_cast<const char*>(sub_00000001404C3C50(&tKey));
}

inline void SetName(Entry_140C1E0A0& tEntry, const char* pName)
{
    new (&tEntry.tName) Result_140C20CA0(sub_0000000140C20CA0(pName));
}

// 0x0000000140C1E0A0
void sub_0000000140C1E0A0(void* pUnused, Board_140C1E0A0* pBoard, unsigned long long nIndex)
{
    const char* pName = TEXT_Find("UnknownLeaderboardName", 0x16);
    SetName(pBoard->aEntries[nIndex], pName);
    pBoard->aEntries[nIndex].nState = 3;
    ++pBoard->nCount;
    NamedId_140C1E0A0 tNamed(pBoard->aEntries[nIndex].nId, TEXT_Find("UnknownLeaderboardName", 0x16));
}
