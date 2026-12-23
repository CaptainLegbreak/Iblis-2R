// iblis: std:c++17
// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Span_140945330
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_140945330
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    ConstSpan_140945330() {}
    ConstSpan_140945330(const Span_140945330& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Array_140945330
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Span_140945330 ToSpan() const { return Span_140945330{ pData, nSize }; }
};
struct Range_140945330
{
    float aValues[6];
};
struct Owner_140945330;
struct Entry_140945330
{
    void* pUnknown00;                       // 0x00
    const Owner_140945330* pOwner;          // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_140945330 tRange;                 // 0x1C
    unsigned int nUnknown34;                // 0x34
    unsigned int nUnknown38;                // 0x38
    char aUnknown3C[0x0C];
    ConstSpan_140945330 tFirst;             // 0x48
    ConstSpan_140945330 tSecond;            // 0x58
};
struct EntryArray_14093F9D0
{
    Entry_140945330* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_000000014093F9D0();   // 0x000000014093F9D0
    Entry_140945330& Back() { return pData[nSize - 1]; }
};

struct Owner_140945330
{
    char aUnknown000[0x270];
    Array_140945330 tFirst;                         // 0x270
    Array_140945330 tSecond;                        // 0x280
    char aUnknown290[0x80];
    unsigned int nKind;                     // 0x310
    unsigned int nFlags;                    // 0x314
    Range_140945330 tRange;                         // 0x318
    char aUnknown330[0xC];
    unsigned int nUnknown33C;               // 0x33C
    unsigned int nUnknown340;               // 0x340

    bool AddEntry(EntryArray_14093F9D0& tEntries) const;
};

// Adds one entry that describes this object; false when the array can't grow.
// 0x0000000140945330
bool Owner_140945330::AddEntry(EntryArray_14093F9D0& tEntries) const
{
    if (tEntries.sub_000000014093F9D0().nValue == (*(Index*)&g_0000000141D38140).nValue)
        return false;
    Entry_140945330& tEntry = tEntries.Back();
    tEntry.pOwner = this;
    tEntry.nKind = nKind;
    tEntry.tRange = tRange;
    tEntry.tFirst = tFirst.ToSpan();
    tEntry.tSecond = tSecond.ToSpan();
    tEntry.nFlags = nFlags;
    tEntry.nUnknown34 = nUnknown33C;
    tEntry.nUnknown38 = nUnknown340;
    return true;
}
