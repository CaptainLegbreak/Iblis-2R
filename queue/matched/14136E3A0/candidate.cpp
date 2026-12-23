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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Entry_14136E3A0
{
    char unk0x00[0x38];
    const String_140035890* pName;          // 0x38
};
struct Entries2_14136E3A0
{
    Entry_14136E3A0** ppItems;                      // 0x00
    int nItems;                             // 0x08
};
struct Iterator_14136E3A0
{
    Entry_14136E3A0* const* pp;
    Iterator_14136E3A0(Entry_14136E3A0* const* p) : pp(p) {}
    const Entry_14136E3A0& operator*() const { return **pp; }
    Iterator_14136E3A0& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_14136E3A0& t) const { return pp != t.pp; }
};
struct Info_14136E3A0
{
    char unk0x00[0x30];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38
    const String_140035890* pName;          // 0x40
    unsigned long long n48;                 // 0x48
    Entry_14136E3A0** ppEntries;           // 0x50
    int nEntries;                           // 0x58
    char unk0x5C[0x68 - 0x5C];
    const String_140035890* pTitle;         // 0x68
    bool b70;                               // 0x70
    bool b71;                               // 0x71
    int n74;                                // 0x74
    const String_140035890* pText;          // 0x78
    int n80;                                // 0x80

    Iterator_14136E3A0 begin() const { return ppEntries; }
    Iterator_14136E3A0 end() const { return ppEntries + nEntries; }
    bool HasText() const { return (aHasBits[0] >> 9) & 1; }
};
struct List_14136E3A0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    List_14136E3A0() : pData(nullptr), nCount(0), nCapacity(0) {}
};
struct Table_14136E3A0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_14136E3A0() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Entries_14136E3A0
{
    List_14136E3A0 tOrder;                 // 0x00
    Table_14136E3A0 tByName;               // 0x18

    void sub_0000000141371870(String_140035890 tName, const Entry_14136E3A0* pEntry);   // 0x0000000141371870
};
struct Base_14136E3A0
{
    virtual void Slot0();   // 0x000000014136E5B0
};
struct State_14136E3A0 : Base_14136E3A0
{
    unsigned long long nKey;                // 0x08
    bool b10;                               // 0x10
    bool b11;                               // 0x11
    unsigned long long n18;                 // 0x18
    int n20;                                // 0x20
    String_140035890 tName;                 // 0x28
    String_140035890 tTitle;                // 0x50
    String_140035890 tText;                 // 0x78
    int nA0;                                // 0xA0
    Entries_14136E3A0 tEntries;            // 0xA8

    State_14136E3A0(const Info_14136E3A0& t);
    void Slot0() override;   // 0x000000014136E5B0
};

// A group's state as the server describes it.
// 0x000000014136E3A0
State_14136E3A0::State_14136E3A0(const Info_14136E3A0& t)
    : nKey(t.nKey), b10(t.b70), b11(t.b71), n18(t.n48), n20(t.n74), tName(*t.pName), tTitle(*t.pTitle),
      tText(t.HasText() ? String_140035890(*t.pText) : String_140035890()), nA0(t.n80)
{
    for (const Entry_14136E3A0& tEntry : t)
    {
        tEntries.sub_0000000141371870(String_140035890(*tEntry.pName), &tEntry);
    }
}
