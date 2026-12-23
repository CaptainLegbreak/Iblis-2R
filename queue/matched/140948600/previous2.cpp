// iblis: std:c++17
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Buffer_1407ED9C0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E47E0(Buffer_1407ED9C0* pArray, unsigned int nCount);   // 0x00000001407E47E0

struct UIntArray_140948600 : Buffer_1407ED9C0
{
    // Appends a value and returns its position, or the invalid one when the storage can't grow.
    __forceinline Index Add(const unsigned int& nValue)
    {
        const unsigned int nIndex = nSize;
        const unsigned int nNewSize = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewCapacity;
            if (!nNewSize)
                nNewCapacity = 8;
            else
            {
                nNewCapacity = nNewSize + nNewSize / 2 + 8;
                if (nNewCapacity < nNewSize)
                    return (*(Index*)&g_0000000141D38140);
            }
            if (!sub_00000001407E47E0(this, nNewCapacity))
                return (*(Index*)&g_0000000141D38140);
        }
        nSize = nNewSize;
        new ((unsigned int*)pData + nIndex) unsigned int(nValue);
        return Index{ (int)nIndex };
    }
};

struct Span_140948600
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_140948600
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ConstSpan_140948600() {}
    __forceinline ConstSpan_140948600(void* p, unsigned int n) : pData(p), nCount(n) {}
    __forceinline ConstSpan_140948600(const Span_140948600& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Range_140948600
{
    float aValues[6];
};
struct Owner_140948600;
struct Entry_140948600
{
    void* pUnknown00;                       // 0x00
    Owner_140948600* pOwner;                // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_140948600 tRange;                 // 0x1C
    char aUnknown34[0x14];
    ConstSpan_140948600 tFirst;             // 0x48
    ConstSpan_140948600 tSecond;            // 0x58
};
struct EntryArray_14093F9D0
{
    Entry_140948600* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_000000014093F9D0();   // 0x000000014093F9D0
    __forceinline Entry_140948600& Back() { return pData[nSize - 1]; }
};
struct List_140948600
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Array_140948600
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Span_140948600 ToSpan() const { return Span_140948600{ pData, nSize }; }
};

struct Owner_140948600
{
    char aUnknown000[0x298];
    Array_140948600 tFirst;                 // 0x298
    Array_140948600 tSecond;                // 0x2A8
    char aUnknown2B8[0x7C];
    unsigned int nFlags;                    // 0x334
    Range_140948600 tRange;                 // 0x338
    char aUnknown350[0xF0];
    bool bPerItem;                          // 0x440

    __forceinline void Fill(Entry_140948600& tEntry)
    {
        tEntry.pOwner = this;
        tEntry.nKind = 2;
        tEntry.tFirst = tFirst.ToSpan();
        tEntry.tSecond = tSecond.ToSpan();
        tEntry.nFlags = nFlags;
        tEntry.tRange = tRange;
    }
    bool AddEntries(const List_140948600& tItems, EntryArray_14093F9D0& tEntries, UIntArray_140948600& tMasks);
};

// Adds one entry that describes this object, or one for each item with the item's bit added to the masks.
// 0x0000000140948600
bool Owner_140948600::AddEntries(const List_140948600& tItems, EntryArray_14093F9D0& tEntries, UIntArray_140948600& tMasks)
{
    if (!bPerItem)
    {
        if (tEntries.sub_000000014093F9D0().nValue == (*(Index*)&g_0000000141D38140).nValue)
            return false;
        Entry_140948600& tEntry = tEntries.Back();
        tEntry.pOwner = this;
        tEntry.nKind = 2;
        tEntry.tFirst = tFirst.ToSpan();
        // non-original: the second pair is built in one step here and in two above; it holds the same values either way
        tEntry.tSecond = ConstSpan_140948600(tSecond.pData, tSecond.nSize);
        tEntry.nFlags = nFlags;
        tEntry.tRange = tRange;
        return true;
    }
    const unsigned int nCount = tItems.nSize;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (tEntries.sub_000000014093F9D0().nValue == (*(Index*)&g_0000000141D38140).nValue)
            return false;
        if (tMasks.Add(1u << i).nValue == (*(Index*)&g_0000000141D38140).nValue)
            return false;
        Fill(tEntries.Back());
    }
    return true;
}
