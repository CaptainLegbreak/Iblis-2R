// iblis: std:c++17
// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Span_1408CF8A0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_1408CF8A0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    ConstSpan_1408CF8A0() {}
    ConstSpan_1408CF8A0(const Span_1408CF8A0& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Array_1408CF8A0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Span_1408CF8A0 ToSpan() const { return Span_1408CF8A0{ pData, nSize }; }
};
struct Range_1408CF8A0
{
    float aValues[6];
};
struct Owner_1408CF8A0;
struct Entry_1408CF8A0
{
    void* pUnknown00;                       // 0x00
    const Owner_1408CF8A0* pOwner;          // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_1408CF8A0 tRange;                 // 0x1C
    unsigned int nUnknown34;                // 0x34
    unsigned int nUnknown38;                // 0x38
    char aUnknown3C[0x0C];
    ConstSpan_1408CF8A0 tFirst;             // 0x48
    ConstSpan_1408CF8A0 tSecond;            // 0x58
};
struct EntryArray_1408CE160
{
    Entry_1408CF8A0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_00000001408CE160();   // 0x00000001408CE160
    Entry_1408CF8A0& Back() { return pData[nSize - 1]; }
};

struct Owner_1408CF8A0
{
    char aUnknown000[0x530];
    Array_1408CF8A0 tFirst;                         // 0x530
    Array_1408CF8A0 tSecond;                        // 0x540
    char aUnknown550[0x88];
    unsigned int nKind;                     // 0x5D8
    unsigned int nFlags;                    // 0x5DC
    Range_1408CF8A0 tRange;                         // 0x5E0
    char aUnknown5F8[0x114];
    unsigned int nUnknown70C;               // 0x70C
    unsigned int nUnknown710;               // 0x710

    bool AddEntry(EntryArray_1408CE160& tEntries) const;
};

// Adds one entry that describes this object; false when the array can't grow.
// 0x00000001408CF8A0
bool Owner_1408CF8A0::AddEntry(EntryArray_1408CE160& tEntries) const
{
    if (tEntries.sub_00000001408CE160().nValue == (*(Index*)&g_0000000141C48F60).nValue)
        return false;
    Entry_1408CF8A0& tEntry = tEntries.Back();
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
