// iblis: std:c++17
// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Span_140940BD0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_140940BD0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    ConstSpan_140940BD0() {}
    ConstSpan_140940BD0(const Span_140940BD0& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Array_140940BD0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Span_140940BD0 ToSpan() const { return Span_140940BD0{ pData, nSize }; }
};
struct Range_140940BD0
{
    float aValues[6];
};
struct Owner_140940BD0;
struct Entry_140940BD0
{
    void* pUnknown00;                       // 0x00
    const Owner_140940BD0* pOwner;          // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_140940BD0 tRange;                 // 0x1C
    unsigned int nUnknown34;                // 0x34
    unsigned int nUnknown38;                // 0x38
    char aUnknown3C[0x0C];
    ConstSpan_140940BD0 tFirst;             // 0x48
    ConstSpan_140940BD0 tSecond;            // 0x58
};
struct EntryArray_14093F9D0
{
    Entry_140940BD0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_000000014093F9D0();   // 0x000000014093F9D0
    Entry_140940BD0& Back() { return pData[nSize - 1]; }
};

struct Owner_140940BD0
{
    char aUnknown000[0x270];
    Array_140940BD0 tFirst;                         // 0x270
    Array_140940BD0 tSecond;                        // 0x280
    char aUnknown290[0x88];
    unsigned int nKind;                     // 0x318
    unsigned int nFlags;                    // 0x31C
    Range_140940BD0 tRange;                         // 0x320
    char aUnknown338[0x114];
    unsigned int nUnknown44C;               // 0x44C
    unsigned int nUnknown450;               // 0x450

    bool AddEntry(EntryArray_14093F9D0& tEntries) const;
};

// Adds one entry that describes this object; false when the array can't grow.
// 0x0000000140940BD0
bool Owner_140940BD0::AddEntry(EntryArray_14093F9D0& tEntries) const
{
    if (tEntries.sub_000000014093F9D0().nValue == (*(Index*)&g_0000000141D38140).nValue)
        return false;
    Entry_140940BD0& tEntry = tEntries.Back();
    tEntry.pOwner = this;
    tEntry.nKind = nKind;
    tEntry.tRange = tRange;
    tEntry.tFirst = tFirst.ToSpan();
    tEntry.tSecond = tSecond.ToSpan();
    tEntry.nFlags = nFlags;
    tEntry.nUnknown34 = nUnknown44C;
    tEntry.nUnknown38 = nUnknown450;
    return true;
}
