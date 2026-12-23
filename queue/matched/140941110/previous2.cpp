// iblis: std:c++17
// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Span_140941110
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_140941110
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    ConstSpan_140941110() {}
    ConstSpan_140941110(const Span_140941110& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Array_140941110
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Span_140941110 ToSpan() const { return Span_140941110{ pData, nSize }; }
};
struct Range_140941110
{
    float aValues[6];
};
struct Owner_140941110;
struct Entry_140941110
{
    void* pUnknown00;                       // 0x00
    const Owner_140941110* pOwner;          // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_140941110 tRange;                 // 0x1C
    unsigned int nUnknown34;                // 0x34
    unsigned int nUnknown38;                // 0x38
    char aUnknown3C[0x0C];
    ConstSpan_140941110 tFirst;             // 0x48
    ConstSpan_140941110 tSecond;            // 0x58
};
struct EntryArray_14093F9D0
{
    Entry_140941110* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_000000014093F9D0();   // 0x000000014093F9D0
    Entry_140941110& Back() { return pData[nSize - 1]; }
};

struct Owner_140941110
{
    char aUnknown000[0x530];
    Array_140941110 tFirst;                         // 0x530
    Array_140941110 tSecond;                        // 0x540
    char aUnknown550[0x88];
    unsigned int nKind;                     // 0x5D8
    unsigned int nFlags;                    // 0x5DC
    Range_140941110 tRange;                         // 0x5E0
    char aUnknown5F8[0x114];
    unsigned int nUnknown70C;               // 0x70C
    unsigned int nUnknown710;               // 0x710

    bool AddEntry(EntryArray_14093F9D0& tEntries) const;
};

// Adds one entry that describes this object; false when the array can't grow.
// 0x0000000140941110
bool Owner_140941110::AddEntry(EntryArray_14093F9D0& tEntries) const
{
    if (tEntries.sub_000000014093F9D0().nValue == (*(Index*)&g_0000000141D38140).nValue)
        return false;
    Entry_140941110& tEntry = tEntries.Back();
    tEntry.pOwner = this;
    tEntry.nKind = nKind;
    tEntry.tRange = tRange;
    tEntry.tFirst = tFirst.ToSpan();
    tEntry.tSecond = tSecond.ToSpan();
    tEntry.nFlags = nFlags;
    tEntry.nUnknown34 = nUnknown70C;
    tEntry.nUnknown38 = nUnknown710;
    return true;
}
