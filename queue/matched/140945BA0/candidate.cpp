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

struct UIntArray_140945BA0 : Buffer_1407ED9C0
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

struct Span_140945BA0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_140945BA0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ConstSpan_140945BA0() {}
    __forceinline ConstSpan_140945BA0(void* p, unsigned int n) : pData(p), nCount(n) {}
    __forceinline ConstSpan_140945BA0(const Span_140945BA0& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Range_140945BA0
{
    float aValues[6];
};
struct Owner_140945BA0;
struct Entry_140945BA0
{
    void* pUnknown00;                       // 0x00
    Owner_140945BA0* pOwner;                // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_140945BA0 tRange;                 // 0x1C
    char aUnknown34[0x14];
    ConstSpan_140945BA0 tFirst;             // 0x48
    ConstSpan_140945BA0 tSecond;            // 0x58
};
struct EntryArray_14093F9D0
{
    Entry_140945BA0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_000000014093F9D0();   // 0x000000014093F9D0
    __forceinline Entry_140945BA0& Back() { return pData[nSize - 1]; }
};
struct List_140945BA0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Array_140945BA0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Span_140945BA0 ToSpan() const { return Span_140945BA0{ pData, nSize }; }
};

struct Owner_140945BA0
{
    char aUnknown000[0x360];
    Array_140945BA0 tFirst;                 // 0x360
    Array_140945BA0 tSecond;                // 0x370
    char aUnknown380[0x6C];
    unsigned int nFlags;                    // 0x3EC
    Range_140945BA0 tRange;                 // 0x3F0
    char aUnknown408[0x8];
    bool bPerItem;                          // 0x410

    __forceinline void Fill(Entry_140945BA0& tEntry)
    {
        tEntry.pOwner = this;
        tEntry.nKind = 5;
        tEntry.tFirst = tFirst.ToSpan();
        tEntry.tSecond = tSecond.ToSpan();
        tEntry.nFlags = nFlags;
        tEntry.tRange = tRange;
    }
    bool AddEntries(const List_140945BA0& tItems, EntryArray_14093F9D0& tEntries, UIntArray_140945BA0& tMasks);
};

// Adds one entry that describes this object, or one for each item with the item's bit added to the masks.
// 0x0000000140945BA0
bool Owner_140945BA0::AddEntries(const List_140945BA0& tItems, EntryArray_14093F9D0& tEntries, UIntArray_140945BA0& tMasks)
{
    if (!bPerItem)
    {
        if (tEntries.sub_000000014093F9D0().nValue == (*(Index*)&g_0000000141D38140).nValue)
            return false;
        Entry_140945BA0& tEntry = tEntries.Back();
        tEntry.pOwner = this;
        tEntry.nKind = 5;
        tEntry.tFirst = tFirst.ToSpan();
        // non-original: the second pair is built in one step here and in two above; it holds the same values either way
        tEntry.tSecond = ConstSpan_140945BA0(tSecond.pData, tSecond.nSize);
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
