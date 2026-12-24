// iblis: std:c++17
// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Span_1408D4A10
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_1408D4A10
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    ConstSpan_1408D4A10() {}
    ConstSpan_1408D4A10(const Span_1408D4A10& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Array_1408D4A10
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Span_1408D4A10 ToSpan() const { return Span_1408D4A10{ pData, nSize }; }
};
struct Range_1408D4A10
{
    float aValues[6];
};
struct Owner_1408D4A10;
struct Entry_1408D4A10
{
    void* pUnknown00;                       // 0x00
    const Owner_1408D4A10* pOwner;          // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_1408D4A10 tRange;                 // 0x1C
    unsigned int nUnknown34;                // 0x34
    unsigned int nUnknown38;                // 0x38
    char aUnknown3C[0x0C];
    ConstSpan_1408D4A10 tFirst;             // 0x48
    ConstSpan_1408D4A10 tSecond;            // 0x58
};
struct EntryArray_1408CE160
{
    Entry_1408D4A10* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_00000001408CE160();   // 0x00000001408CE160
    Entry_1408D4A10& Back() { return pData[nSize - 1]; }
};

struct Owner_1408D4A10
{
    char aUnknown000[0x530];
    Array_1408D4A10 tFirst;                         // 0x530
    Array_1408D4A10 tSecond;                        // 0x540
    char aUnknown550[0x80];
    unsigned int nKind;                     // 0x5D0
    unsigned int nFlags;                    // 0x5D4
    Range_1408D4A10 tRange;                         // 0x5D8
    char aUnknown5F0[0xC];
    unsigned int nUnknown5FC;               // 0x5FC
    unsigned int nUnknown600;               // 0x600

    bool AddEntry(EntryArray_1408CE160& tEntries) const;
};

// Adds one entry that describes this object; false when the array can't grow.
// 0x00000001408D4A10
bool Owner_1408D4A10::AddEntry(EntryArray_1408CE160& tEntries) const
{
    if (tEntries.sub_00000001408CE160().nValue == (*(Index*)&g_0000000141C48F60).nValue)
        return false;
    Entry_1408D4A10& tEntry = tEntries.Back();
    tEntry.pOwner = this;
    tEntry.nKind = nKind;
    tEntry.tRange = tRange;
    tEntry.tFirst = tFirst.ToSpan();
    tEntry.tSecond = tSecond.ToSpan();
    tEntry.nFlags = nFlags;
    tEntry.nUnknown34 = nUnknown5FC;
    tEntry.nUnknown38 = nUnknown600;
    return true;
}
