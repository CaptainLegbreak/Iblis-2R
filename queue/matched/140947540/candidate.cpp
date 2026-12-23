// iblis: std:c++17
// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Span_140947540
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_140947540
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    ConstSpan_140947540() {}
    ConstSpan_140947540(const Span_140947540& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Array_140947540
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Span_140947540 ToSpan() const { return Span_140947540{ pData, nSize }; }
};
struct Range_140947540
{
    float aValues[6];
};
struct Owner_140947540;
struct Entry_140947540
{
    void* pUnknown00;                       // 0x00
    const Owner_140947540* pOwner;          // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_140947540 tRange;                 // 0x1C
    unsigned int nUnknown34;                // 0x34
    unsigned int nUnknown38;                // 0x38
    char aUnknown3C[0x0C];
    ConstSpan_140947540 tFirst;             // 0x48
    ConstSpan_140947540 tSecond;            // 0x58
};
struct EntryArray_14093F9D0
{
    Entry_140947540* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_000000014093F9D0();   // 0x000000014093F9D0
    Entry_140947540& Back() { return pData[nSize - 1]; }
};

struct Owner_140947540
{
    char aUnknown000[0x410];
    Array_140947540 tFirst;                         // 0x410
    Array_140947540 tSecond;                        // 0x420
    char aUnknown430[0x80];
    unsigned int nKind;                     // 0x4B0
    unsigned int nFlags;                    // 0x4B4
    Range_140947540 tRange;                         // 0x4B8
    char aUnknown4D0[0xC];
    unsigned int nUnknown4DC;               // 0x4DC
    unsigned int nUnknown4E0;               // 0x4E0

    bool AddEntry(EntryArray_14093F9D0& tEntries) const;
};

// Adds one entry that describes this object; false when the array can't grow.
// 0x0000000140947540
bool Owner_140947540::AddEntry(EntryArray_14093F9D0& tEntries) const
{
    if (tEntries.sub_000000014093F9D0().nValue == (*(Index*)&g_0000000141D38140).nValue)
        return false;
    Entry_140947540& tEntry = tEntries.Back();
    tEntry.pOwner = this;
    tEntry.nKind = nKind;
    tEntry.tRange = tRange;
    tEntry.tFirst = tFirst.ToSpan();
    tEntry.tSecond = tSecond.ToSpan();
    tEntry.nFlags = nFlags;
    tEntry.nUnknown34 = nUnknown4DC;
    tEntry.nUnknown38 = nUnknown4E0;
    return true;
}
