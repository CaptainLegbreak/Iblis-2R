#include <new>

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// The place of a decal texture in its array and the number of its users.
struct Slot
{
    unsigned int nIndex = 0xFFFF;           // 0x00
    unsigned int nUses = 0;                 // 0x04
};

struct Key
{
    unsigned long long n;                   // 0x00

    __forceinline bool operator<(const Key& t) const { return n < t.n; }
};

template <class K, class V>
struct Pair
{
    K nKey;                                 // 0x00
    V tSlot;                                // 0x08

    Pair() : nKey(), tSlot() {}
    Pair& operator=(Pair&& t) { nKey = t.nKey; tSlot = t.tSlot; return *this; }
};
typedef Pair<Key, Slot> Item_140866560;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140866560
{
    Item_140866560* pFirst;                 // 0x00
    Item_140866560* pAssign;                // 0x08
    Item_140866560* pLast;                  // 0x10
};

struct Vector_140866560
{
    Item_140866560* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // noalias: the link saw its body, which keeps no pointer to the result.
    __declspec(noalias) Gap_140866560 InsertGap(Item_140866560* pWhere);   // 0x0000000140866560
    void Reserve(unsigned long long nWanted);   // 0x0000000140865DB0

    __forceinline Item_140866560* begin() { return pData; }
    __forceinline Item_140866560* end() { return pData + nSize; }

    static __forceinline Item_140866560* LowerBound(Item_140866560* pFirst, Item_140866560* pLast, const Key& nKey)
    {
        while (pFirst != pLast)
        {
            Item_140866560* const pMiddle = pFirst + (pLast - pFirst) / 2;
            if (pMiddle->nKey < nKey)
                pFirst = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        return pFirst;
    }
    __forceinline Item_140866560* Find(const Key& nKey)
    {
        Item_140866560* const pEnd = end();
        Item_140866560* const p = LowerBound(begin(), end(), nKey);
        if (p == pEnd)
            return p;
        if (!(nKey < p->nKey))
            return p;
        return pEnd;
    }
    __forceinline Item_140866560* Add()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_140866560* const p = new (pData + nSize) Item_140866560();
        ++nSize;
        return p;
    }
};

struct Indices
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline unsigned long long size() const { return nSize; }
    __forceinline bool empty() const { return size() == 0; }
    __forceinline unsigned int& operator[](unsigned long long i) { return pData[i]; }
    __forceinline unsigned int& back() { return (*this)[size() - 1]; }
    __forceinline void pop_back() { --nSize; }
};

struct DecalArray
{
    const char* szName;                     // 0x00
    void* p08;                              // 0x08
    Indices tFree;                          // 0x10: the places nobody uses
    Vector_140866560 tSlots;                // 0x28: the places in use, sorted by the hash of the texture's name
};
__forceinline Item_140866560* EndOf(DecalArray* const& p) { return p->tSlots.end(); }

inline unsigned long long Hash(const char* sz)
{
    unsigned long long nHash = 0xCBF29CE484222325ull;
    while (unsigned char c = *sz++)
        nHash = (nHash ^ c) * 0x100000001B3ull;
    return nHash;
}

// The place of a texture in a decal array: the one it already has, or a free one, or 0xFFFF when none is left.
// 0x00000001408639E0
unsigned int sub_00000001408639E0(DecalArray* pArray, const char* szTexture)
{
    Key nKey;
    nKey.n = Hash(szTexture);
    Item_140866560* const pFound = pArray->tSlots.Find(nKey);
    if (pFound != pArray->tSlots.end())
    {
        ++pFound->tSlot.nUses;
        return pFound->tSlot.nIndex;
    }
    if (pArray->tFree.empty())
    {
        sub_0000000140B57020("Render", 4, "<>", 0, "Failed to allocate an entry in the decal array %s for %s.", pArray->szName, szTexture);
        return 0xFFFF;
    }
    const unsigned int nIndex = pArray->tFree.back();
    pArray->tFree.pop_back();
    const unsigned long long nSlot = nIndex | (1ull << 32);   // the place, with one user

    Vector_140866560& tSlots = pArray->tSlots;
    Item_140866560* const pEnd = EndOf(pArray);
    Item_140866560* p = Vector_140866560::LowerBound(tSlots.begin(), tSlots.end(), nKey);
    if (p == pEnd)
        p = tSlots.Add();
    else if (nKey < p->nKey)
    {
        const long long nAt = p - tSlots.pData;
        const Gap_140866560 tGap = tSlots.InsertGap(p);
        Item_140866560* const pFirst = tGap.pFirst;
        Item_140866560* const pAssign = tGap.pAssign;
        if (pFirst == pAssign)
        {
            pAssign->nKey = Key();
            new (&pAssign->tSlot) Slot();
        }
        else
            *pFirst = Item_140866560();
        p = tSlots.pData + nAt;
    }
    p->nKey = nKey;
    *(unsigned long long*)&p->tSlot = nSlot;
    return nIndex;
}
