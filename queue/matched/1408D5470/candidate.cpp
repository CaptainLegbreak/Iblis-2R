// iblis: std:c++17
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Buffer_14077C8A0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407736C0(Buffer_14077C8A0* pArray, unsigned int nCount);   // 0x00000001407736C0

struct UIntArray_1408D5470 : Buffer_14077C8A0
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
                    return (*(Index*)&g_0000000141C48F60);
            }
            if (!sub_00000001407736C0(this, nNewCapacity))
                return (*(Index*)&g_0000000141C48F60);
        }
        nSize = nNewSize;
        new ((unsigned int*)pData + nIndex) unsigned int(nValue);
        return Index{ (int)nIndex };
    }
};

struct Span_1408D5470
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_1408D5470
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ConstSpan_1408D5470() {}
    __forceinline ConstSpan_1408D5470(void* p, unsigned int n) : pData(p), nCount(n) {}
    __forceinline ConstSpan_1408D5470(const Span_1408D5470& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Range_1408D5470
{
    float aValues[6];
};
struct Owner_1408D5470;
struct Entry_1408D5470
{
    void* pUnknown00;                       // 0x00
    Owner_1408D5470* pOwner;                // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nFlags;                    // 0x14
    char aUnknown18[4];
    Range_1408D5470 tRange;                 // 0x1C
    char aUnknown34[0x14];
    ConstSpan_1408D5470 tFirst;             // 0x48
    ConstSpan_1408D5470 tSecond;            // 0x58
};
struct EntryArray_1408CE160
{
    Entry_1408D5470* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_00000001408CE160();   // 0x00000001408CE160
    __forceinline Entry_1408D5470& Back() { return pData[nSize - 1]; }
};
struct List_1408D5470
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Array_1408D5470
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Span_1408D5470 ToSpan() const { return Span_1408D5470{ pData, nSize }; }
};

struct Owner_1408D5470
{
    char aUnknown000[0x270];
    Array_1408D5470 tFirst;                 // 0x270
    Array_1408D5470 tSecond;                // 0x280
    char aUnknown290[0x7C];
    unsigned int nFlags;                    // 0x30C
    Range_1408D5470 tRange;                 // 0x310
    char aUnknown328[0xF0];
    bool bPerItem;                          // 0x418

    __forceinline void Fill(Entry_1408D5470& tEntry)
    {
        tEntry.pOwner = this;
        tEntry.nKind = 2;
        tEntry.tFirst = tFirst.ToSpan();
        tEntry.tSecond = tSecond.ToSpan();
        tEntry.nFlags = nFlags;
        tEntry.tRange = tRange;
    }
    bool AddEntries(const List_1408D5470& tItems, EntryArray_1408CE160& tEntries, UIntArray_1408D5470& tMasks);
};

// Adds one entry that describes this object, or one for each item with the item's bit added to the masks.
// 0x00000001408D5470
bool Owner_1408D5470::AddEntries(const List_1408D5470& tItems, EntryArray_1408CE160& tEntries, UIntArray_1408D5470& tMasks)
{
    if (!bPerItem)
    {
        if (tEntries.sub_00000001408CE160().nValue == (*(Index*)&g_0000000141C48F60).nValue)
            return false;
        Entry_1408D5470& tEntry = tEntries.Back();
        tEntry.pOwner = this;
        tEntry.nKind = 2;
        tEntry.tFirst = tFirst.ToSpan();
        // non-original: the second pair is built in one step here and in two above; it holds the same values either way
        tEntry.tSecond = ConstSpan_1408D5470(tSecond.pData, tSecond.nSize);
        tEntry.nFlags = nFlags;
        tEntry.tRange = tRange;
        return true;
    }
    const unsigned int nCount = tItems.nSize;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (tEntries.sub_00000001408CE160().nValue == (*(Index*)&g_0000000141C48F60).nValue)
            return false;
        if (tMasks.Add(1u << i).nValue == (*(Index*)&g_0000000141C48F60).nValue)
            return false;
        Fill(tEntries.Back());
    }
    return true;
}
