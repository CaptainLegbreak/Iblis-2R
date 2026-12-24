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
struct Range_14136EBC0
{
    Entry_14136E3A0** ppItems;              // 0x00
    int nItems;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    Iterator_14136E3A0 begin() const { return ppItems; }
    Iterator_14136E3A0 end() const { return ppItems + nItems; }
};
struct Info_14136EBC0
{
    char unk0x00[0x38];
    unsigned long long nKey;                // 0x38
    Range_14136EBC0 tMembers;               // 0x40
    Range_14136EBC0 tEntries;               // 0x58
    bool b70;                               // 0x70
    int n74;                                // 0x74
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
struct Named_141371BB0
{
    List_14136E3A0 tOrder;                  // 0x00
    Table_14136E3A0 tByName;                // 0x18

    void sub_0000000141371BB0(const String_140035890& tName, const Entry_14136E3A0* pEntry);   // 0x0000000141371BB0
};
struct Base_14136E3A0
{
    virtual void Slot0();   // 0x000000014136E5B0
};
struct State_14136EBC0
{
    const void* pVtbl;                      // 0x00
    unsigned long long nKey;                // 0x08
    int n10;                                // 0x10
    bool b14;                               // 0x14
    Entries_14136E3A0 tEntries;             // 0x18
    Named_141371BB0 tMembers;               // 0x50

    State_14136EBC0(const Info_14136EBC0& t);
};
extern const void* g_00000001417FF340[];   // 0x00000001417FF340

// A group's members and entries as the server describes them.
// 0x000000014136EBC0
State_14136EBC0::State_14136EBC0(const Info_14136EBC0& t)
    : pVtbl(g_00000001417FF340), nKey(t.nKey), n10(t.n74), b14(t.b70)
{
    for (const Entry_14136E3A0& tEntry : t.tEntries)
        tEntries.sub_0000000141371870(String_140035890(*tEntry.pName), &tEntry);
    for (const Entry_14136E3A0& tEntry : t.tMembers)
        tMembers.sub_0000000141371BB0(*tEntry.pName, &tEntry);
}
