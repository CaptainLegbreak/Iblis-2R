#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Entry_1412DF650
{
    char unk0x00[0x38];
    const String_1400357E0* pName;          // 0x38
};
struct Entries2_1412DF650
{
    Entry_1412DF650** ppItems;                      // 0x00
    int nItems;                             // 0x08
};
struct Iterator_1412DF650
{
    Entry_1412DF650* const* pp;
    Iterator_1412DF650(Entry_1412DF650* const* p) : pp(p) {}
    const Entry_1412DF650& operator*() const { return **pp; }
    Iterator_1412DF650& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_1412DF650& t) const { return pp != t.pp; }
};
struct Info_1412DF650
{
    char unk0x00[0x30];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38
    const String_1400357E0* pName;          // 0x40
    unsigned long long n48;                 // 0x48
    Entry_1412DF650** ppEntries;           // 0x50
    int nEntries;                           // 0x58
    char unk0x5C[0x68 - 0x5C];
    const String_1400357E0* pTitle;         // 0x68
    bool b70;                               // 0x70
    bool b71;                               // 0x71
    int n74;                                // 0x74
    const String_1400357E0* pText;          // 0x78
    int n80;                                // 0x80

    Iterator_1412DF650 begin() const { return ppEntries; }
    Iterator_1412DF650 end() const { return ppEntries + nEntries; }
    bool HasText() const { return (aHasBits[0] >> 9) & 1; }
};
struct List_1412DF650
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    List_1412DF650() : pData(nullptr), nCount(0), nCapacity(0) {}
};
struct Table_1412DF650
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_1412DF650() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Entries_1412DF650
{
    List_1412DF650 tOrder;                 // 0x00
    Table_1412DF650 tByName;               // 0x18

    void sub_00000001412E2B60(String_1400357E0 tName, const Entry_1412DF650* pEntry);   // 0x00000001412E2B60
};
struct Base_1412DF650
{
    virtual void Slot0();   // 0x00000001412DF860
};
struct State_1412DF650 : Base_1412DF650
{
    unsigned long long nKey;                // 0x08
    bool b10;                               // 0x10
    bool b11;                               // 0x11
    unsigned long long n18;                 // 0x18
    int n20;                                // 0x20
    String_1400357E0 tName;                 // 0x28
    String_1400357E0 tTitle;                // 0x50
    String_1400357E0 tText;                 // 0x78
    int nA0;                                // 0xA0
    Entries_1412DF650 tEntries;            // 0xA8

    State_1412DF650(const Info_1412DF650& t);
    void Slot0() override;   // 0x00000001412DF860
};

// A group's state as the server describes it.
// 0x00000001412DF650
State_1412DF650::State_1412DF650(const Info_1412DF650& t)
    : nKey(t.nKey), b10(t.b70), b11(t.b71), n18(t.n48), n20(t.n74), tName(*t.pName), tTitle(*t.pTitle),
      tText(t.HasText() ? String_1400357E0(*t.pText) : String_1400357E0()), nA0(t.n80)
{
    for (const Entry_1412DF650& tEntry : t)
    {
        tEntries.sub_00000001412E2B60(String_1400357E0(*tEntry.pName), &tEntry);
    }
}
