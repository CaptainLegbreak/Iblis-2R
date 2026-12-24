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
struct Range_1412DFEC0
{
    Entry_1412DF650** ppItems;              // 0x00
    int nItems;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Iterator_1412DF650 begin() const { return ppItems; }
    Iterator_1412DF650 end() const { return ppItems + nItems; }
};
struct Info_1412DFEC0
{
    char unk0x00[0x38];
    unsigned long long nKey;                // 0x38
    Range_1412DFEC0 tMembers;               // 0x40
    Range_1412DFEC0 tEntries;               // 0x58
    bool b70;                               // 0x70
    int n74;                                // 0x74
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
struct Named_1412E2EA0
{
    List_1412DF650 tOrder;                  // 0x00
    Table_1412DF650 tByName;                // 0x18

    void sub_00000001412E2EA0(const String_1400357E0& tName, const Entry_1412DF650* pEntry);   // 0x00000001412E2EA0
};
struct Base_1412DF650
{
    virtual void Slot0();   // 0x00000001412DF860
};
struct State_1412DFEC0
{
    const void* pVtbl;                      // 0x00
    unsigned long long nKey;                // 0x08
    int n10;                                // 0x10
    bool b14;                               // 0x14
    Entries_1412DF650 tEntries;             // 0x18
    Named_1412E2EA0 tMembers;               // 0x50

    State_1412DFEC0(const Info_1412DFEC0& t);
};
extern const void* g_00000001417122C8[];   // 0x00000001417122C8

// A group's members and entries as the server describes them.
// 0x00000001412DFEC0
State_1412DFEC0::State_1412DFEC0(const Info_1412DFEC0& t)
    : pVtbl(g_00000001417122C8), nKey(t.nKey), n10(t.n74), b14(t.b70)
{
    for (const Entry_1412DF650& tEntry : t.tEntries)
        tEntries.sub_00000001412E2B60(String_1400357E0(*tEntry.pName), &tEntry);
    for (const Entry_1412DF650& tEntry : t.tMembers)
        tMembers.sub_00000001412E2EA0(*tEntry.pName, &tEntry);
}
